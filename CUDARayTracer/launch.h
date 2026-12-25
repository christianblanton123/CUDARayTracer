#ifndef LAUNCH_H
#define LAUNCH_H

#include <cuda_runtime.h>

#ifdef __CUDACC__

template <typename... Params, typename... Args>
void launch(void (*kernel)(Params...), dim3 blocks, dim3 threads, Args... args) {
    kernel<<<blocks, threads>>>(args...);
}

#else

#include <atomic>
#include <thread>
#include <vector>

template <typename... Params, typename... Args>
void launch(void (*kernel)(Params...), dim3 blocks, dim3 threads, Args... args) {
    std::atomic<unsigned int> next_block{ 0 };
    auto run_blocks = [&] {
        for (unsigned int block = next_block++; block < blocks.x * blocks.y; block = next_block++) {
            blockDim = threads;
            blockIdx = { block % blocks.x, block / blocks.x, 0 };
            for (unsigned int y = 0; y < threads.y; y++) {
                for (unsigned int x = 0; x < threads.x; x++) {
                    threadIdx = { x, y, 0 };
                    kernel(args...);
                }
            }
        }
    };
    std::vector<std::thread> workers;
    for (unsigned int i = 0; i < std::thread::hardware_concurrency(); i++) {
        workers.emplace_back(run_blocks);
    }
    for (std::thread& worker : workers) {
        worker.join();
    }
}

#endif

#endif
