// SPDX-License-Identifier: Apache-2.0
// CPU-only functional fixture. Build once per backend and compare output bytes.
#include <chrono>
#include <fstream>
#include "flash_tier.cpp"

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::ofstream out(argv[1], std::ios::binary | std::ios::trunc);
    if (!out) return 2;
    // Fixed integer PRNG and valid finite MXFP4/UE8M0 weights. No model files.
    uint32_t rng = 0x6bc135a7;
    auto next = [&]() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; };
    std::vector<uint8_t> store(4ULL * FLASH_REC_BYTES);
    for (int e = 0; e < 4; ++e) {
        uint8_t* p = store.data() + e * int64_t(FLASH_REC_BYTES);
        for (int i = 0; i < FLASH_REC_BYTES; ++i)
            p[i] = (i >= OFF_W1S && i < OFF_W2N) || i >= OFF_W2S
                ? uint8_t(120 + next() % 10) : uint8_t(next());
    }
    auto* req = new FlashRequest{};
    auto* ack = new FlashAck{};
    void* tier = flash_tier_create(1, 2, nullptr, -1, 2, 100);
    flash_tier_bind_layer(tier, 0, store.data(), req, ack);
    flash_tier_start(tier);
    uint32_t seq = 0;
    for (int m : {1, 2, 4, 8, 16, 32}) {
        req->num_tokens = m;
        req->num_misses = req->num_all_pairs = 3 * m;
        for (int i = 0; i < m * FLASH_H; ++i)
            req->x_bf16[i] = bf16_rne(float(int(next() % 257) - 128) / 128.0f);
        for (int t = 0; t < m; ++t)
            for (int j = 0; j < 3; ++j) {
                int i = t * 3 + j;
                req->miss_tok[i] = t;
                req->all_ids[i] = req->miss_exp[i] = (t + j) % 4;
                req->miss_wt[i] = float(j + 1) / 8.0f;
            }
        __atomic_store_n(&req->seq, ++seq, __ATOMIC_RELEASE);
        auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(120);
        while (__atomic_load_n(&ack->seq, __ATOMIC_ACQUIRE) != seq) {
            if (std::chrono::steady_clock::now() >= deadline) {
                std::fprintf(stderr, "timeout M=%d\n", m);
                std::_Exit(3);
            }
            std::this_thread::yield();
        }
        if (ack->status != 0) std::_Exit(4);
        for (int i = 0; i < m * FLASH_H; ++i)
            if (!std::isfinite(ack->staging[i])) std::_Exit(5);
        out.write(reinterpret_cast<const char*>(ack->staging), m * FLASH_H * sizeof(float));
        if (!out) std::_Exit(6);
        std::printf("M=%d completed\n", m);
    }
    flash_tier_stop(tier);
    delete req;
    delete ack;
    out.close();
    return out ? 0 : 6;
}
