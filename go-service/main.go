package main

import (
	"fmt"
	"net/http"
	"os"
)

func healthHandler(w http.ResponseWriter, r *http.Request) {
	w.Header().Set("Content-Type", "text/plain; charset=utf-8")
	_, _ = fmt.Fprintln(w, "ok")
}

func greeting() string {
	if value := os.Getenv("GREETING"); value != "" {
		return value
	}
	return "hello-from-go"
}

func main() {
	mux := http.NewServeMux()
	mux.HandleFunc("/health", healthHandler)
	fmt.Printf("%s (go) listening on :8080\n", greeting())
	if err := http.ListenAndServe(":8080", mux); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
