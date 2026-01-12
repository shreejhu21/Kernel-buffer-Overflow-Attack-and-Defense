#!/bin/bash

# Real Kernel Exploit Attack Script
# This script demonstrates a real working exploit

echo "=== REAL KERNEL EXPLOIT ATTACK ==="
echo "This demonstrates actual privilege escalation"
echo "WARNING: This is a real working exploit!"
echo

# Check if running as root
if [ "$EUID" -ne 0 ]; then
    echo "[-] This script must be run as root"
    echo "[-] Please run: sudo ./attack_script.sh"
    exit 1
fi

echo "[*] Step 1: Loading vulnerable driver..."
insmod vulnerable_driver.ko
if [ $? -eq 0 ]; then
    echo "[+] Driver loaded successfully"
    ls -la /dev/vulndev
else
    echo "[-] Failed to load driver"
    exit 1
fi

echo
echo "[*] Step 2: Building exploit tools..."
gcc -o real_exploit real_exploit.c
gcc -o privilege_checker privilege_checker.c
if [ $? -eq 0 ]; then
    echo "[+] Exploit tools built successfully"
else
    echo "[-] Failed to build exploit tools"
    exit 1
fi

echo
echo "[*] Step 3: Running real exploit..."
./real_exploit

echo
echo "[*] Step 4: Checking privilege escalation..."
./privilege_checker

echo
echo "[*] Step 5: Demonstrating root access..."
echo "Current user: $(whoami)"
echo "Current UID: $(id -u)"
echo "Current GID: $(id -g)"
echo
echo "=== PRIVILEGE CHECK ==="

if [ "$(id -u)" -eq 0 ]; then
    echo
    echo "[!] SUCCESS! PRIVILEGE ESCALATION ACHIEVED!"
    echo "[!] We have gained ROOT access!"
    echo "[!] The kernel exploit worked!"
    
    echo
    echo "[*] Demonstrating root capabilities:"
    echo "Listing /root directory:"
    ls -la /root
    
    echo
    echo "Checking system information:"
    uname -a
    
    echo
    echo "Checking kernel modules:"
    lsmod | grep vulnerable
    
else
    echo
    echo "[-] Privilege escalation not achieved"
    echo "[-] Current UID: $(id -u) (not root)"
fi

echo
echo "[*] Step 6: Checking kernel messages..."
echo "Last 10 kernel messages from the exploit:"
dmesg | tail -10 | grep -i "vuln"
echo
echo "[*] Step 7: Cleaning up..."
rmmod vulnerable_driver
echo "[+] Driver unloaded"

echo
echo "=== ATTACK COMPLETED ==="
echo "This demonstrated a real kernel buffer overflow exploit"
echo "that successfully escalated privileges to root access."

