# Installation Guide

This guide explains how to install and run the Student Information System (SIS) on Ubuntu 22.04.

## Requirements

- Ubuntu 22.04 (a virtual machine is fine)
- Git
- Docker

Everything else (compiler, CMake, libpqxx, PostgreSQL) runs inside Docker containers, so nothing else has to be installed on the host.

## 1. Install Git and Docker

    sudo apt update
    sudo apt install -y git docker.io shellcheck
    sudo systemctl enable --now docker
    sudo usermod -aG docker $USER

Log out and back in (or run `newgrp docker`) so Docker works without `sudo`. Check it with:

    docker run --rm hello-world

## 2. Get the project

    git clone https://github.com/ravzatplgl/sis-project.git
    cd sis-project

## 3. Configure

The scripts read their settings from a `.env` file. On the first run `start.sh` creates it from `.env.example`. To change the database credentials, create it yourself first:

    cp .env.example .env
    nano .env

`.env` is listed in `.gitignore` and is never committed.

## 4. Start the system

    ./scripts/start.sh

This creates the Docker network and volume, starts PostgreSQL, waits until it accepts connections (`pg_isready`), builds the application image and runs it once. Running it again is safe.

## 5. Use the application

    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
    ./sis list

See `MANUAL.md` for all commands.

## 6. Run the tests

    ./scripts/test.sh

This builds the image and runs the unit and integration tests inside the Docker network.

## 7. Stop or reset

    ./scripts/status.sh   # show containers, network, volume and database state
    ./scripts/stop.sh     # remove containers and network, keep the data
    ./scripts/reset.sh    # remove everything including the data volume

## Using the published image

The application image is on Docker Hub: https://hub.docker.com/r/ravzatplgl/sis-project-app

    docker pull ravzatplgl/sis-project-app:latest

## Troubleshooting

- **permission denied while connecting to the Docker daemon:** run `newgrp docker` or log out and back in.
- **Waiting for cache lock during apt install:** Ubuntu is running an automatic update, wait a few minutes.
- **Database is not ready:** run `./scripts/status.sh` and check the Database section.
- **Start from scratch:** run `./scripts/reset.sh` and then `./scripts/start.sh`.
