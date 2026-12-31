#!/usr/bin/env python3
"""OpenAI-compatible client talking to Dreadnaut's zero-Python `dred serve` server.

Start the server first:
  dred.exe serve llama3.2-3b --port 8899 --kv fp16
"""
import json
import urllib.request

URL = "http://127.0.0.1:8899/v1/chat/completions"

payload = {
    "model": "llama3.2-3b",
    "max_tokens": 64,
    "stream": False,
    "messages": [
        {"role": "user", "content": "Explain deterministic AI in two short sentences."}
    ],
}

req = urllib.request.Request(
    URL,
    data=json.dumps(payload).encode("utf-8"),
    headers={"Content-Type": "application/json"},
    method="POST",
)
with urllib.request.urlopen(req, timeout=30) as resp:
    logit_hash = resp.headers.get("X-Dred-Logit-Hash")
    receipt_sha = resp.headers.get("X-Dred-Receipt-Sha256")
    body = json.loads(resp.read().decode("utf-8"))

print("Reply:", body["choices"][0]["message"]["content"].strip())
print("X-Dred-Logit-Hash:     ", logit_hash)
print("X-Dred-Receipt-Sha256: ", receipt_sha)
