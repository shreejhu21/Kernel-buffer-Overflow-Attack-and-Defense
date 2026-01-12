/*
 * Attack Detection Module - Monitors and detects buffer overflow attacks
 * Implements real-time detection mechanisms
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Attack detection module for buffer overflow monitoring");

#define MAX_ATTACKS_LOG 100
#define SUSPICIOUS_SIZE_THRESHOLD 64
#define SUSPICIOUS_PATTERN_AAAA 0x41414141  // "AAAA"
#define SUSPICIOUS_PATTERN_BBBB 0x42424242  // "BBBB"

// Attack log entry
typedef struct {
    unsigned long timestamp;
    pid_t process_id;
    size_t write_size;
    char pattern[16];
    int attack_type;  // 1=size_overflow, 2=pattern_match, 3=canary_corruption
} attack_log_t;

static attack_log_t attack_log[MAX_ATTACKS_LOG];
static int attack_count = 0;
static DEFINE_SPINLOCK(attack_log_lock);

// Detection statistics
static struct {
    unsigned long total_writes;
    unsigned long suspicious_writes;
    unsigned long blocked_attacks;
    unsigned long canary_corruptions;
} detection_stats = {0, 0, 0, 0};

// Detection function: Check for suspicious write sizes
static int detect_size_overflow(size_t write_size) {
    if (write_size > SUSPICIOUS_SIZE_THRESHOLD) {
        printk(KERN_ALERT "AttackDetector: DETECTION - Suspicious write size: %zu bytes (> %d)\n",
               write_size, SUSPICIOUS_SIZE_THRESHOLD);
        return 1;  // Attack detected
    }
    return 0;  // Normal
}

// Detection function: Check for suspicious patterns (AAAA, BBBB, etc.)
static int detect_suspicious_pattern(const char* data, size_t size) {
    if (size < 4) return 0;
    
    // Check for repeated patterns (common in exploits)
    unsigned int pattern;
    memcpy(&pattern, data, 4);
    
    if (pattern == SUSPICIOUS_PATTERN_AAAA || 
        pattern == SUSPICIOUS_PATTERN_BBBB) {
        printk(KERN_ALERT "AttackDetector: DETECTION - Suspicious pattern detected: 0x%08x\n", pattern);
        return 1;  // Attack detected
    }
    
    // Check for repeated bytes (common in buffer overflow exploits)
    if (size >= 8) {
        char first_byte = data[0];
        int repeated = 1;
        for (size_t i = 1; i < size && i < 16; i++) {
            if (data[i] != first_byte) {
                repeated = 0;
                break;
            }
        }
        if (repeated && size > 16) {
            printk(KERN_ALERT "AttackDetector: DETECTION - Repeated byte pattern detected\n");
            return 1;  // Attack detected
        }
    }
    
    return 0;  // Normal
}

// Log attack attempt
static void log_attack(pid_t pid, size_t size, const char* pattern, int attack_type) {
    unsigned long flags;
    spin_lock_irqsave(&attack_log_lock, flags);
    
    if (attack_count < MAX_ATTACKS_LOG) {
        attack_log[attack_count].timestamp = jiffies;
        attack_log[attack_count].process_id = pid;
        attack_log[attack_count].write_size = size;
        memcpy(attack_log[attack_count].pattern, pattern, 
               (size < 16) ? size : 16);
        attack_log[attack_count].attack_type = attack_type;
        attack_count++;
    }
    
    spin_unlock_irqrestore(&attack_log_lock, flags);
    
    // Update statistics
    detection_stats.suspicious_writes++;
    detection_stats.blocked_attacks++;
    
    printk(KERN_ALERT "AttackDetector: ========================================\n");
    printk(KERN_ALERT "AttackDetector: ATTACK DETECTED AND LOGGED!\n");
    printk(KERN_ALERT "AttackDetector: PID: %d\n", pid);
    printk(KERN_ALERT "AttackDetector: Size: %zu bytes\n", size);
    printk(KERN_ALERT "AttackDetector: Type: %d\n", attack_type);
    printk(KERN_ALERT "AttackDetector: ========================================\n");
}

// Main detection function - called by secure driver
int detect_buffer_overflow_attack(pid_t pid, const char* data, size_t size) {
    detection_stats.total_writes++;
    
    // Detection mechanism 1: Size-based detection
    if (detect_size_overflow(size)) {
        log_attack(pid, size, data, 1);
        return 1;  // Attack detected
    }
    
    // Detection mechanism 2: Pattern-based detection
    if (detect_suspicious_pattern(data, size)) {
        log_attack(pid, size, data, 2);
        return 1;  // Attack detected
    }
    
    return 0;  // No attack detected
}

// Report canary corruption
void report_canary_corruption(pid_t pid) {
    detection_stats.canary_corruptions++;
    printk(KERN_ALERT "AttackDetector: CANARY CORRUPTION DETECTED!\n");
    printk(KERN_ALERT "AttackDetector: PID: %d attempted memory corruption\n", pid);
    log_attack(pid, 0, "CANARY_CORRUPT", 3);
}

// Get detection statistics
void get_detection_stats(unsigned long* total, unsigned long* suspicious, 
                        unsigned long* blocked, unsigned long* canary) {
    *total = detection_stats.total_writes;
    *suspicious = detection_stats.suspicious_writes;
    *blocked = detection_stats.blocked_attacks;
    *canary = detection_stats.canary_corruptions;
}

// Export symbols for use by secure driver
EXPORT_SYMBOL(detect_buffer_overflow_attack);
EXPORT_SYMBOL(report_canary_corruption);
EXPORT_SYMBOL(get_detection_stats);

// Module initialization
static int __init detector_init(void) {
    printk(KERN_INFO "AttackDetector: Initializing attack detection module\n");
    printk(KERN_INFO "AttackDetector: Monitoring buffer overflow attacks\n");
    printk(KERN_INFO "AttackDetector: Detection thresholds configured\n");
    return 0;
}

// Module cleanup
static void __exit detector_exit(void) {
    printk(KERN_INFO "AttackDetector: Unloading detection module\n");
    printk(KERN_INFO "AttackDetector: Final statistics:\n");
    printk(KERN_INFO "AttackDetector:   Total writes: %lu\n", detection_stats.total_writes);
    printk(KERN_INFO "AttackDetector:   Suspicious: %lu\n", detection_stats.suspicious_writes);
    printk(KERN_INFO "AttackDetector:   Blocked: %lu\n", detection_stats.blocked_attacks);
    printk(KERN_INFO "AttackDetector:   Canary corruptions: %lu\n", detection_stats.canary_corruptions);
}

module_init(detector_init);
module_exit(detector_exit);


