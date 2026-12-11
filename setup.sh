#!/bin/bash

echo "[*] Installing dependencies..."
sudo apt-get update
sudo apt-get install -y build-essential python3-pip nvidia-cuda-toolkit nvidia-utils-535

echo "[*] Installing Python monitoring tools..."
pip3 install pynvml matplotlib

echo "[+] Setup complete. Run 'make' to build the PoC."
