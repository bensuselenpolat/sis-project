# Student Information System - User Manual

## 1. Introduction

This manual explains how to use the Student Information System
(SIS) through its command-line interface.

The application allows users to manage student records stored
in a PostgreSQL database.

For installation instructions, see [INSTALL.md](INSTALL.md).

## 2. Starting the Application

Open a terminal and navigate to the project directory.

```bash
cd ~/sis-project
```

Start the system:

```bash
sudo ./scripts/start.sh
```

Check the current system status:

```bash
sudo ./scripts/status.sh
```

The application and PostgreSQL containers must be running
before executing student management commands.

## 3. Command-Line Interface

The application is executed inside the sis-app container.

General command structure:

```text
sudo docker exec sis-app /app/build/sis COMMAND [OPTIONS]
```

Available commands:

| Command | Description |
|---|---|
| add | Create a new student record |
| list | Display all student records |
| update | Modify an existing student record |
| delete | Remove a student record |

Running the application without a command checks the database
connection and initializes the database schema.

```bash
sudo docker exec sis-app /app/build/sis
```

## 4. Student Record Fields

Each student record contains five fields.

| Option | Description | Validation |
|---|---|---|
| --id | Student identification number | 1-20 digits |
| --name | Student first name | Maximum 100 bytes |
| --surname | Student surname | Maximum 100 bytes |
| --dept | Department name | Maximum 150 bytes |
| --email | Student email address | Maximum 255 bytes |

The application measures text lengths using std::string::size().
Multibyte characters may occupy more than one byte.

All five fields are required when adding a student.

Student IDs must be unique.

## 5. Adding a Student

The add command creates a new student record.

### Example

```bash
sudo docker exec sis-app /app/build/sis add \
  --id 10001 \
  --name John \
  --surname Smith \
  --dept "Computer Engineering" \
  --email john.smith@example.com
```

Expected success message:

```text
Student added successfully.
```

Use quotation marks around values containing spaces.

### Adding Another Student

```bash
sudo docker exec sis-app /app/build/sis add \
  --id 10002 \
  --name Alice \
  --surname Brown \
  --dept "Software Engineering" \
  --email alice.brown@example.com
```

Attempting to insert an existing student ID produces
the following error:

```text
Error: Student ID already exists.
```

## 6. Listing Students

The list command retrieves all student records.

```bash
sudo docker exec sis-app /app/build/sis list
```

Example records:

| ID | Name | Surname | Department | Email |
|---|---|---|---|---|
| 10001 | John | Smith | Computer Engineering | john.smith@example.com |
| 10002 | Alice | Brown | Software Engineering | alice.brown@example.com |

The application displays the total number of students.

Records are ordered by student ID as text.

If the database is empty, the application displays:

```text
No student records found.
```

The list command does not accept additional options.

## 7. Updating Student Information

The update command modifies an existing student record.

The student ID and at least one field to update are required.

Fields that are not provided retain their existing values.

### 7.1 Update an Email Address

```bash
sudo docker exec sis-app /app/build/sis update \
  --id 10001 \
  --email john.updated@example.com
```

Expected success message:

```text
Student updated successfully.
```

The student's name, surname and department remain unchanged.

### 7.2 Update a Department

```bash
sudo docker exec sis-app /app/build/sis update \
  --id 10001 \
  --dept "Computer Science"
```

### 7.3 Update Multiple Fields

```bash
sudo docker exec sis-app /app/build/sis update \
  --id 10002 \
  --name Alicia \
  --dept "Computer Engineering" \
  --email alicia.brown@example.com
```

### 7.4 Verify Changes

```bash
sudo docker exec sis-app /app/build/sis list
```

The student ID identifies the record and cannot be changed
through the update command.

If the specified student does not exist, the application
displays:

```text
Error: Student ID not found.
```

## 8. Deleting a Student

The delete command permanently removes a student record
from the database.

### Example

```bash
sudo docker exec sis-app /app/build/sis delete --id 10001
```

Expected success message:

```text
Student deleted successfully.
```

Verify the deletion:

```bash
sudo docker exec sis-app /app/build/sis list
```

Attempting to delete a missing record produces:

```text
Error: Student ID not found.
```

The delete command does not request additional confirmation.
Check the student ID carefully before executing it.

## 9. Input Validation

The application validates command-line arguments before
performing student record modifications.

### Student ID Rules

- The ID must contain between 1 and 20 digits.
- Letters and special characters are rejected.
- Duplicate IDs are rejected when adding new records.

### Text Field Rules

- Empty values are rejected.
- Whitespace-only values are rejected.
- Control characters are rejected.
- Maximum field lengths are enforced.

### Email Rules

- An email address must contain an @ symbol.
- The domain must contain at least one dot.
- The address must match the application's email pattern.
- The maximum length is 255 bytes.

### Invalid Email Example

