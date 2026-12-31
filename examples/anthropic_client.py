#!/usr/bin/env python3
"""Anthropic Messages API client talking to Dreadnaut's zero-Python `dred serve` server."""
import json
import urllib.request

URL = "http://127.0.0.1:8899/v1/messages"

payload = {
    "model": "llama3.2-3b",
    "max_tokens": 64,
    "messages": [
        {"role": "user", "content": "What is the capital of Germany? Answer in one word."}
    ],
}

req = urllib.request.Request(
    URL,
    data=json.dumps(payload).encode("utf-8"),
    headers={"Content-Type": "application/json", "anthropic-version": "2023-06-01"},
    method="POST",
)
with urllib.request.urlopen(req, timeout=30) as resp:
    body = json.loads(resp.read().decode("utf-8"))

print("Reply:", body["content"][0]["text"].strip())
print("PoDI Receipt:", json.dumps(body.get("dreadnaut_podi", {}), indent=2))
