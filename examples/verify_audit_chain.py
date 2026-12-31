#!/usr/bin/env python3
"""Independent Zero-PHI Hash-Chained Audit Log Verifier for Dreadnaut PoDI logs.

Verifies:
  1. Every entry's SHA-256 matches its canonical body (zero post-hoc tampering).
  2. Every entry's `prev_entry_sha256` links cleanly to the preceding `receipt_sha256`.
  3. Zero raw prompt or output text fields exist in any log entry.
"""
import hashlib
import json
import sys
from pathlib import Path


def verify_audit_chain(path: Path) -> None:
    lines = [ln.strip() for ln in path.read_text(encoding="utf-8").splitlines() if ln.strip()]
    if not lines:
        raise SystemExit("ERROR: Empty audit log")

    expected_prev = "0" * 64
    forbidden_keys = {"prompt", "output", "text", "messages", "content"}

    for idx, raw in enumerate(lines, 1):
        rec = json.loads(raw)
        assert rec.get("zero_phi_guaranteed") is True, f"Line {idx}: zero_phi_guaranteed missing"
        assert not (forbidden_keys & set(rec.keys())), f"Line {idx}: forbidden raw text field found!"
        assert rec["prev_entry_sha256"] == expected_prev, f"Line {idx}: broken hash chain!"

        marker = ',"receipt_sha256":"'
        pos = raw.rfind(marker)
        assert pos > 0, f"Line {idx}: missing receipt_sha256"
        canonical_body = raw[:pos] + "}"
        computed = hashlib.sha256(canonical_body.encode("utf-8")).hexdigest()
        assert computed == rec["receipt_sha256"], f"Line {idx}: SHA-256 mismatch ({computed} != {rec['receipt_sha256']})"
        expected_prev = rec["receipt_sha256"]

    print(f"[PASS] Verified {len(lines)} Zero-PHI hash-chained PoDI audit entries in {path}")
    print(f"       Chain Head SHA-256: {expected_prev}")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        raise SystemExit("Usage: python verify_audit_chain.py <audit.jsonl>")
    verify_audit_chain(Path(sys.argv[1]))
