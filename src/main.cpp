#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <map>
#include <pqxx/pqxx>

#include "validation.hpp"
#include "logger.hpp"

struct Student {
    std::string id;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

std::string getEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(
            std::string("Missing environment variable: ") + name);
    }

    return std::string(value);
}

std::string escapeConnValue(const std::string& value) {
    std::string result = "'";

    for (char c : value) {
        if (c == '\'' || c == '\\') {
            result += '\\';
        }
        result += c;
    }

    return result + "'";
}

void initializeSchema(pqxx::connection& connection) {
    pqxx::work transaction(connection);

    transaction.exec(R"(
        CREATE TABLE IF NOT EXISTS students (
            id VARCHAR(20) PRIMARY KEY,
            name VARCHAR(100) NOT NULL,
            surname VARCHAR(100) NOT NULL,
            department VARCHAR(150) NOT NULL,
            email VARCHAR(255) NOT NULL
        );
    )");

    transaction.commit();
}

Student parseStudent(int argc, char* argv[]) {
    if (argc != 12) {
        throw std::invalid_argument(
            "Required options: --id --name --surname --dept --email");
    }

    std::map<std::string, std::string> options;

    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];

        if (key != "--id" && key != "--name" &&
            key != "--surname" && key != "--dept" &&
            key != "--email") {
            throw std::invalid_argument("Unknown student option.");
        }

        if (options.count(key)) {
            throw std::invalid_argument("Duplicate command-line option.");
        }

        options[key] = argv[i + 1];
    }

    Student student{
        options.at("--id"),
        options.at("--name"),
        options.at("--surname"),
        options.at("--dept"),
        options.at("--email")
    };

    validation::validateStudent(
        student.id,
        student.name,
        student.surname,
        student.department,
        student.email
    );

    return student;
}

void addStudent(pqxx::connection& connection,
                const Student& student) {
    pqxx::work transaction(connection);

    transaction.exec_params(
        "INSERT INTO students "
        "(id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id,
        student.name,
        student.surname,
        student.department,
        student.email
    );

    transaction.commit();

    logger::info("Student creation committed.");
    std::cout << "Student added successfully." << std::endl;
}

