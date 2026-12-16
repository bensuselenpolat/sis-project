# Student Information System (SIS)

## Project Overview

This Student Information System was developed as an individual
term project for the System Programming course at Fenerbahçe University.

The application provides a command-line interface for managing student
records using C++ and PostgreSQL. Docker containers provide the runtime
environment, while Bash scripts manage the application and database
lifecycle.

## Features

- Add, list, update and delete student records.
- Update individual student fields without changing other information.
- Validate student IDs, email addresses and input fields.
- Handle duplicate IDs and missing student records.
- Manage database transactions using libpqxx.
- Use parameterized SQL queries.
- Generate timestamped INFO and ERROR logs.
- Store database records in a persistent Docker volume.
- Manage containers through Bash scripts.
- Run automated unit and integration tests.
- Perform continuous integration through GitHub Actions.

## Technologies

| Technology | Purpose |
|---|---|
| C++17 | Application development |
| PostgreSQL (tested with 19.0) | Relational database |
| libpqxx | PostgreSQL connectivity |
| Docker | Containerization |
| Bash | System management |
| CMake | Build configuration |
| CTest | Automated testing |
| ShellCheck | Shell script analysis |
| Git and GitHub | Version control |
| GitHub Actions | Continuous integration |
| Ubuntu 24.04 LTS | Development and build environment |

## Project Structure

| File or Directory | Description |
|---|---|
| src/main.cpp | CLI commands and database operations |
| include/validation.hpp | Input validation functions |
| include/logger.hpp | Timestamped logging functions |
| scripts/start.sh | Build and start the system |
| scripts/stop.sh | Stop containers and preserve database data |
| scripts/status.sh | Display system status |
| scripts/reset.sh | Reset the database after confirmation |
| scripts/push.sh | Build and publish the Docker image |
| tests/test_validation.cpp | Unit tests |
| tests/test_integration.sh | Integration tests |
| .github/workflows/ci.yml | GitHub Actions workflow |
| Dockerfile | Application image configuration |
| CMakeLists.txt | Build and test configuration |
| .env.example | Example database configuration |
| .dockerignore | Docker build exclusions |
| .gitignore | Git exclusions |
| INSTALL.md | Installation guide |
| MANUAL.md | User manual |
| LICENSE | Project license |

## System Architecture

The system uses two Docker containers connected through a
user-defined bridge network.

| Component | Name |
|---|---|
| Application container | sis-app |
| Database container | sis-postgres |
| Docker network | sis-network |
| Persistent volume | sis-pgdata |
| Application image | sis-project-app:latest |
| Database image | postgres:latest |

The application communicates with PostgreSQL through libpqxx
using the container hostname and port 5432.

Database records are preserved when the system is stopped.
Docker Compose is not required.

## Database Design

The application automatically creates the students table
if it does not already exist.

| Column | Data Type | Constraint |
|---|---|---|
| id | VARCHAR(20) | Primary Key |
| name | VARCHAR(100) | NOT NULL |
| surname | VARCHAR(100) | NOT NULL |
| department | VARCHAR(150) | NOT NULL |
| email | VARCHAR(255) | NOT NULL |

Student IDs must contain between 1 and 20 digits.
The application checks text fields and email formats before
performing database operations.

## Transaction Management and Logging

Database modifications use transactions to maintain data consistency.

During partial updates, the application uses SELECT FOR UPDATE
to lock the selected record and preserve unchanged fields.

The application reports successful operations and errors using
UTC timestamps. Log messages are written to the standard error
stream through std::clog.

## Quick Start

Clone the main branch:

```bash
git clone --branch main https://github.com/bensuselenpolat/sis-project.git
cd sis-project
```

Create the environment configuration:

```bash
cp .env.example .env
chmod 600 .env
nano .env
```

Replace the example password with your own database password
before starting the system.

Start the application:

```bash
sudo ./scripts/start.sh
```

Check the system status:

```bash
sudo ./scripts/status.sh
```

For detailed installation instructions, see [INSTALL.md](INSTALL.md).

## Basic Usage

### Add a student

```bash
sudo docker exec sis-app /app/build/sis add \
  --id 10001 \
  --name John \
  --surname Smith \
  --dept "Computer Engineering" \
  --email john.smith@example.com
```

### List students

```bash
sudo docker exec sis-app /app/build/sis list
```

### Update a student

```bash
sudo docker exec sis-app /app/build/sis update \
  --id 10001 \
  --email john.updated@example.com
```

### Delete a student

```bash
sudo docker exec sis-app /app/build/sis delete --id 10001
```

For detailed command descriptions and examples,
see [MANUAL.md](MANUAL.md).

## Testing

The project includes 10 validation unit tests and
10 integration checks.

### Unit Tests

With the application container running, execute:

```bash
sudo docker exec sis-app ctest \
  --test-dir /app/build \
  -R ValidationTest \
  --output-on-failure
```

### Integration Tests

**Warning:** The script uses the database connected to the running
`sis-app` container. It does not create a separate test database.
It deletes student ID `987654321` before the tests and again on exit.
Run it only on a disposable test system.

```bash
bash tests/test_integration.sh
```

The integration script creates, updates and deletes a test record.
It uses student ID 987654321 and removes any existing record
with that ID during cleanup.

### Shell Script Analysis

```bash
shellcheck scripts/*.sh tests/*.sh
```

## Continuous Integration

GitHub Actions automatically runs the CI workflow on pushes
to main, develop and feature branches, as well as pull requests
targeting main and develop.

The workflow performs the following operations:

1. Check out the repository.
2. Analyze Bash scripts using ShellCheck.
3. Prepare a temporary test environment.
4. Start PostgreSQL and build the application image.
5. Run unit tests.
6. Run integration tests.
7. Clean up test containers and network resources.

[View GitHub Actions](https://github.com/bensuselenpolat/sis-project/actions)

## Docker Hub

The application image is publicly available on Docker Hub.

[View Docker Hub Repository](https://hub.docker.com/r/bensuselenpolat/sis-project-app)

### Supported Platforms

- linux/amd64 (Intel and AMD)
- linux/arm64 (ARM-based systems and Apple Silicon)

### Available Release Tags

| Tag | Description |
|---|---|
| latest | Latest published release |
| v1.0 | Version 1.0 release |

### Pull the Image

```bash
docker pull bensuselenpolat/sis-project-app:v1.0
```

The published image requires a PostgreSQL database connection
and the appropriate environment variables.

The default start script builds the application image locally
from the repository source code.

For installation instructions, see [INSTALL.md](INSTALL.md).

## Development Workflow

The project follows a branch-based development workflow.

- main contains the release version after final integration.
- develop integrates completed features.
- feature branches contain individual development tasks.

Changes are integrated through pull requests.
GitHub Issues, milestones and the SIS Project Board are
used to track project progress.

## Author

Bensu Selen Polat

Department of Computer Engineering

Fenerbahçe University
