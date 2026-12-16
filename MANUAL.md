# User Manual

The Student Information System (SIS) is a command-line application that stores student records in PostgreSQL. Start the system first with `./scripts/start.sh` (see `INSTALL.md`).

All commands are run through the `./sis` wrapper in the project root.

## Commands

### add

Adds a new student.

    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu

All five options are required.

### list

Shows all students ordered by ID.

    ./sis list

Output format: `ID | Name Surname | Department | Email`

### update

Changes one or more fields of a student. Only the options you give are changed.

    ./sis update --id 1001 --email ali.yilmaz@school.edu
    ./sis update --id 1001 --name Ali --dept EEE

Options: `--name`, `--surname`, `--dept`, `--email`. All changes are applied in one transaction: if one fails, none is applied.

### delete

Removes a student.

    ./sis delete --id 1001

## Input rules

| Field | Rule |
|---|---|
| ID | positive whole number, unique |
| Name, surname | not empty, no digits, at most 100 characters |
| Department | not empty, at most 100 characters |
| Email | one `@`, a dot in the domain, no spaces, unique |

Invalid input is rejected before the database is touched.

## Error messages

| Message | Meaning |
|---|---|
| `ID must be a positive number` | the ID is zero or negative |
| `Name must not be empty, contain digits or exceed 100 characters` | invalid name or surname |
| `Email address is not valid` | the email format is wrong |
| `A student with this ID or email already exists` | the ID or email is already used |
| `Student not found` | no student has this ID |
| `This email is already used by another student` | update would duplicate an email |
| `Nothing to update` | update was called without any field option |

## Logging

Every add, update and delete, and every error, is logged to the terminal with a timestamp:

    [2026-12-16 20:44:50] INFO Added student 2002

To also write the log to a file, set `LOG_FILE` in `.env` (for example `LOG_FILE=/tmp/sis.log`).

## Managing the system

| Script | What it does |
|---|---|
| `./scripts/start.sh` | creates network and volume, starts PostgreSQL, builds and runs the app |
| `./scripts/status.sh` | shows containers, network, volume and database state |
| `./scripts/stop.sh` | removes containers and network, keeps the data |
| `./scripts/reset.sh` | removes everything including the data volume |
| `./scripts/test.sh` | runs the unit and integration tests |
| `./scripts/push.sh v1.0` | builds the image and pushes it to Docker Hub |

## Example session

    ./scripts/start.sh
    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
    ./sis list
    ./sis update --id 1001 --email ali.yilmaz@school.edu
    ./sis delete --id 1001
    ./scripts/stop.sh
