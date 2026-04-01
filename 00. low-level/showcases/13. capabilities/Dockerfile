FROM ubuntu
RUN apt-get update && apt-get install -y --no-install-recommends \
    curl \
    netcat-traditional \
    libcap2-bin && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --chown=9000:9000 http.bin . 
RUN setcap 'cap_net_bind_service=+ep' http.bin

CMD ["/app/http.bin"]
