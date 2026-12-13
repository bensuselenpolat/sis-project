#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <pqxx/pqxx>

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

int main() {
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

        std::cout << "Database schema initialized successfully." << std::endl;

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
