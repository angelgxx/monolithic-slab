import time
import pynvml
import matplotlib.pyplot as plt

# Инициализация NVML
pynvml.nvmlInit()
handle = pynvml.nvmlDeviceGetHandleByIndex(0)

def get_power():
    # Возвращает миллиВатты, переводим в Ватты
    return pynvml.nvmlDeviceGetPowerUsage(handle) / 1000.0

def monitor(duration_sec=15, filename="power_profile.png"):
    print(f"[*] Monitoring GPU power for {duration_sec} seconds...")
    print("[*] Start your LLM or noise generator now.")

    times = []
    powers = []
    start_time = time.time()

    while time.time() - start_time < duration_sec:
        current_time = time.time() - start_time
        power = get_power()

        times.append(current_time)
        powers.append(power)

        print(f"\rTime: {current_time:.2f}s | Power: {power:.2f} W", end="")
        time.sleep(0.1) # 10 Hz sampling

    print("\n[+] Capturing complete. Generating graph...")

    # Отрисовка графика
    plt.figure(figsize=(10, 5), facecolor='#1e1e1e') # Темная тема под Medium
    ax = plt.axes()
    ax.set_facecolor('#1e1e1e')

    plt.plot(times, powers, color='#00ffcc', linewidth=2, label='GPU Power Draw')

    # Оформление
    plt.title('GPU Power Consumption: The Monolithic Slab', color='white', fontsize=14)
    plt.xlabel('Time (seconds)', color='white')
    plt.ylabel('Power Draw (Watts)', color='white')

    ax.tick_params(colors='white')
    ax.spines['bottom'].set_color('white')
    ax.spines['left'].set_color('white')
    ax.spines['top'].set_visible(False)
    ax.spines['right'].set_visible(False)

    plt.grid(color='gray', linestyle='--', linewidth=0.5, alpha=0.5)
    plt.legend(facecolor='#1e1e1e', labelcolor='white')

    plt.tight_layout()
    plt.savefig(filename, dpi=300)
    print(f"[+] Graph saved as {filename}")

if __name__ == "__main__":
    try:
        monitor()
    except KeyboardInterrupt:
        print("\n[-] Monitoring stopped.")
    finally:
        pynvml.nvmlShutdown()
