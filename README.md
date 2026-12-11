<div align="center">

# 🛡️ Monolithic Slab
### EMSEC/TEMPEST Countermeasures for Local LLM Execution

[![CUDA](https://img.shields.io/badge/CUDA-12.0%2B-green.svg?style=flat-square&logo=nvidia)](https://developer.nvidia.com/cuda-toolkit)
[![C](https://img.shields.io/badge/Language-C%20%7C%20C%2B%2B-blue.svg?style=flat-square)](https://en.wikipedia.org/wiki/C_(programming_language))
[![NVML](https://img.shields.io/badge/API-NVML-orange.svg?style=flat-square)](https://developer.nvidia.com/nvidia-management-library-nvml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](https://opensource.org/licenses/MIT)

*Protecting Local LLM Execution from EMSEC Compromise via Power Profile Alignment.*

</div>

---

## 📖 The Concept

When running local neural networks (like LLMs), GPUs exhibit aggressive dynamic frequency and voltage scaling (GPU Boost). This creates sharp, high-amplitude power transients (spikes). For external radio reconnaissance systems (SDRs), these pulsations are a clear signature of AI activity, enabling timing attacks and side-channel analysis.

**Monolithic Slab** is a software-based Proof-of-Concept (PoC) that flattens the GPU power consumption curve into a perfectly horizontal line. By masking the information-bearing transients, we make it mathematically impossible to distinguish between the LLM idling and the LLM performing inference.

## ⚙️ Architecture

The PoC operates at the intersection of three hardware/software interfaces:

1. **Clock Locking:** Uses NVIDIA's `nvmlDeviceSetGpuLockedClocks` to eliminate frequency-induced voltage spikes.
2. **Power Capping:** Uses `nvmlDeviceSetPowerManagementLimit` to physically prevent amplitude spikes (TDP bounding).
3. **Noise Floor Injection:** A persistent, heavy `volatile` CUDA kernel runs in an infinite loop, keeping the GPU at maximum power draw even when the AI is idle.

## 📂 Project Structure

```text
monolithic-slab/
├── Makefile                 # Build automation
├── setup.sh                 # Dependency installer (CUDA, NVML, Python libs)
├── anti-tempest.service     # Systemd daemon file for production deployment
├── monitor.py               # Python script to visualize power profiles
├── src/
│   ├── gpu_shifter.cu       # CUDA noise generator kernel
│   └── anti_tempest.c       # NVML management daemon
└── README.md
```

## 🚀 Quick Start

### 1. Requirements
* NVIDIA GPU (Compute Capability 6.0+)
* CUDA Toolkit & NVML
* Root privileges (required for hardware manipulation)

### 2. Build & Install
```bash
chmod +x setup.sh
./setup.sh
make
```

### 3. Run the Mitigation
```bash
sudo ./anti_tempest
```
*Press `Ctrl+C` to gracefully terminate. The script will automatically reset your GPU clocks and power limits to factory defaults.*

### 4. Visual Proof (Optional)
In a separate terminal, run the monitoring script to see the power profile in real-time:
```bash
python3 monitor.py
```
*(Run this script once **without** `anti_tempest` to see the pulsating spikes, and then **with** it running to see the flatline).*

## ⚠️ Operational Caveats

* **Thermal Throttling:** Running your GPU at maximum TDP 24/7 is brutal. Consumer air-cooled cards will quickly hit thermal limits. Once thermal throttling kicks in, the frequency drops, and the flatline breaks. For true EMSEC deployments, **server-grade passive cooling or liquid immersion cooling is mandatory**.
* **Performance Hit:** Locking clocks to a static frequency means sacrificing GPU Boost. Your LLM will generate tokens slower than under normal conditions. Security always has a performance cost.
* **Root Privileges:** NVML strictly requires administrative rights. Deploy as a `systemd` service for continuous protection.

## 🛡️ Disclaimer
*This tool is provided strictly for educational and defensive purposes (EMSEC countermeasures research). The author is not responsible for hardware damage caused by prolonged maximum TDP operation or any unethical use of this technology.*

## 📜 License
Distributed under the MIT License. See `LICENSE` for more information.