```bash
sudo docker exec sis-app /app/build/sis update \
  --id 10002 \
  --email invalid-email
```

Expected error:

```text
Error: Invalid email format.
```

The existing email address remains unchanged.

### Invalid Student ID Example

```bash
sudo docker exec sis-app /app/build/sis delete --id ABC123
```

Expected error:

```text
Error: Student ID must contain only digits.
```

## 10. Error Handling

The application reports errors through the terminal.

| Error Message | Possible Cause |
|---|---|
| Student ID already exists. | Duplicate student ID |
| Student ID not found. | Missing student record |
| Invalid email format. | Incorrect email address |
| Student ID must contain only digits. | Non-numeric ID |
| Unknown command. | Unsupported command |
| Unknown student option. | Unsupported field option |
| Duplicate command-line option. | Repeated option |
| Database connection failed. | Database or credential problem |
| Database operation failed. | SQL operation failure |

Successful application operations return exit code 0.
Failed application operations return exit code 1.

To inspect the previous command's exit code:

```bash
echo $?
```

## 11. Transaction Management

The application uses PostgreSQL transactions through libpqxx.

- Successful modifications are committed.
- Failed transactions do not commit incomplete changes.
- Partial updates lock the selected record using FOR UPDATE.
- Missing records are handled through error messages.
- Parameterized SQL queries are used for student modifications.

These mechanisms help maintain database consistency.

## 12. Logging

The application generates timestamped log messages using
two logging levels.

| Level | Purpose |
|---|---|
| INFO | Successful operations and connection events |
| ERROR | Validation, database and application errors |

Example log messages:

```text
[2026-12-16 11:19:31 UTC] [INFO] Database connection established.
[2026-12-16 11:19:31 UTC] [INFO] Student creation committed.
[2026-12-16 11:19:31 UTC] [INFO] Student update committed.
```

Log messages are written to std::clog using UTC timestamps.

To save the standard error output to a local file:

```bash
sudo docker exec sis-app /app/build/sis list 2>> sis.log
```

View the saved output:

```bash
cat sis.log
```

The application does not automatically create a persistent
log file.

## 13. Bash Management Scripts

### 13.1 Start

```bash
sudo ./scripts/start.sh
```

Creates the required Docker resources, starts PostgreSQL,
builds the application image and initializes the database.

### 13.2 Status

```bash
sudo ./scripts/status.sh
```

Displays the current state of the application container,
database container, database connection, network and volume.

### 13.3 Stop

```bash
sudo ./scripts/stop.sh
```

Stops and removes the application and database containers.
The persistent database volume is preserved.

### 13.4 Reset

```bash
sudo ./scripts/reset.sh
```

WARNING: This operation permanently deletes all stored
student records after confirmation.

The script displays the following prompt:

```text
Type RESET to continue:
```

Enter RESET to confirm or enter NO to cancel.
After a confirmed reset, the containers, network and volume are removed.
Run `sudo ./scripts/start.sh` separately to start with an empty database.

Example cancellation output:

```text
Reset cancelled.
```

### 13.5 Push

The push script builds, tags and publishes the application
image to the configured Docker Hub repository.

This operation requires Docker Hub authentication and
permission to publish to the configured repository.

```bash
sudo docker login
```

Publish an image using a separate test tag:

```bash
sudo ./scripts/push.sh test-v1.0
```

The configured Docker Hub repository is:

```text
bensuselenpolat/sis-project-app
```

An explicit tag is required. The script refuses to overwrite `v1.0`.
Use a separate tag such as `test-v1.0` for local architecture builds.

### Multi-Platform Releases

For `latest` and tags beginning with `v` followed by a digit (except
the protected `v1.0`), the script uses Docker Buildx to publish both
`linux/amd64` and `linux/arm64`. Select a builder supporting both
platforms first. Publishing updates only the specified tag.

Publishing is intended for the project maintainer.
It is not required for normal application usage.

## 14. Automated Testing

### Unit Tests

Run the validation unit tests:

```bash
sudo docker exec sis-app ctest \
  --test-dir /app/build \
  -R ValidationTest \
  --no-tests=error \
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

The integration checks cover:

1. Student creation.
2. Student listing.
3. Partial student updates.
4. Updated email verification.
5. Unchanged name verification.
6. Duplicate ID rejection.
7. Invalid email rejection.
8. Data preservation after a failed update.
9. Student deletion.
10. Deletion verification.

The integration script uses student ID 987654321.
It deletes any existing record with this ID during cleanup.

Do not run integration tests against important student data.

## 15. Additional Resources

- [Project Overview](README.md)
- [Installation Guide](INSTALL.md)
- [GitHub Actions](https://github.com/bensuselenpolat/sis-project/actions)
- [Docker Hub](https://hub.docker.com/r/bensuselenpolat/sis-project-app)
