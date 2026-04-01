FROM golang:1.25 AS builder
WORKDIR /build
COPY go.mod go.sum main.go ./
RUN go build -o app.bin .

FROM scratch AS release
COPY --from=builder /build/app.bin .
CMD ["/app.bin"]
