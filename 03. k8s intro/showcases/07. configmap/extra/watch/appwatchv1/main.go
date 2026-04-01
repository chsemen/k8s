package main

import (
    "log"
    "github.com/fsnotify/fsnotify"
)

func main() {
    watcher, err := fsnotify.NewWatcher()
    if err != nil {
        log.Fatal(err)
    }
    defer watcher.Close()

    go func() {
        for {
            select {
            case event, ok := <-watcher.Events:
                if !ok {
                    return
                }
                log.Printf("event: %v\n", event)
                if event.Has(fsnotify.Write) {
                    log.Printf("modified file: %s\n", event.Name)
                }
            case err, ok := <-watcher.Errors:
                if !ok {
                    return
                }
                log.Printf("error: %v\n", err)
            }
        }
    }()

    err = watcher.Add("./configdir")
    if err != nil {
        log.Fatal(err)
    }
    err = watcher.Add("./configfile.config")
    if err != nil {
        log.Fatal(err)
    }

	log.Println("start watching")

    <-make(chan struct{})
}
