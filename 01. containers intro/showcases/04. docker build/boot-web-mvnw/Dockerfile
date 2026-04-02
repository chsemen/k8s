# docker build --target release --network none  --progress plain . -t registry.local:5000/app/javaapp-distroless:1.0.0
# TODO: add digest
FROM registry.local:5000/app/javaapp-deps:1.0.0 AS build

WORKDIR /opt/app

COPY src src 

RUN ./mvnw --offline -Dmaven.test.skip=true package

FROM registry.local:5000/app/javaapp-deps:1.0.0 AS buildhealth

WORKDIR /opt/app

COPY health health

RUN javac health/Health.java

RUN jar --create --file health.jar health

# TODO: add digest
FROM gcr.io/distroless/java21-debian13:nonroot AS release

WORKDIR /opt/app

COPY --from=build /opt/app/target/boot-web-maven-0.0.1-SNAPSHOT.jar app.jar

USER 65532:65532

EXPOSE 8080/tcp

CMD ["app.jar"]
