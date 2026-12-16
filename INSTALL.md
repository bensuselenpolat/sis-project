# Installation Guide

## 1. Introduction

This guide explains how to install, configure and start the
Student Information System (SIS) using Docker and Bash.

The application and PostgreSQL database run in separate
Docker containers.

## 2. System Requirements

The project was developed and tested using Ubuntu 24.04 LTS.

Required software:

- Linux
- Docker Engine
- Git
- Bash
- sudo privileges
- Internet connection for downloading Docker images and packages

Docker Compose is not required.

The C++ compiler, CMake, pkg-config and libpqxx development
libraries are installed inside the application image during
the Docker build process.

## 3. Install Required Software

If Docker and Git are not already installed, the following
commands can be used on a clean Ubuntu 24.04 installation.

```bash
sudo apt update
sudo apt install -y git docker.io
```

Enable and start Docker:

```bash
sudo systemctl enable --now docker
```

Verify the installation:

```bash
git --version
sudo docker --version
sudo docker info
```

If Docker Engine is already installed and running,
skip the installation commands.

ShellCheck can optionally be installed for script analysis:

```bash
sudo apt install -y shellcheck
```

## 4. Clone the Repository

Download the source code:

```bash
git clone --branch main https://github.com/bensuselenpolat/sis-project.git
cd sis-project
```

Verify the project files:

```bash
ls -la
```

The repository should contain the application source code,
header files, Bash scripts, tests and Docker configuration.

## 5. Configure Environment Variables

Create the local environment file:

```bash
cp .env.example .env
chmod 600 .env
```

Open the file:

```bash
nano .env
```

Example configuration:

```dotenv
POSTGRES_DB=sis_db
POSTGRES_USER=sis_user
POSTGRES_PASSWORD=change_me
```

Replace change_me with a strong password before starting
the system.

| Variable | Description |
|---|---|
| POSTGRES_DB | PostgreSQL database name |
| POSTGRES_USER | PostgreSQL username |
| POSTGRES_PASSWORD | PostgreSQL password |
| DB_HOST | Database container hostname |
| DB_PORT | PostgreSQL connection port |

The start script automatically provides DB_HOST and DB_PORT
to the application container.

The default database hostname is sis-postgres.
The default database port is 5432.

The .env file contains private configuration information
and must not be committed to Git.

Changing database credentials in .env does not automatically
update an existing PostgreSQL database volume.

## 6. Set Script Permissions

If executable permissions are missing, run:

```bash
chmod +x scripts/*.sh
chmod +x tests/test_integration.sh
```

## 7. Start the System

Run the startup script from the project root:

```bash
sudo ./scripts/start.sh
```

The startup script performs the following operations:

1. Checks Docker availability.
2. Checks the environment configuration file.
3. Creates the Docker network if necessary.
4. Creates the persistent database volume if necessary.
5. Starts or creates the PostgreSQL container.
6. Waits for PostgreSQL to become ready.
7. Builds the C++ application image.
8. Creates the application container.
9. Connects to PostgreSQL.
10. Initializes the database schema.

The first startup may take several minutes because Docker
downloads the required images and development packages.

Expected success messages include:

```text
Database connected successfully.
Database schema initialized successfully.
Student Information System started successfully.
```

## 8. Verify the Installation

Check the system status:

```bash
sudo ./scripts/status.sh
```

Expected output:

```text
Student Information System Status
---------------------------------
Application: running
PostgreSQL: running
Database connection: Ready
Network: Available
Volume: Available
---------------------------------
```

Check running containers:

```bash
sudo docker ps
```

Check the Docker network and volume:

```bash
sudo docker network inspect sis-network
sudo docker volume inspect sis-pgdata
```

Verify that the application can access the database:

```bash
sudo docker exec sis-app /app/build/sis list
```

For a newly initialized empty database, the output includes:

```text
No student records found.
```

## 9. Docker Configuration

| Resource | Configuration |
|---|---|
| Application container | sis-app |
| PostgreSQL container | sis-postgres |
| Application image | sis-project-app:latest |
| Database image for new containers | postgres:latest |
| Network | sis-network |
| Network driver | bridge |
| Database volume | sis-pgdata |
| Volume mount point | /var/lib/postgresql |
| Internal database port | 5432 |

Both containers communicate through the Docker bridge network.
PostgreSQL does not require a published host port.

## 10. Run Automated Tests

The system must be running before executing the following tests.

### Unit Tests

```bash
sudo docker exec sis-app ctest \
  --test-dir /app/build \
  -R ValidationTest \
  --no-tests=error \
  --output-on-failure
```

Expected result:

```text
100% tests passed, 0 tests failed out of 10
```

### Integration Tests

**Warning:** The script uses the database connected to the running
`sis-app` container. It does not create a separate test database.
It deletes student ID `987654321` before the tests and again on exit.
Run it only on a disposable test system.

The integration script deletes any existing student record
with ID 987654321 before running its checks.

```bash
bash tests/test_integration.sh
```

Expected result:

```text
All 10 integration checks passed.
```

### Bash Script Analysis

```bash
shellcheck scripts/*.sh tests/*.sh
```

ShellCheck produces no diagnostic output when all scripts
pass the analysis.

## 11. Stop the System

```bash
sudo ./scripts/stop.sh
```

The stop script removes the application container,
PostgreSQL container and Docker network.

The persistent database volume is preserved.

To start the system again:

```bash
sudo ./scripts/start.sh
```

## 12. Reset the System

WARNING: Resetting the system permanently deletes all
student records stored in the database volume.

Back up important data before performing this operation.

```bash
sudo ./scripts/reset.sh
```

The script requests explicit confirmation.
Entering RESET continues the operation.
Any other response cancels it.

After confirmation, the script stops the system, removes
the database volume and leaves the system stopped.
Run `sudo ./scripts/start.sh` to initialize a clean database.

## 13. Troubleshooting

### PostgreSQL version changes

New containers use `postgres:latest` (tested with PostgreSQL 19.0).
Before pulling an updated image for an existing volume, back up the
database and check the major version. A major upgrade may require
data migration. Do not reset a volume to fix an upgrade error.

### Docker is not available

Check whether the Docker service is running:

```bash
sudo systemctl status docker
```

Start Docker if necessary:

```bash
sudo systemctl start docker
```

### Environment file not found

Create the .env file from .env.example and configure
the database credentials before starting the system.

### Database connection failed

Verify the database container status:

```bash
sudo docker ps -a
sudo docker logs sis-postgres
```

Check the environment configuration and ensure that
the credentials match the initialized database.

### PostgreSQL does not become ready

Inspect the PostgreSQL container logs and verify that
the database volume is compatible with the PostgreSQL
major version.

### Docker build failed

Check the internet connection and available disk space:

```bash
df -h
```

Verify the system date and time:

```bash
timedatectl
```

Incorrect system time may cause package repository
validation errors during image building.

### Permission denied

Verify script permissions:

```bash
ls -l scripts/
```

Restore executable permissions if necessary:

```bash
chmod +x scripts/*.sh
```

## 14. Further Information

- [Project Overview](README.md)
- [User Manual](MANUAL.md)
- [GitHub Repository](https://github.com/bensuselenpolat/sis-project)
