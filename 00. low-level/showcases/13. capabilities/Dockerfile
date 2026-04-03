FROM ubuntu
RUN apt-get update && apt-get install -y --no-install-recommends \
    curl \
    netcat-traditional \
    libcap2-bin && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --chown=0:0 http.bin . 
RUN chmod u+s,o+x http.bin

# COPY --chown=9000:9000 http.bin . 
# RUN setcap 'cap_net_bind_service=+ep' http.bin

USER 9000:9000

CMD ["/app/http.bin"]
