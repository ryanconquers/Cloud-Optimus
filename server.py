#!/usr/bin/env python3
"""
Cloud Optimus — Backend Server
Serves dashboard.html, saves config.json, runs the C++ binary, returns results.json.

Usage:
  1. Compile main.cpp:  g++ -O2 -o cloud_optimus main.cpp
  2. Run this server:   python3 server.py
  3. Open browser:      http://localhost:8080
"""

import json
import os
import subprocess
import sys
from http.server import BaseHTTPRequestHandler, HTTPServer

# ── CONFIG ──────────────────────────────────────────────────────────────────
PORT        = 8080
BINARY_NAME = "./simulator"   # change to "cloud_optimus.exe" on Windows
# ────────────────────────────────────────────────────────────────────────────


class Handler(BaseHTTPRequestHandler):

    def log_message(self, fmt, *args):
        print(f"[{self.address_string()}] {fmt % args}")

    # ── GET: serve static files ──────────────────────────────────────────────
    def do_GET(self):
        path = self.path.split("?")[0]  # strip query string

        if path == "/" or path == "/dashboard.html":
            self._serve_file("dashboard.html", "text/html")
        elif path == "/results.json":
            self._serve_file("results.json", "application/json")
        else:
            self._respond(404, "text/plain", b"Not found")

    # ── POST /run: save config + execute C++ binary ──────────────────────────
    def do_POST(self):
        if self.path != "/run":
            self._respond(404, "text/plain", b"Not found")
            return

        # Read and parse body
        length = int(self.headers.get("Content-Length", 0))
        body   = self.rfile.read(length)
        try:
            cfg = json.loads(body)
        except json.JSONDecodeError as e:
            self._json(400, {"error": f"Invalid JSON: {e}"})
            return

        # Write config.json for main.cpp to read
        try:
            with open("config.json", "w") as f:
                json.dump(cfg, f, indent=2)
        except IOError as e:
            self._json(500, {"error": f"Could not write config.json: {e}"})
            return

        # Run the compiled C++ binary
        if not os.path.isfile(BINARY_NAME.lstrip("./")):
            # Try bare name too (Windows / different CWD)
            binary = BINARY_NAME
        else:
            binary = BINARY_NAME

        try:
            result = subprocess.run(
                [binary],
                capture_output=True,
                text=True,
                timeout=60          # Branch & Bound safety timeout
            )
        except FileNotFoundError:
            self._json(500, {"error": f"Binary '{BINARY_NAME}' not found. Compile first: g++ -O2 -o cloud_optimus main.cpp"})
            return
        except subprocess.TimeoutExpired:
            self._json(500, {"error": "C++ binary timed out after 60 s."})
            return

        if result.returncode != 0:
            self._json(500, {
                "error": "Binary exited with errors.",
                "stderr": result.stderr,
                "stdout": result.stdout
            })
            return

        # Read the results.json the binary just wrote
        try:
            with open("results.json", "r") as f:
                data = json.load(f)
        except (FileNotFoundError, json.JSONDecodeError) as e:
            self._json(500, {"error": f"Could not read results.json: {e}", "stdout": result.stdout})
            return

        self._json(200, data)

    # ── Helpers ──────────────────────────────────────────────────────────────
    def _serve_file(self, filename, mime):
        try:
            with open(filename, "rb") as f:
                content = f.read()
            self._respond(200, mime, content)
        except FileNotFoundError:
            self._respond(404, "text/plain", f"{filename} not found".encode())

    def _json(self, status, obj):
        payload = json.dumps(obj).encode()
        self._respond(status, "application/json", payload)

    def _respond(self, status, mime, body):
        self.send_response(status)
        self.send_header("Content-Type", mime)
        self.send_header("Content-Length", len(body))
        self.send_header("Access-Control-Allow-Origin", "*")
        self.end_headers()
        self.wfile.write(body)


if __name__ == "__main__":
    print(f"\n{'='*48}")
    print(f"  Cloud Optimus — Backend Server")
    print(f"{'='*48}")
    print(f"  URL    : http://localhost:{PORT}")
    print(f"  Binary : {BINARY_NAME}")
    print(f"{'='*48}\n")

    if not os.path.exists(BINARY_NAME.lstrip("./")):
        print(f"  ⚠  WARNING: '{BINARY_NAME}' not found.")
        print(f"     Compile first:  g++ -O2 -o cloud_optimus main.cpp\n")

    server = HTTPServer(("", PORT), Handler)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nServer stopped.")
        sys.exit(0)