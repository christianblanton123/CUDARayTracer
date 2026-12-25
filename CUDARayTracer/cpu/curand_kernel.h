#ifndef CPU_CURAND_KERNEL_H
#define CPU_CURAND_KERNEL_H

#include <cassert>

struct curandState {
    unsigned int d;
    unsigned int v[5];
};

inline void curand_init(unsigned long long seed, unsigned long long subsequence, unsigned long long offset, curandState* state) {
    assert(subsequence == 0 && offset == 0);
    unsigned int low = 1099087573u * (static_cast<unsigned int>(seed) ^ 0xaad26b49u);
    unsigned int high = 2591861531u * (static_cast<unsigned int>(seed >> 32) ^ 0xf7dcefddu);
    state->d = 6615241u + high + low;
    state->v[0] = 123456789u + low;
    state->v[1] = 362436069u ^ low;
    state->v[2] = 521288629u + high;
    state->v[3] = 88675123u ^ high;
    state->v[4] = 5783321u + low;
}

inline unsigned int curand(curandState* state) {
    unsigned int t = state->v[0] ^ (state->v[0] >> 2);
    state->v[0] = state->v[1];
    state->v[1] = state->v[2];
    state->v[2] = state->v[3];
    state->v[3] = state->v[4];
    state->v[4] = (state->v[4] ^ (state->v[4] << 4)) ^ (t ^ (t << 1));
    state->d += 362437;
    return state->v[4] + state->d;
}

inline float curand_uniform(curandState* state) {
    return curand(state) * 2.3283064e-10f + 2.3283064e-10f / 2.0f;
}

#endif
