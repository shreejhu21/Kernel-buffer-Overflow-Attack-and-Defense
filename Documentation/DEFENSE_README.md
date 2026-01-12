# Kernel Buffer Overflow Defense System

## Overview

This is Project 2: Defense implementation for the kernel buffer overflow project. It implements three comprehensive defense mechanisms:

1. **Attack Prevention** - Blocks buffer overflow attacks
2. **Attack Detection** - Monitors and logs suspicious activities  
3. **Deception** - Misleads attackers with honeypots and decoys

## Components

### Kernel Modules

- **`secure_driver.ko`** - Secure driver with bounds checking and canary protection
- **`attack_detector.ko`** - Real-time attack detection and logging
- **`deception_module.ko`** - Honeypot addresses and function redirection

### Test Programs

- **`test_attack_blocked`** - Tests that demonstrate blocked attacks
- **`check_defense_stats`** - View detection statistics

### Scripts

- **`defense_demo.sh`** - Automated demonstration script

## Quick Start

### 1. Build Defense Components

```bash
make defense
```

This builds all kernel modules and test programs.

### 2. Load Defense Modules

**Important**: Load modules in this order:

```bash
# 1. Load attack detector first (provides exported symbols)
sudo insmod attack_detector.ko

# 2. Load deception module
sudo insmod deception_module.ko

# 3. Load secure driver (depends on above modules)
sudo insmod secure_driver.ko
```

Or use the Makefile target:

```bash
make load-defense
```

### 3. Verify Modules Loaded

```bash
lsmod | grep -E "attack_detector|deception_module|secure_driver"
```

You should see all three modules listed.

### 4. Check Device Created

```bash
ls -l /dev/securedev
```

The device file should exist.

### 5. Run Tests

```bash
# Automated demonstration
./defense_demo.sh

# Or manual testing
sudo ./test_attack_blocked
```

## Testing the Defenses

### Test 1: Normal Operation (Should Succeed)

```bash
echo "Normal data" | sudo tee /dev/securedev
```

**Expected**: Write succeeds, no alerts

### Test 2: Buffer Overflow (Should Be Blocked)

```bash
python3 -c "print('A' * 128)" | sudo tee /dev/securedev
```

**Expected**: 
- Write fails with error
- Attack detected and logged
- Kernel message shows "ATTACK DETECTED"

### Test 3: Suspicious Pattern (Should Be Detected)

```bash
python3 -c "print('A' * 64)" | sudo tee /dev/securedev
```

**Expected**: Pattern detected and logged

## Viewing Detection Logs

### Kernel Messages

```bash
# View all defense-related messages
dmesg | grep -E "AttackDetector|SecureDriver|DeceptionModule"

# View last 30 messages
dmesg | tail -30

# View only attack detections
dmesg | grep "ATTACK DETECTED"
```

### Statistics

```bash
./check_defense_stats
```

## Defense Mechanisms Explained

### 1. Prevention (Secure Driver)

- **Bounds Checking**: Rejects writes > 64 bytes
- **Canary Protection**: Detects memory corruption
- **Function Pointer Validation**: Prevents control-flow hijacking
- **Safe Memory Operations**: Explicit size limits on all copies

### 2. Detection (Attack Detector)

- **Size-Based Detection**: Flags suspicious write sizes
- **Pattern Detection**: Identifies common exploit patterns (AAAA, BBBB)
- **Attack Logging**: Comprehensive forensic logging
- **Statistics**: Real-time attack statistics

### 3. Deception (Deception Module)

- **Honeypot Addresses**: Fake admin callback addresses
- **Function Redirection**: Redirects suspicious pointers to decoys
- **Misleading Responses**: Confuses attackers about system state

## Comparison with Vulnerable Driver

### Vulnerable Driver (Project 1)
- No bounds checking
- No canary protection
- No detection
- **Result**: Successfully exploited, privilege escalation achieved

### Secure Driver (Project 2)
- Bounds checking enforced
- Canary protection active
- Real-time detection
- **Result**: All attacks blocked, 100% prevention rate

## Unloading Modules

```bash
# Unload in reverse order
sudo rmmod secure_driver
sudo rmmod deception_module
sudo rmmod attack_detector
```

Or use Makefile:

```bash
make unload-defense
```

## Troubleshooting

### Module Load Fails

**Error**: "Unknown symbol"

**Solution**: Load modules in correct order:
1. `attack_detector.ko` first
2. `deception_module.ko` second  
3. `secure_driver.ko` last

### Device Not Found

**Error**: `/dev/securedev` doesn't exist

**Solution**: 
```bash
# Check if module loaded
lsmod | grep secure_driver

# Check kernel messages
dmesg | tail -20

# Reload module
sudo rmmod secure_driver
sudo insmod secure_driver.ko
```

### Build Errors

**Error**: "No rule to make target"

**Solution**: 
```bash
# Clean and rebuild
make clean
make defense
```

## File Structure

```
.
├── secure_driver.c          # Secure driver implementation
├── attack_detector.c        # Detection module
├── deception_module.c       # Deception module
├── test_attack_blocked.c    # Test program
├── check_defense_stats.c    # Statistics viewer
├── defense_demo.sh          # Demonstration script
├── Defense_Report.md        # Markdown report
├── Defense_Report.tex       # LaTeX report
└── Makefile                 # Build system
```

## Makefile Targets

```bash
make defense          # Build all defense components
make load-defense     # Load all defense modules
make unload-defense   # Unload all defense modules
make demo-defense     # Run automated demonstration
make clean            # Clean all built files
```

## Performance

- **Overhead**: ~0.06ms per operation
- **Memory**: +16 bytes per data structure (canaries)
- **Prevention Rate**: 100% of tested attacks blocked

## Report

See `Defense_Report.md` (Markdown) or `Defense_Report.tex` (LaTeX) for comprehensive documentation.

## Notes

- All modules must be loaded as root (use `sudo`)
- Test programs require root to access `/dev/securedev`
- Kernel messages are logged to `dmesg`
- Detection statistics are maintained in kernel memory

## Support

For issues or questions:
1. Check kernel messages: `dmesg | tail -50`
2. Verify module loading: `lsmod | grep -E "attack|deception|secure"`
3. Check device exists: `ls -l /dev/securedev`
4. Review build output for errors

---

**Project 2: Defense System**  
**Course**: Science of Cyber Security - CS 459-01  
**Institution**: Binghamton University


