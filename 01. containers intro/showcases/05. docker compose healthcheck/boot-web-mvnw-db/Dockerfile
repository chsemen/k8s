# docker build --target deps --progress plain . -t registry.local:5000/app/javaapp-deps:1.0.0
FROM docker.io/library/eclipse-temurin:21.0.9_10-jdk@sha256:394d6d58b8d6827cace56b030be5e6bae169acc659013bf68a5f9fc3d5d88504 AS deps

WORKDIR /build
COPY .mvn .mvn
COPY mvnw .

COPY pom.xml .

RUN ./mvnw --no-transfer-progress --batch-mode org.apache.maven.plugins:maven-dependency-plugin:3.9.0:go-offline

## Build Stage (not depends in Dockerfile terms on deps)
FROM registry.local:5000/app/javaapp-deps:1.0.0 AS build

COPY src src
RUN ./mvnw --offline -Dmaven.test.skip=true package
# you can move next step to pom.xml (build -> finalName)
RUN mv target/boot-web-maven-db-0.0.1-SNAPSHOT.jar target/app.jar

## Layers Stage (https://docs.spring.io/spring-boot/reference/packaging/container-images/dockerfiles.html)
FROM build AS layers
RUN java -Djarmode=tools -jar target/app.jar extract --layers --destination extracted

COPY src src
RUN ./mvnw --offline -Dmaven.test.skip=true package

## Build Healthcheck Stage
FROM registry.local:5000/app/javaapp-deps:1.0.0 AS buildhealth

COPY health health
RUN javac health/Health.java
RUN jar --create --file health.jar health

## Release Stage
# docker build -f Dockerfile.extreme.bootlayers --target release --network none  --progress plain . -t registry.local:5000/app/javaapp-distroless-layers:1.0.0
FROM gcr.io/distroless/java21-debian13:nonroot@sha256:a7b960bca36ab6f3cace60b7853147ec75ef5e846498ec86394e4aed1a93eed1 AS release
# --from=staget <FULL_PATH>
WORKDIR /app
COPY --from=buildhealth /build/health.jar health.jar
COPY --from=layers /build/extracted/dependencies/ .
COPY --from=layers /build/extracted/spring-boot-loader/ .
COPY --from=layers /build/extracted/snapshot-dependencies/ .
COPY --from=layers /build/extracted/application/ .

# # only documentation (good)
EXPOSE 8080

# non root
# non existing user
USER 65532

HEALTHCHECK --start-period=30s CMD ["java", "-cp", "health.jar", "health.Health"]

# ENTRYPOINT ["java", "-jar"]
CMD ["app.jar"]

# WANT -> "java -jar app.jar"

