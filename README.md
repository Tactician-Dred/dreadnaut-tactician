# DREADNAUT TACTICIAN (`dred`)

**`0xd98dab3c17ea29e8` reproduced bit-for-bit across `32,833,536` raw IEEE-754 float32 logit bits — across 3 Operating Systems (Windows 11, macOS 15, Ubuntu 24.04 Linux) and 5 Hardware Vendors (Intel CPU & UHD 750 iGPU, AMD EPYC Zen 3/5, Apple M2 Pro CPU & Metal GPU via MoltenVK, ARM Neoverse-V3/N2, and NVIDIA RTX 2080/3050 across CUDA & Vulkan), including live contention (`64` threads pinned to `1` single core at `BelowNormal` priority with hostile `AboveNormal` CPU burners, 32 Chrome tabs, and BlueStacks 5 playing a game) and 35 CPU thread counts (`1..64`, including primes).**

Download the zero-DLL binary for your OS ([GitHub Release `v2.0.0`](https://github.com/Tactician-Dred/dreadnaut-tactician/releases/tag/v2.0.0) — `4.53 MiB` Windows · `1.61 MiB` macOS Apple Silicon · `4.59 MiB` Linux x64 · `2.69 MiB` Linux ARM64) + **`1.58 GiB`** `DRED-Llama-3.2-3B` model ([HuggingFace `Tactician-Dred/DRED-Llama-3.2-3B`](https://huggingface.co/Tactician-Dred/DRED-Llama-3.2-3B) — `dred_llama32_3b_master.drntac`, `1,700,392,960` bytes, SHA-256 `e35afbe9c6ff54f5dbe4bff3da424467c4c81b18fc74ad8d8f8e1c487acc263e`), run one command, and verify the exact same hash on your own desk in 30 seconds:

```powershell
# Windows x64 — Full 4-way cross-silicon verify (CPU AVX2, AVX-512, CUDA, Vulkan)
.\dred.exe verify llama3.2-3b --kv q8

# Windows x64 — Exact copy-paste 1-core x 64-thread BelowNormal starvation test (expected hash: 0xd98dab3c17ea29e8)
$p = Start-Process -FilePath ".\bin\dreadnaut_tactician_v2_35b_avx2.exe" -ArgumentList '--model ".\models\dred_llama32_3b\dred_llama32_3b_master.drntac" --gpu off --threads 64 --kv-mode q8 --max-ctx 256 --max-gen 8 --logit-hash --prompt-ids 128000,791,6864,315,9822,374,12366,13,791,6864,315,9822,374' -NoNewWindow -PassThru
$p.ProcessorAffinity = [IntPtr]0x1; $p.PriorityClass = 'BelowNormal'; $p.WaitForExit()
```

```bash
# macOS Apple Silicon (ARM64 NEON + Metal/MoltenVK) / Linux x86-64 / Linux ARM64
./dred verify llama3.2-3b --kv q8
```

### 1. Live Cross-OS & Cross-Vendor Silicon Proof — `DRED-Llama-3.2-3B` (`3` OSes × `5` Vendors = 1 Unique Hash, `0` Bits Drift)

*Provenance note (all rows below are first-party runs by Axiom Integrated Machines — Windows rows on our physical desk bench; macOS and Linux rows on standard GitHub Actions hosted runners `macos-15`, `ubuntu-24.04`, and `ubuntu-24.04-arm`. Independent third-party verifications are open now via the 30-second command above.)*

| OS, Host / Provider & Silicon | Backend / ISA | Configuration | Raw Float32 Logit Hash (`32,833,536` bits) | Measured Decode |
|---|---|---|---|---|
| **Windows 11 — Desk Bench (`i9-11900K`, Core-Pinned Contention)** | `AVX2` pinned to **1–2 cores (`0x1`/`0x3`)**, `BelowNormal` + hostile `AboveNormal` CPU burners | **`1C×64T`** (64× single-core starvation), **`2C×43T`** (prime), **`1C×16T`** + 32 Chrome tabs & BlueStacks 5 game | **`0xd98dab3c17ea29e8`** | `0.25–1.18 tok/s` |
| **Windows 11 — Desk Bench (`Intel(R) UHD Graphics 750` iGPU)** | Vulkan 1.1 (`shaderFloat64=false`) | `28/28` layers resident in iGPU, `--kv-mode q8` | **`0xd98dab3c17ea29e8`** | `3.07 tok/s` |
| **Windows 11 — Desk Bench (`NVIDIA GeForce RTX 2080`)** | CUDA (Driver-Only, 0 NVRTC) | `28/28` layers, `--kv-mode q8` | **`0xd98dab3c17ea29e8`** | `124.47 tok/s` |
| **Windows 11 — Desk Bench (`NVIDIA GeForce RTX 3050`)** | CUDA (Driver-Only, 0 NVRTC) | `28/28` layers, `--kv-mode q8` | **`0xd98dab3c17ea29e8`** | `69.78–74.34 tok/s` |
| **Windows 11 — Desk Bench (`NVIDIA GeForce RTX 2080`)** | Vulkan 1.1 (Zero CUDA) | `28/28` layers, `--kv-mode q8` | **`0xd98dab3c17ea29e8`** | `73.76 tok/s` |
| **Windows 11 — Desk Bench (`NVIDIA GeForce RTX 3050`)** | Vulkan 1.1 (Zero CUDA) | `28/28` layers, `--kv-mode q8` | **`0xd98dab3c17ea29e8`** | `48.54 tok/s` |
| **Windows 11 — Desk Bench (`Intel Core i9-11900K`, AVX-512 off)** | x86-64 CPU `AVX2` (`ZMM=0`) | **35 thread counts `1..64`** (incl. primes `7,11,43,47,53,59`) | **`0xd98dab3c17ea29e8`** | `38.03–40.61 tok/s` |
| **Windows 11 — Desk Bench (`Intel Core i9-11900K`, AVX-512 on)** | x86-64 CPU `AVX-512+VNNI` | Prime thread counts `7, 11, 43, 59` + default | **`0xd98dab3c17ea29e8`** | `32.95–36.95 tok/s` |
| **macOS 15 — GitHub Actions `macos-15` (`Apple M2 Pro (Virtual)`)** | Apple Silicon `ARM64 NEON` (`SDOT`) | First-party CI run, thread counts `T=1, 3, 7` + default | **`0xd98dab3c17ea29e8`** | `25.22 tok/s` |
| **macOS 15 — GitHub Actions `macos-15` (`Apple M2 Pro` Metal GPU)** | Vulkan 1.1 via `MoltenVK` (strict IEEE-754) | First-party CI run, `28/28` layers on Apple GPU (`dred verify`: `2/2 PASS`) | **`0xd98dab3c17ea29e8`** | `14.37 tok/s` |
| **Ubuntu 24.04 — GitHub Actions `ubuntu-24.04` (`AMD EPYC 9V45` Zen 5)** | x86-64 CPU `AVX2` & `AVX-512+VNNI` | First-party CI run (Azure VM), `dred verify`: `2/2 PASS` (`11.56` AVX2 / `12.36` AVX-512) | **`0xd98dab3c17ea29e8`** | `11.56–12.36 tok/s` |
| **Ubuntu 24.04 — GitHub Actions `ubuntu-24.04` (`AMD EPYC 7763` Zen 3)** | x86-64 CPU `AVX2` | First-party CI run (Azure VM), `dred verify`: `1/1 PASS` | **`0xd98dab3c17ea29e8`** | `6.73 tok/s` |
| **Ubuntu 24.04 — GitHub Actions `ubuntu-24.04-arm` (`ARM Neoverse-V3` & `N2`)** | ARM64 CPU `NEON` (`SDOT`) | First-party CI run (Azure ARM64 VM), `T=1, 3, 7` + default (`8.11` V3 / `6.08` N2) | **`0xd98dab3c17ea29e8`** | `6.08–8.11 tok/s` |

**Main Rig Test Bench (Every Row Above Comes Off One Physical Box Under Active Contention):** `ASUS Z590-A`, `Intel Core i9-11900K` (8C/16T), **`48 GB` mixed dual-channel `DDR4-3200`** (`2×16 GB G.SKILL Trident Z Royal Silver` + `2×8 GB PNY XLR8 Gaming`), `RTX 2080` (8 GB), `RTX 3050` (8 GB), `Intel UHD Graphics 750` iGPU, NVMe boot load (`100%` RAM/VRAM-resident during decode—disk speed affects boot only, not decode `tok/s`). *Measured under live host contention (32 Chrome tabs across 2 instances, BlueStacks 5 actively running a game, Bluetooth audio streaming) plus deliberate 1-core/2-core `BelowNormal` thread starvation (`1C×64T` with competing `AboveNormal` burners). Clean idle runs on matched DDR4/DDR5 kits will beat these `tok/s` numbers, while the logit hash `0xd98dab3c17ea29e8` stays bit-identical.*
**Sealed Model File Identity:** `dred_llama32_3b_master.drntac` · `1,700,392,960` bytes · SHA-256 `e35afbe9c6ff54f5dbe4bff3da424467c4c81b18fc74ad8d8f8e1c487acc263e`

### 2. Multi-Machine Physical LAN Cross-Generation Proof — `IBM Granite 4.2 8B DRED` (`109,182,976` Logit Bits, `0` Bits Drift)

Every profile below is a separate physical machine in the room (zero cloud GPUs, zero extrapolated hardware):

| Physical Machine in Room | Backend / ISA | Raw Float32 Logit Hash (`109,182,976` bits) | Measured Decode |
|---|---|---|---|
| **PC #1 (Main Rig, `i9-11900K`) — `NVIDIA RTX 2080`** | CUDA | **`0xe1e5f1e6af115268`** | `42.26 tok/s` |
| **PC #1 (Main Rig, `i9-11900K`) — `NVIDIA RTX 3050`** | Vulkan 1.1 | **`0xe1e5f1e6af115268`** | `19.04 tok/s` |
| **PC #2 — `Intel Core i7-8700` (Coffee Lake, Zero GPU)** | Pure x86-64 `AVX2` (`ZMM=0`) | **`0xe1e5f1e6af115268`** | `4.70 tok/s` |
| **PC #3 — 12-Year-Old 4th-Gen `Intel Haswell` (Zero GPU)** | Pure x86-64 `AVX2` (`ZMM=0`) | **`0xe1e5f1e6af115268`** | `1.19 tok/s` |

*Same `.drntac` model file runs unmodified across every backend and machine above.*

---

### Equal Firepower. Zero Gatekeeping. Zero Cloud Rent.

**Axiom Integrated Machines** builds the **Dreadnaut** sovereign compute ecosystem from first principles—engineered for independent builders, clinics, researchers, and enterprises that need verifiable, air-gapped, zero-subscription AI execution.

**Dreadnaut Tactician** is a single-drop, zero-dependency local AI inference runtime delivering **0-Bit Cross-Silicon Proof of Deterministic Inference (PoDI)** across **CPU (AVX2 / AVX-512 / Apple Silicon ARM64 NEON)**, **NVIDIA CUDA**, and **cross-vendor Vulkan 1.1 (Intel UHD/Arc iGPU & dGPU, AMD Radeon/Instinct, Apple MoltenVK, NVIDIA)**.

---

## Why Dreadnaut?

| Capability | Dreadnaut Tactician (`dred`) | Standard Local Runners |
|---|---|---|
| **0-Bit Cross-Silicon Determinism (`CPU == GPU`)** | **Yes** — identical raw IEEE-754 float32 logits across AVX2, AVX-512, ARM64 NEON, CUDA, & Vulkan (incl. Intel iGPU) | No — floating-point drift across threads & vendors |
| **Runtime Footprint & Dependencies** | **Single ~3.3 MB static zero-DLL binary** (zero Python, zero Docker, zero CUDA Toolkit / NVRTC) | 80 MB–4 GB+ runtimes / Python / containers |
| **Hardware Support Out of the Box** | **CPU (AVX2/AVX-512/ARM64 NEON) + NVIDIA CUDA (standard display driver) + AMD/Intel/Apple Vulkan 1.1 (MoltenVK)** | Often CUDA-first or fragmented forks |
| **Zero-Python Local API Server** | **Built-in OpenAI `/v1/chat/completions` (SSE) + Anthropic `/v1/messages` + `/v1/edits` + DLP (`enforce`/`shadow`)** | Requires external Python/Go/Docker proxy |
| **Zero-PHI Cryptographic Audit & Memory Hygiene** | **SHA-256 PoDI receipts, hash-chained JSONL logs, authenticated `DRNENV01` models, & explicit VRAM/RAM `ZEROIZE`** | None |
| **Embeddable Native C ABI** | **`dreadnaut_tactician.dll` + `dreadnaut_tactician_capi.h`** | Subprocess / HTTP wrapper required |
| **Sub-15 ms Adapter Hot-Swap & KV Isolation** | **Yes** — zero cross-contamination across adapter switches | Cold model reload |
| **Deterministic JSON Mode (`--json`)** | **Yes** — 0-bit identical structured output across CPU & GPU | Probabilistic |

---

## The 30-Second Verification Challenge (Run It Yourself)

Download the **`4.52 MB`** binary package + **`1.58 GiB`** `DRED-Llama-3.2-3B` model (`dred_llama32_3b_master.drntac` + `tokenizer.json`), drop the model into `./models/dred_llama32_3b/`, and run one command:

```powershell
.\dred.exe verify llama3.2-3b --kv q8
```

**Expected Output (Every Backend Must Produce Exact Hash `0xd98dab3c17ea29e8`):**

```text
========================================================================
  DRED 0-BIT CROSS-SILICON DETERMINISM VERIFICATION
  Model: llama3.2-3b (1.70 GB, llama3_dense) | KV: q8
========================================================================
  [OK]   CPU_AVX2         hash=0xd98dab3c17ea29e8 | bits=32833536   | decode=39.87 tok/s
  [OK]   CPU_AVX512_VNNI  hash=0xd98dab3c17ea29e8 | bits=32833536   | decode=36.95 tok/s
  [OK]   GPU_CUDA         hash=0xd98dab3c17ea29e8 | bits=32833536   | decode=123.86 tok/s
  [OK]   GPU_VULKAN       hash=0xd98dab3c17ea29e8 | bits=32833536   | decode=50.76 tok/s
------------------------------------------------------------------------
  VERDICT: CERTIFIED_0BIT_CROSS_SILICON_PASS (4/4 backends matched 0-bit exact IEEE-754 logits!)
========================================================================
```

**Exact Reproducibility Specification (Zero Hidden State, Tokenizer-Independent, Thread-Invariant):**
- **Direct Command (any thread count `1..N`, any GPU `off|cuda:0|vulkan:0`):**
  ```powershell
  .\bin\dreadnaut_tactician_v2_35b_avx2.exe --model .\models\dred_llama32_3b\dred_llama32_3b_master.drntac --gpu cuda:0 --threads 8 --kv-mode q8 --max-ctx 256 --max-gen 8 --logit-hash --prompt-ids 128000,791,6864,315,9822,374,12366,13,791,6864,315,9822,374
  ```
- **Prompt Token IDs (13 raw Llama-3 tokens — bypasses tokenizer version drift):** `128000,791,6864,315,9822,374,12366,13,791,6864,315,9822,374` (`<|begin_of_text|>The capital of France is Paris.The capital of France is`)
- **Decoding Parameters:** Greedy `argmax` (`temperature=0`, `top_k=1`, `repeat_penalty=1.0`, no RNG/seed), `--kv-mode q8`, `--max-ctx 256`, `--max-gen 8`
- **Verified Invariance (50/50 Live Configurations = 1 Unique Hash):** `0xd98dab3c17ea29e8` (`32,833,536` float32 logit bits per run, `1.64B` total bits across 50 runs) verified bit-identical across **35 distinct CPU thread counts from `1` through `64`** (`1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 16, 18, 20, 21, 24, 25, 28, 30, 32, 35, 36, 40, 43, 47, 48, 50, 53, 56, 59, 60, 62, 64`—including odd and prime thread counts up to 4× core oversubscription), **core-pinned `BelowNormal` thread starvation (`1C×16T`, `2C×43T` prime, `1C×64T` under active `AboveNormal` CPU burners)**, **AVX2**, **AVX-512+VNNI** (prime counts `7, 11, 43, 59`), **non-x86 Portable / ARM64 math path** (`1, 7, 16` threads), **RTX 2080 CUDA**, **RTX 3050 CUDA**, **RTX 2080 Vulkan**, **RTX 3050 Vulkan**, and **Intel(R) UHD Graphics 750 iGPU Vulkan 1.1** (`28/28` layers in iGPU, `shaderFloat64=false`).

**Platform & Binary Matrix (All 4 Platforms Live & 0-Bit Certified on [Release `v2.0.0`](https://github.com/Tactician-Dred/dreadnaut-tactician/releases/tag/v2.0.0)):**
| Target Platform | Release Package | Execution Backends | Status |
|---|---|---|---|
| **Windows x64** | `dreadnaut-tactician-v2.0.0-win64.zip` (`4.53 MiB`) | CPU AVX2, CPU AVX-512+VNNI, NVIDIA CUDA (driver-only), Vulkan 1.1 (Intel UHD 750 iGPU / AMD / NVIDIA) | **Live & 0-Bit Certified (`0xd98dab3c17ea29e8`, `50/50`)** |
| **macOS Apple Silicon (M1–M4 ARM64)** | `dreadnaut-tactician-v2.0.0-macos-arm64.tar.gz` (`1.61 MiB`) | Native ARM64 NEON `SDOT` CPU + **Apple Metal GPU via MoltenVK** (`dred` + `libdreadnaut_tactician.dylib`, zero non-Apple dylibs) | **Live & 0-Bit Certified on `Apple M2 Pro` (`0xd98dab3c17ea29e8`, `2/2` CPU + Metal GPU)** |
| **Linux x86-64** | `dreadnaut-tactician-v2.0.0-linux-x64.tar.gz` (`4.59 MiB`) | CPU AVX2, CPU AVX-512+VNNI, `libcuda.so.1`, `libvulkan.so.1` (`dred` + `libdreadnaut_tactician.so`) | **Live & 0-Bit Certified on `AMD EPYC 9V45` & `7763` (`0xd98dab3c17ea29e8`, `2/2` AVX2 + AVX-512)** |
| **Linux ARM64 (DGX Spark / Graviton / Jetson)** | `dreadnaut-tactician-v2.0.0-linux-arm64.tar.gz` (`2.69 MiB`) | Native ARM64 NEON `SDOT` CPU + `libcuda.so.1` / `libvulkan.so.1` | **Live & 0-Bit Certified on `ARM Neoverse-V3` & `N2` (`0xd98dab3c17ea29e8`, `T=1,3,7`)** |

*Same `.drntac` model files run unmodified across Windows, macOS Apple Silicon, and Linux.*

See the signed JSON receipt in [`receipts/4way_cross_silicon_cert_llama32_3b.json`](receipts/4way_cross_silicon_cert_llama32_3b.json).

---

## 30-Second Quick Start (Windows x64)

1. Download **`dreadnaut-tactician-v2.0.0-win64.zip`** (or the macOS Apple Silicon / Linux tarball) from [GitHub Releases `v2.0.0`](https://github.com/Tactician-Dred/dreadnaut-tactician/releases/tag/v2.0.0) and extract it.
2. Download `dred_llama32_3b_master.drntac` + `tokenizer.json` from [huggingface.co/Tactician-Dred/DRED-Llama-3.2-3B](https://huggingface.co/Tactician-Dred/DRED-Llama-3.2-3B) into `./models/dred_llama32_3b/` (or set `DRED_MODELS_DIR`).
3. Run:

```powershell
# List installed local DRED models
.\dred.exe list

# Prove 0-bit cross-silicon determinism on your own CPU & GPU
.\dred.exe verify llama3.2-3b --kv q8 --receipt my_proof.json

# 1-command live streaming chat (auto-selects CPU/GPU and chat template)
.\dred.exe run llama3.2-3b "Explain why deterministic AI matters for regulated industries."

# 0-bit deterministic JSON output + Zero-PHI receipt + hash-chained audit log
.\dred.exe run llama3.2-3b "Return JSON with keys city and country for Tokyo." --json --receipt proof.json --audit-log audit.jsonl

# Launch zero-Python OpenAI + Anthropic local server (VS Code, Cline, Continue, Open WebUI)
.\dred.exe serve llama3.2-3b --port 8899 --kv fp16
```

---

## Drop-In OpenAI & Anthropic API (Zero Python Server)

When running `dred.exe serve <model> --port 8899`, Dreadnaut binds strictly to **`127.0.0.1`** (air-gap safe) and serves:

- `GET  /health`
- `GET  /v1/models`
- `POST /v1/chat/completions` (OpenAI format, `stream: false` and live `stream: true` SSE)
- `POST /v1/messages` (Anthropic Messages API format)
- `POST / DELETE / GET /v1/edits` (Training-free hidden-state fact patching with zero base weight mutation)

Every response includes verifiable cryptographic & policy headers:
- `X-Dred-Logit-Hash` — 64-bit raw IEEE-754 float32 logit stream fingerprint
- `X-Dred-Receipt-Sha256` — SHA-256 hash of the Zero-PHI PoDI receipt
- `X-Dred-Policy-Mode` / `X-Dred-Dlp-Hits` — fail-closed outbound DLP policy status (`enforce` or `shadow`)

See ready-to-run client scripts in [`examples/`](examples/):
- [`examples/openai_client.py`](examples/openai_client.py)
- [`examples/anthropic_client.py`](examples/anthropic_client.py)
- [`examples/verify_audit_chain.py`](examples/verify_audit_chain.py)
- [`examples/c_abi_example.c`](examples/c_abi_example.c)

---

## Native C ABI (`include/dreadnaut_tactician_capi.h`)

Embed Dreadnaut directly inside C++, Rust, Unreal Engine, healthcare EMRs, financial pipelines, or industrial control software via `dreadnaut_tactician.dll`:

```c
#include "dreadnaut_tactician_capi.h"

drn_ctx_t* ctx = drn_init("models/dred_llama32_3b_master.drntac", "models/tokenizer.json", "cuda:0", 0, 2048, "fp16");
drn_begin(ctx, "What is the capital of France?", 32, 1);
// Stream tokens with drn_next(ctx, ...), hot-swap adapters with drn_set_lora(ctx, ...),
// tune reasoning passes with drn_set_loop_depth(ctx, 2), and wipe VRAM/RAM with drn_zeroize(ctx)
drn_free(ctx);
```

---

## Architecture & Security Boundaries

- **Air-Gap & Loopback Locked:** Zero cloud calls, zero telemetry, zero outbound network sockets.
- **Zero-PHI Audit Architecture:** Receipts and hash-chained JSONL logs record cryptographic hashes (`prompt_sha256`, `output_sha256`, `raw_float32_logit_hash`, `prev_entry_sha256`)—never raw user text or patient data.
- **Proprietary Core:** The Dreadnaut runtime internals and model conversion engine remain proprietary IP of **Axiom Integrated Machines**. Public releases ship compiled static binaries, C ABI headers, verification scripts, and hash-locked receipts so anyone can independently audit performance and 0-bit determinism.

---

## Enterprise, Clinical & Custom Model Inquiries

Need custom `.drntac` conversions, sealed domain cartridges, air-gapped clinic/enterprise deployments, or multi-node PoDI certification?

- **Company:** Axiom Integrated Machines
- **License:** See [`LICENSE`](LICENSE) and [`THIRD-PARTY-NOTICES.md`](THIRD-PARTY-NOTICES.md)
- **Security:** See [`SECURITY.md`](SECURITY.md)