void listStudents(pqxx::connection& connection) {
    pqxx::read_transaction transaction(connection);

    pqxx::result result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    transaction.commit();

    if (result.empty()) {
        logger::info("Student list is empty.");
        std::cout << "No student records found." << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(22) << "ID"
              << std::setw(20) << "Name"
              << std::setw(20) << "Surname"
              << std::setw(25) << "Department"
              << "Email" << std::endl;

    std::cout << std::string(110, '-') << std::endl;

    for (const auto& row : result) {
        std::cout << std::left
                  << std::setw(22) << row["id"].as<std::string>()
                  << std::setw(20) << row["name"].as<std::string>()
                  << std::setw(20) << row["surname"].as<std::string>()
                  << std::setw(25) << row["department"].as<std::string>()
                  << row["email"].as<std::string>()
                  << std::endl;
    }

    std::cout << "\nTotal students: " << result.size()
              << std::endl;

    logger::info("Student listing completed.");
}

void updateStudent(pqxx::connection& connection,
                   const std::map<std::string, std::string>& options) {
    const std::string& id = options.at("--id");
    validation::validateId(id);

    if (options.size() < 2) {
        throw std::invalid_argument("Provide at least one field to update.");
    }

    auto validateOptional = [&](const std::string& key,
                                const std::string& field,
                                std::size_t limit) {
        auto it = options.find(key);
        if (it != options.end()) {
            validation::validateField(it->second, field, limit);
        }
    };

    validateOptional("--name", "Name", 100);
    validateOptional("--surname", "Surname", 100);
    validateOptional("--dept", "Department", 150);

    auto email = options.find("--email");
    if (email != options.end()) {
        validation::validateEmail(email->second);
    }

    pqxx::work transaction(connection);
    pqxx::result rows = transaction.exec_params(
        "SELECT name, surname, department, email "
        "FROM students WHERE id = $1 FOR UPDATE", id);

    if (rows.empty()) {
        throw std::runtime_error("Student ID not found.");
    }

    const auto& row = rows[0];
    auto value = [&](const std::string& key, int column) {
        auto it = options.find(key);
        return it != options.end()
            ? it->second
            : std::string(row[column].c_str());
    };

    transaction.exec_params(
        "UPDATE students SET name=$2, surname=$3, "
        "department=$4, email=$5 WHERE id=$1",
        id,
        value("--name", 0),
        value("--surname", 1),
        value("--dept", 2),
        value("--email", 3)
    );

    transaction.commit();
    logger::info("Student update committed.");
    std::cout << "Student updated successfully." << std::endl;
}

void deleteStudent(pqxx::connection& connection,
                   const std::string& id) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1", id);

    if (result.affected_rows() == 0) {
        transaction.abort();
        throw std::runtime_error("Student ID not found.");
    }

    transaction.commit();

    logger::info("Student deletion committed.");
    std::cout << "Student deleted successfully." << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "Student Information System" << std::endl;

    try {
        std::string connInfo =
            "host=" + escapeConnValue(getEnv("DB_HOST")) +
            " port=" + escapeConnValue(getEnv("DB_PORT")) +
            " dbname=" + escapeConnValue(getEnv("POSTGRES_DB")) +
            " user=" + escapeConnValue(getEnv("POSTGRES_USER")) +
            " password=" + escapeConnValue(getEnv("POSTGRES_PASSWORD")) +
            " connect_timeout=5";

        pqxx::connection connection(connInfo.c_str());

        if (!connection.is_open()) {
            throw std::runtime_error("Database connection is not open.");
        }

        logger::info("Database connection established.");
        std::cout << "Database connected successfully." << std::endl;

        initializeSchema(connection);

        if (argc == 1) {
            logger::info("Database schema initialized.");
            std::cout << "Database schema initialized successfully."
                      << std::endl;
            return 0;
        }

        std::string command = argv[1];

        if (command == "add") {
            Student student = parseStudent(argc, argv);
            addStudent(connection, student);

        } else if (command == "update") {
            if (argc < 6 || argc % 2 != 0) {
                throw std::invalid_argument(
                    "Usage: sis update --id ID --field VALUE");
            }

            std::map<std::string, std::string> options;

            for (int i = 2; i < argc; i += 2) {
                std::string key = argv[i];

                if (key != "--id" && key != "--name" &&
                    key != "--surname" && key != "--dept" &&
                    key != "--email") {
                    throw std::invalid_argument("Unknown student option.");
                }

                if (options.count(key)) {
                    throw std::invalid_argument("Duplicate command-line option.");
                }

                options[key] = argv[i + 1];
            }

            if (!options.count("--id")) {
                throw std::invalid_argument("Student ID is required.");
            }

            updateStudent(connection, options);

        } else if (command == "list") {
            if (argc != 2) {
                throw std::invalid_argument("Usage: sis list");
            }

            listStudents(connection);

        } else if (command == "delete") {
            if (argc != 4 || std::string(argv[2]) != "--id") {
                throw std::invalid_argument("Usage: sis delete --id ID");
            }

            validation::validateId(argv[3]);
            deleteStudent(connection, argv[3]);

        } else {
            throw std::invalid_argument("Unknown command.");
        }

        return 0;

    } catch (const pqxx::unique_violation&) {
        logger::error("Duplicate student ID; transaction failed.");
        std::cerr << "Error: Student ID already exists." << std::endl;

    } catch (const std::invalid_argument& e) {
        logger::error(e.what());
        std::cerr << "Error: " << e.what() << std::endl;

    } catch (const pqxx::broken_connection&) {
        logger::error("Database connection failed.");
        std::cerr << "Error: Database connection failed. "
                  << "Check database availability and credentials."
                  << std::endl;

    } catch (const pqxx::sql_error&) {
        logger::error("Database operation failed.");
        std::cerr << "Error: Database operation failed." << std::endl;

    } catch (const std::exception& e) {
        logger::error("Application operation failed.");
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 1;
}
