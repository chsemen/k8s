#!/bin/bash

# TODO: directories

docker run -it -e POSTGRES_DB=productsdb -e POSTGRES_USER=productsapp -e POSTGRES_PASSWORD=secret -v "$PWD/docker-entrypoint-initdb.d":/docker-entrypoint-initdb.d:ro -p 15432:5432 postgres:18.0-alpine3.22 postgres -c log_statement=all
