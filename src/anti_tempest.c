#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <nvml.h>

// CUDA functions from gpu_shifter.cu
extern void run_noise_floor();
extern void set_stop_flag();

static volatile sig_atomic_t keep_running = 1;
pthread_t thread_id;
nvmlDevice_t dev;

void handle_sigint(int sig) {
    keep_running = 0;
}

void* noise_thread_func(void* arg) {
    run_noise_floor();
    return NULL;
}

int main() {
    nvmlReturn_t res;
    signal(SIGINT, handle_sigint); // Catch Ctrl+C

    // Initialize NVML
    res = nvmlInit();
    if (res != NVML_SUCCESS) {
        printf("[-] NVML Init failed: %s\n", nvmlErrorString(res));
        return 1;
    }

    res = nvmlDeviceGetHandleByIndex(0, &dev);
    if (res != NVML_SUCCESS) {
        printf("[-] Failed to get GPU handle.\n");
        nvmlShutdown();
        return 1;
    }

    // 1. Lock physical clocks (Requires root)
    res = nvmlDeviceSetGpuLockedClocks(dev, 1200, 1200);
    if (res == NVML_SUCCESS) {
        printf("[+] Core clocks locked at 1200 MHz.\n");
    } else {
        printf("[-] Clock lock failed. Run as root.\n");
    }

    // 2. Cap power limit (250W)
    unsigned int power_limit = 250000; // NVML uses milliwatts
    res = nvmlDeviceSetPowerManagementLimit(dev, power_limit);
    if (res == NVML_SUCCESS) {
        printf("[+] Power limit set to %u W.\n", power_limit / 1000);
    } else {
        printf("[-] Power limit failed.\n");
    }

    // 3. Start noise injection thread
    if (pthread_create(&thread_id, NULL, noise_thread_func, NULL) != 0) {
        printf("[-] Failed to create noise thread.\n");
        goto cleanup;
    }

    printf("[+] Anti-TEMPEST PoC Active. Monolithic slab engaged.\n");
    printf("    Press Ctrl+C to stop.\n");

    // Keep main thread alive
    while (keep_running) {
        sleep(1);
    }

    printf("\n[!] Shutting down gracefully...\n");

cleanup:
    // 4. Stop noise thread
    set_stop_flag();
    pthread_join(thread_id, NULL);

    // 5. Restore GPU factory settings
    nvmlDeviceResetGpuLockedClocks(dev);
    nvmlDeviceResetPowerManagementLimit(dev);
    nvmlShutdown();

    printf("[+] GPU restored to factory settings.\n");
    return 0;
}
