#include <cuda_runtime.h>
#include <stdio.h>

// Device and host flags for graceful shutdown
__device__ bool d_stop_flag = false;
bool h_stop_flag = false;

__global__ void dummy_noise_kernel(unsigned long long iterations) {
    unsigned int idx = blockIdx.x * blockDim.x + threadIdx.x;
    volatile unsigned long long val = idx;

    for (unsigned long long i = 0; i < iterations; i++) {
        if (d_stop_flag) return; // Exit early if shutdown is requested
        val = (val * 1664525ULL + 1013904223ULL) ^ (val >> 2);
    }
}

// Called from C to stop the noise loop
extern "C" void set_stop_flag() {
    h_stop_flag = true;
    cudaMemcpyToSymbol(d_stop_flag, &h_stop_flag, sizeof(bool));
}

// Main noise generator loop
extern "C" void run_noise_floor() {
    int blocks = 256;
    int threads = 256;
    unsigned long long iter = 50000000ULL; // Tune this to max out your specific GPU's TDP

    while (!h_stop_flag) {
        dummy_noise_kernel<<<blocks, threads>>>(iter);
        cudaDeviceSynchronize();
    }
}
