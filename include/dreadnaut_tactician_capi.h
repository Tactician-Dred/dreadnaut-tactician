#pragma once
/* Dreadnaut Tactician V2 — Native Enterprise C ABI (`UPG-02`)
 * Zero third-party dependencies. Stable C99 ABI callable from C, C++, Rust, Go, C#, and Python ctypes.
 */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
  #ifdef DRN_TACTICIAN_BUILD_DLL
    #define DRN_API __declspec(dllexport)
  #else
    #define DRN_API __declspec(dllimport)
  #endif
#else
  #define DRN_API __attribute__((visibility("default")))
#endif

typedef struct drn_ctx drn_ctx_t;

typedef struct drn_stats {
    double   prefill_tok_s;
    double   decode_tok_s;
    double   ram_mb;
    uint64_t logit_hash;
    int32_t  prompt_tokens;
    int32_t  generated_tokens;
    int32_t  prefix_reused;
    int32_t  cached_tail;
    int32_t  vocab_size;
    int32_t  is_ready;
} drn_stats_t;

/* Initialize persistent deterministic Tactician engine handle. Returns NULL on failure. */
DRN_API drn_ctx_t* drn_init(
    const char* model_path,
    const char* tokenizer_path,
    const char* gpu_mode,
    int32_t     threads,
    int32_t     max_ctx,
    const char* kv_mode
);

/* Begin deterministic generation from raw UTF-8 prompt (uses built-in C++ BPE tokenizer). Returns 0 on OK. */
DRN_API int32_t drn_begin(
    drn_ctx_t*  ctx,
    const char* prompt_utf8,
    int32_t     max_gen,
    int32_t     enable_logit_hash
);

/* Begin deterministic generation from pre-tokenized token IDs. Returns 0 on OK. */
DRN_API int32_t drn_begin_ids(
    drn_ctx_t*     ctx,
    const int32_t* token_ids,
    int32_t        num_ids,
    int32_t        max_gen,
    int32_t        enable_logit_hash
);

/* Retrieve next generated token piece (UTF-8) and token ID. Returns 1 if token yielded, 0 if finished, <0 on error. */
DRN_API int32_t drn_next(
    drn_ctx_t* ctx,
    char*      piece_buf,
    int32_t    piece_buf_len,
    int32_t*   out_tok_id
);

/* Reset all KV and recurrent SSM states cleanly. Returns 0 on OK. */
DRN_API int32_t drn_reset(drn_ctx_t* ctx);

/* Query deterministic telemetry & last logit hash. Returns 0 on OK. */
DRN_API int32_t drn_stat(drn_ctx_t* ctx, drn_stats_t* out_stats);

/* Hot-swap a .dredlora cartridge in <10 ms. Pass NULL/"" to clear back to Base. Returns 0 on OK. */
DRN_API int32_t drn_set_lora(drn_ctx_t* ctx, const char* lora_path, float scale_override);

/* UPG-27: Set effort-gated looped refinement depth (1..3). Returns 0 on OK. */
DRN_API int32_t drn_set_loop_depth(drn_ctx_t* ctx, int32_t depth);

/* UPG-41: Cryptographically zeroize KV/SSM/VRAM activation buffers immediately. Returns 0 on OK. */
DRN_API int32_t drn_zeroize(drn_ctx_t* ctx);

/* Destroy engine handle and release all resources. */
DRN_API void drn_free(drn_ctx_t* ctx);

#ifdef __cplusplus
}
#endif
