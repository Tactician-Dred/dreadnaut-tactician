/* Minimal C example embedding Dreadnaut Tactician via `dreadnaut_tactician.dll` */
#include <stdio.h>
#include "dreadnaut_tactician_capi.h"

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: c_abi_example <model_master.drntac> <tokenizer.json>\n");
        return 1;
    }
    drn_ctx_t* ctx = drn_init(argv[1], argv[2], "cuda:0", 0, 2048, "fp16");
    if (!ctx) {
        fprintf(stderr, "Failed to initialize Dreadnaut Tactician\n");
        return 2;
    }
    if (drn_begin(ctx, "What is the capital of France?", 24, 1) != 0) {
        fprintf(stderr, "drn_begin failed\n");
        drn_free(ctx);
        return 3;
    }
    char piece[256];
    int32_t tok_id = -1;
    while (drn_next(ctx, piece, (int32_t)sizeof(piece), &tok_id) > 0) {
        printf("%s", piece);
        fflush(stdout);
    }
    printf("\n");
    drn_stats_t st;
    if (drn_stat(ctx, &st) == 0) {
        printf("Logit Hash: 0x%016llx | Decode: %.2f tok/s\n",
               (unsigned long long)st.logit_hash, st.decode_tok_s);
    }
    drn_zeroize(ctx);
    drn_free(ctx);
    return 0;
}
