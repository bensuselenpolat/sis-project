#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <pqxx/pqxx>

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
            std::string("Missing environment variable: ") + name
        );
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

    std::cout << "Student added successfully." << std::endl;
}

void listStudents(pqxx::connection& connection) {
    pqxx::read_transaction transaction(connection);

    pqxx::result result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    if (result.empty()) {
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

    transaction.commit();

    std::cout << "\nTotal students: " << result.size()
              << std::endl;
}

void updateStudent(pqxx::connection& connection,
                   const Student& student) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "UPDATE students "
        "SET name = $2, surname = $3, "
        "department = $4, email = $5 "
        "WHERE id = $1",
        student.id,
        student.name,
        student.surname,
        student.department,
        student.email
    );

    if (result.affected_rows() == 0) {
        throw std::runtime_error("Student ID not found.");
    }

    transaction.commit();

    std::cout << "Student updated successfully." << std::endl;
}

void deleteStudent(pqxx::connection& connection,
                   const std::string& id) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1",
        id
    );

    if (result.affected_rows() == 0) {
        throw std::runtime_error("Student ID not found.");
    }

    transaction.commit();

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

        std::cout << "Database connected successfully." << std::endl;

        initializeSchema(connection);

        if (argc == 1) {
            std::cout << "Database schema initialized successfully."
                      << std::endl;
            return 0;
        }

        std::string command = argv[1];

        if (command == "add" || command == "update") {
            if (argc != 12 ||
                std::string(argv[2]) != "--id" ||
                std::string(argv[4]) != "--name" ||
                std::string(argv[6]) != "--surname" ||
                std::string(argv[8]) != "--dept" ||
                std::string(argv[10]) != "--email") {
                throw std::runtime_error(
                    "Usage: sis " + command +
                    " --id ID --name NAME "
                    "--surname SURNAME --dept DEPARTMENT --email EMAIL"
                );
            }

            Student student{
                argv[3],
                argv[5],
                argv[7],
                argv[9],
                argv[11]
            };

            if (command == "add") {
                addStudent(connection, student);
            } else {
                updateStudent(connection, student);
            }

        } else if (command == "list") {
            if (argc != 2) {
                throw std::runtime_error("Usage: sis list");
            }

            listStudents(connection);

        } else if (command == "delete") {
            if (argc != 4 ||
                std::string(argv[2]) != "--id") {
                throw std::runtime_error(
                    "Usage: sis delete --id ID"
                );
            }

            deleteStudent(connection, argv[3]);

        } else {
            throw std::runtime_error("Unknown command: " + command);
        }

        return 0;

    } catch (const pqxx::unique_violation&) {
        std::cerr << "Error: Student ID already exists." << std::endl;
        return 1;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
