# https://docs.docker.com/reference/dockerfile/
# docker build . -t registry.local:5000/library/app-boot:1.0.0

# FROM scratch + ADD rootfs.tgz -> FROM blobs

FROM docker.io/library/eclipse-temurin:21.0.9_10-jdk@sha256:394d6d58b8d6827cace56b030be5e6bae169acc659013bf68a5f9fc3d5d88504 AS build

WORKDIR /opt/app
# bad practice
# COPY . . 

COPY .mvn .mvn
COPY mvnw .

# rare changes
COPY pom.xml .

# Typical mistake: COPY src . -> src/* -> WORKDIR
COPY src src 

# # anti-pattern: big run
# RUN --mount=type=bind,source=src,target=src \
#     set -eux; \
#     ./mvnw package ; \
#     cp target/boot-web-maven-0.0.1-SNAPSHOT.jar /app.jar ; \
#     rm -rf /opt/app

RUN ./mvnw package

# TODO: add digest
FROM gcr.io/distroless/java21-debian13:nonroot AS release

WORKDIR /opt/app

COPY --from=build /opt/app/target/boot-web-maven-0.0.1-SNAPSHOT.jar app.jar

USER 65532:65532

EXPOSE 8080/tcp

CMD ["app.jar"]

# docker build . --progress plain --target release -t registry.local:5000/library/app-boot:1.0.0