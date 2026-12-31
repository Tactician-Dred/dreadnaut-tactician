# Security Policy — Dreadnaut Tactician

## Security Invariants
1. **Zero Outbound Telemetry & Air-Gap Readiness:** Dreadnaut Tactician binaries make zero outbound network connections during inference, verification, or local serving.
2. **Loopback-Locked Local HTTP Server:** `dred serve` binds strictly to `127.0.0.1` by default so local API endpoints are never accidentally exposed to untrusted LANs or public networks.
3. **Zero-PHI Cryptographic Receipts (`--receipt` / `--audit-log`):** Receipts and tamper-evident hash-chained JSONL audit logs record only SHA-256 fingerprints (`prompt_sha256`, `output_sha256`, `raw_float32_logit_hash`, `prev_entry_sha256`). Raw user prompts, model outputs, secrets, and patient PHI are never written to receipt or audit files.
4. **Static Zero-DLL Distribution:** Compiled Windows release binaries depend strictly on native Windows OS system libraries (`KERNEL32.dll`, `WS2_32.dll`, Windows UCRT) and optional user-installed GPU drivers (`nvcuda.dll`, `vulkan-1.dll`).

## Reporting a Vulnerability
If you discover a security issue in the Runtime Binaries, HTTP server, or receipt verification format, please open a private GitHub Security Advisory on this repository or contact Axiom Integrated Machines directly before public disclosure.
