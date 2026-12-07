# Student Information System (SIS)

## Project Overview

This project is developed for the System Programming course at Fenerbahce University.

The aim is to develop a command-line Student Information System using C++, PostgreSQL, Docker and Bash scripting.

## Planned Features

- Add new student records
- List student records
- Update student information
- Delete student records
- Database transaction management
- Input validation
- Error handling and logging
- Automated container management
- Unit and integration testing
- Continuous integration with GitHub Actions

## Technologies

- C++
- PostgreSQL
- libpqxx
- Docker
- Bash
- CMake
- Git and GitHub
- GitHub Actions
- ShellCheck
- Ubuntu 24.04 LTS

## Planned Project Structure

- src/ - C++ source files
- include/ - Header files
- tests/ - Unit and integration tests
- scripts/ - Bash scripts
- Dockerfile - Application container configuration
- CMakeLists.txt - Build configuration
- .env.example - Example environment configuration
- .dockerignore - Docker build exclusions
- README.md - Project overview
- INSTALL.md - Installation guide
- MANUAL.md - User manual

## Docker Architecture

The system uses two Docker containers:

- sis-postgres: PostgreSQL database container.
- sis-app: C++ application container.

Both containers use the sis-network bridge network.

Database data is stored in the sis-pgdata persistent volume.

Docker Compose is not used.

## Docker Hub

The initial application image is publicly available on Docker Hub:

https://hub.docker.com/r/bensuselenpolat/sis-project-app

Pull the image:

    docker pull bensuselenpolat/sis-project-app:latest

Run the initial application:

    docker run --rm bensuselenpolat/sis-project-app:latest

The current image supports Linux ARM64. This is the initial development version.

## Installation

Copy the example environment file for a new installation:

    cp .env.example .env

Set your own database password in the .env file before starting the system.

Full installation instructions will be provided in INSTALL.md.

## Usage

Start the system:

    sudo ./scripts/start.sh

Check the system status:

    sudo ./scripts/status.sh

Stop the system:

    sudo ./scripts/stop.sh

The database volume is preserved when the system is stopped.

Full usage instructions will be provided in MANUAL.md.

## Development Workflow

The project uses main, develop and feature branches.

Changes are integrated through pull requests.

## Development Status

### Week 1

- Project initialization
- Development environment setup
- Initial C++ application
- Initial Dockerfile and Bash scripts

### Week 2

- PostgreSQL container configuration
- Docker network and persistent volume
- C++ application container integration
- Environment variable configuration
- Start, stop and status scripts
- Error handling and resource cleanup in start.sh
- Docker network and persistence tests
- Initial Docker Hub image

The project is currently under development. Database connection through libpqxx, CRUD operations and final testing will be completed in Week 3.

## Author

Bensu Selen Polat

Computer Engineering

Fenerbahce University
