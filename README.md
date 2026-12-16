# Student Information System (SIS)

A C++ command-line Student Information System that runs in Docker containers and stores data in a PostgreSQL database. Developed individually for the System Programming term project.

## Architecture

- **Database container:** official `postgres` image, data stored in a named volume
- **Application container:** C++ CLI built from this repository's `Dockerfile`, connects to PostgreSQL over a private Docker network
- **Orchestration:** Bash scripts in `scripts/` (no Docker Compose)

## Planned features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access with libpqxx, transaction management (commit/rollback)
- Input validation, error handling and logging
- Unit and integration tests, GitHub Actions CI

## Repository structure

    src/        C++ source files
    include/    C++ headers
    tests/      unit and integration tests
    scripts/    Bash orchestration scripts
    docs/       additional documentation
    Dockerfile  application image
    .env.example  example environment variables

## Development environment

Tested on Ubuntu 22.04 (VMware virtual machine).

    sudo apt update
    sudo apt install -y git build-essential cmake libpqxx-dev libpq-dev libgtest-dev shellcheck docker.io
    sudo usermod -aG docker $USER

Log out and back in (or run `newgrp docker`) so Docker works without `sudo`.

## Quick start

    ./scripts/start.sh        # creates network and volume, starts PostgreSQL, builds and runs the app
    ./scripts/status.sh       # shows container, network, volume and database status
    ./scripts/stop.sh         # removes containers and network (the volume is kept)
    ./scripts/reset.sh        # removes containers, network AND the volume (all data is deleted)
    ./scripts/push.sh v1.0    # builds the image and pushes v1.0 and latest to Docker Hub

`start.sh` copies `.env.example` to `.env` on first run. Edit `.env` to change credentials. `.env` is gitignored.

## Docker Hub

Application image: https://hub.docker.com/r/ravzatplgl/sis-project-app

    docker pull ravzatplgl/sis-project-app:latest

## Project status

Week 1: repository, environment, Dockerfile and script skeletons.

Week 2: status.sh, reset.sh and push.sh scripts, .env configuration, first image pushed to Docker Hub (v0.1).

## Author

Ravza Topaloglu

## Documentation

- [INSTALL.md](INSTALL.md): installation and setup
- [MANUAL.md](MANUAL.md): user manual with all commands
