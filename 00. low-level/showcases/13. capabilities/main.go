package main

import (
	"log"
	"net/http"
	"syscall"
)

func main() {
	// FIXME: go style
	http.HandleFunc("/", func(writer http.ResponseWriter, request *http.Request) {
		body := []byte("Go OK\n") // string -> byte
		writer.WriteHeader(200)
		n, err := writer.Write(body)
		if err != nil {
			log.Print(err)
			return
		}
		if n != len(body) {
			log.Print("can't write full response")
			return
		}
	})
	if err := http.ListenAndServe("localhost:80", nil); err != nil {
		log.Printf("can't bind to localhost:80, %v\n", err)
	}

	syscall.Pause()	
}
