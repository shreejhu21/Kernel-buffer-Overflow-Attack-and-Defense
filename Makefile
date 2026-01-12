# Kernel Buffer Overflow Project - Master Makefile

# Use absolute or relative paths
ATTACK_DIR := Attack
DEFENSE_DIR := Defense

# Kernel module objects
obj-m += $(ATTACK_DIR)/vulnerable_driver.o
obj-m += $(DEFENSE_DIR)/secure_driver.o
obj-m += $(DEFENSE_DIR)/attack_detector.o
obj-m += $(DEFENSE_DIR)/deception_module.o
obj-m += $(DEFENSE_DIR)/input_sanitizer.o
obj-m += $(DEFENSE_DIR)/address_randomizer.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)
CFLAGS := -Wall -Wextra -O0 -g -fstack-protector-strong

.PHONY: all attack defense clean load-vulnerable unload-vulnerable run-attack run-defense help

all: attack defense

# Build attack tools
attack:
	@echo "[*] Building attack components..."
	# Kernel driver build
	make -C $(KDIR) M=$(PWD) modules
	# User space tools
	gcc $(CFLAGS) -o $(ATTACK_DIR)/real_exploit $(ATTACK_DIR)/real_exploit.c
	gcc $(CFLAGS) -o $(ATTACK_DIR)/privilege_checker $(ATTACK_DIR)/privilege_checker.c
	@echo "[+] Attack tools ready!"

# Build defense components
defense:
	@echo "[*] Building defense components..."
	# Kernel drivers already built by 'make modules' in attack or shared call
	make -C $(KDIR) M=$(PWD) modules
	# User space tools
	gcc $(CFLAGS) -o $(DEFENSE_DIR)/test_attack_blocked $(DEFENSE_DIR)/test_attack_blocked.c
	gcc $(CFLAGS) -o $(DEFENSE_DIR)/check_defense_stats $(DEFENSE_DIR)/check_defense_stats.c
	@echo "[+] Defense tools ready!"

clean:
	@echo "[*] Cleaning up..."
	make -C $(KDIR) M=$(PWD) clean
	rm -f $(ATTACK_DIR)/real_exploit $(ATTACK_DIR)/privilege_checker
	rm -f $(DEFENSE_DIR)/test_attack_blocked $(DEFENSE_DIR)/check_defense_stats
	@echo "[+] Clean complete!"

load-vulnerable:
	@echo "[*] Loading vulnerable driver..."
	sudo insmod $(ATTACK_DIR)/vulnerable_driver.ko
	@echo "[+] Driver loaded!"

unload-vulnerable:
	@echo "[*] Unloading driver..."
	sudo rmmod vulnerable_driver
	@echo "[+] Driver unloaded!"

run-attack: attack
	@echo "[*] Running attack..."
	cd $(ATTACK_DIR) && sudo ./attack_script.sh

run-defense: defense
	@echo "[*] Running defense demonstration..."
	cd $(DEFENSE_DIR) && sudo ./defense_demo.sh

help:
	@echo "Targets: all, attack, defense, clean, load-vulnerable, unload-vulnerable, run-attack, run-defense"
