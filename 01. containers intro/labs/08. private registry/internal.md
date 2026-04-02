openssl req -new -subj "/C=RU/O=StudentOrg/OU=Dev/CN=registry.local" -addext "subjectAltName=DNS:registry.local,IP.1:127.0.0.1,IP.2:172.20.7.43" -sha384 -key registry.private.key -out registry.internal.csr

openssl x509 -req -set_serial 2 -not_before 20260301000000Z -not_after 20260501000000Z -copy_extensions copyall -CA ca.crt -sha384 -CAkey ca.private.key -in registry.internal.csr -out registry.internal.crt

docker run -d \
    -p 5000:5000 \
    -v "$PWD"/tls:/tls:ro \
    -v registry-storage:/var/lib/registry:rw \
    -e REGISTRY_HTTP_TLS_CERTIFICATE=/tls/registry.internal.crt \
    -e REGISTRY_HTTP_TLS_KEY=/tls/registry.private.key \
    -e OTEL_TRACES_EXPORTER=none \
    --restart always \
    --name registry \
    registry:3.0.0