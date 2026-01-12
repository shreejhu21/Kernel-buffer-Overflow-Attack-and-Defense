#!/bin/bash

echo "=========================================="
echo "KERNEL BUFFER OVERFLOW DEFENSE DEMONSTRATION"
echo "=========================================="
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${YELLOW}[*] Step 1: Building defense components...${NC}"
make defense
if [ $? -ne 0 ]; then
    echo -e "${RED}[-] Build failed!${NC}"
    exit 1
fi
echo -e "${GREEN}[+] Defense components built successfully!${NC}"
echo ""

echo -e "${YELLOW}[*] Step 2: Loading defense modules...${NC}"
echo "Loading attack detector..."
sudo insmod attack_detector.ko
if [ $? -eq 0 ]; then
    echo -e "${GREEN}[+] Attack detector loaded${NC}"
else
    echo -e "${RED}[-] Failed to load attack detector${NC}"
fi

echo "Loading deception module..."
sudo insmod deception_module.ko
if [ $? -eq 0 ]; then
    echo -e "${GREEN}[+] Deception module loaded${NC}"
else
    echo -e "${RED}[-] Failed to load deception module${NC}"
fi

echo "Loading secure driver..."
sudo insmod secure_driver.ko
if [ $? -eq 0 ]; then
    echo -e "${GREEN}[+] Secure driver loaded${NC}"
    echo -e "${GREEN}[+] Device created at /dev/securedev${NC}"
else
    echo -e "${RED}[-] Failed to load secure driver${NC}"
    exit 1
fi
echo ""

echo -e "${YELLOW}[*] Step 3: Checking loaded modules...${NC}"
lsmod | grep -E "attack_detector|deception_module|secure_driver"
echo ""

echo -e "${YELLOW}[*] Step 4: Testing defense system...${NC}"
echo "Running attack tests (will be blocked)..."
sudo ./test_attack_blocked
echo ""

echo -e "${YELLOW}[*] Step 5: Checking kernel messages for detections...${NC}"
echo "--- Last 30 kernel messages ---"
dmesg | tail -30
echo ""

echo -e "${YELLOW}[*] Step 6: Demonstrating original attack (on vulnerable driver)...${NC}"
echo "First, loading vulnerable driver for comparison..."
sudo insmod ../Attack/vulnerable_driver.ko 2>/dev/null
if [ $? -eq 0 ]; then
    echo -e "${GREEN}[+] Vulnerable driver loaded${NC}"
    echo "Attempting exploit on vulnerable driver..."
    sudo ../Attack/real_exploit 2>/dev/null
    echo ""
    echo "Now attempting same attack on secure driver..."
    sudo ./test_attack_blocked
    echo ""
    echo -e "${YELLOW}[*] Cleaning up vulnerable driver...${NC}"
    sudo rmmod vulnerable_driver 2>/dev/null
fi
echo ""

echo -e "${YELLOW}[*] Step 7: Defense statistics...${NC}"
echo "Check detection statistics in kernel messages above"
echo ""

echo -e "${YELLOW}[*] Step 8: Cleaning up...${NC}"
read -p "Unload defense modules? (y/n) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    sudo rmmod secure_driver
    sudo rmmod deception_module
    sudo rmmod attack_detector
    echo -e "${GREEN}[+] Defense modules unloaded${NC}"
fi

echo ""
echo "=========================================="
echo "DEFENSE DEMONSTRATION COMPLETE"
echo "=========================================="


