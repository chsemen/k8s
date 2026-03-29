package main

import (
	"fmt"
	"syscall"
)

func main()  {
	pid := syscall.Getpid()
	tid := syscall.Gettid()
	fmt.Printf("in main pid: %d, tid: %d\n", pid, tid)

	// goroutine
	go func ()  {
		pid := syscall.Getpid()
		tid := syscall.Gettid()
		fmt.Printf("in goroutine pid: %d, tid: %d\n", pid, tid)
		syscall.Pause()	
	}()

	syscall.Pause()	
}