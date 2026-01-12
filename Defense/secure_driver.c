/*
 * Secure Kernel Driver - Defense Implementation
 * Implements prevention mechanisms against buffer overflow attacks
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cred.h>
#include <linux/sched.h>
#include <linux/string.h>
#include <linux/device.h>
#include <linux/class.h>

// External functions from attack_detector module
extern int detect_buffer_overflow_attack(pid_t pid, const char* data, size_t size);
extern void report_canary_corruption(pid_t pid);

// External functions from input_sanitizer module
extern int sanitize_input(char* data, size_t size);
extern int validate_input_safe(const char* data, size_t size);
extern void clean_input_buffer(char* buffer, size_t size);

// External functions from address_randomizer module
extern void* randomize_address(void* original_addr);
extern int validate_address_range(void* addr, void* base_addr, unsigned long max_offset);
extern void obfuscate_function_pointer(void** func_ptr);
extern void deobfuscate_function_pointer(void** func_ptr);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Secure driver with buffer overflow prevention");

static int major_number;
static char device_name[] = "securedev";
static struct class* secure_class = NULL;
static struct device* secure_device = NULL;

// Secure data structure with canary protection
typedef struct {
    unsigned long canary_front;    // Front canary for overflow detection
    char buffer[64];               // Protected buffer
    void (*callback)(void);        // Function pointer
    int is_admin;                  // Admin flag
    char padding[32];              // Additional padding
    unsigned long canary_back;     // Back canary for overflow detection
} secure_data_t;

#define CANARY_VALUE 0xDEADBEEFCAFEBABEUL
#define MAX_BUFFER_SIZE 64

static secure_data_t* global_data = NULL;

// Normal callback function
static void normal_callback(void) {
    printk(KERN_INFO "SecureDriver: Normal callback executed\n");
}

// Admin callback function (protected - cannot be called via overflow)
static void admin_callback(void) {
    printk(KERN_INFO "SecureDriver: Admin callback requires proper authentication\n");
    // This function is protected and cannot be reached via buffer overflow
}

// Check canary integrity
static int check_canary_integrity(secure_data_t* data) {
    if (data->canary_front != CANARY_VALUE || data->canary_back != CANARY_VALUE) {
        printk(KERN_ALERT "SecureDriver: CANARY CORRUPTION DETECTED! Buffer overflow attempt!\n");
        return -1;  // Canary corrupted
    }
    return 0;  // Canary intact
}

// Secure write function with bounds checking and canary protection
static ssize_t secure_write(struct file *file, const char __user *user_buffer, 
                           size_t count, loff_t *pos) {
    printk(KERN_INFO "SecureDriver: Write called with %zu bytes\n", count);
    
    if (!global_data) {
        printk(KERN_ERR "SecureDriver: Global data not initialized\n");
        return -ENOMEM;
    }
    
    // PREVENTION MECHANISM 1: Bounds checking
    if (count > MAX_BUFFER_SIZE) {
        printk(KERN_WARNING "SecureDriver: ATTACK DETECTED - Write size (%zu) exceeds buffer limit (%d)\n", 
               count, MAX_BUFFER_SIZE);
        printk(KERN_ALERT "SecureDriver: Blocking buffer overflow attempt!\n");
        
        // DETECTION: Report to attack detector
        char temp_buffer[128];
        if (count < 128 && copy_from_user(temp_buffer, user_buffer, count) == 0) {
            detect_buffer_overflow_attack(current->pid, temp_buffer, count);
        }
        
        return -EINVAL;  // Invalid argument - prevent overflow
    }
    
    // DETECTION: Check for suspicious patterns before processing
    char temp_check[64];
    if (copy_from_user(temp_check, user_buffer, (count < 64) ? count : 64) == 0) {
        if (detect_buffer_overflow_attack(current->pid, temp_check, count)) {
            printk(KERN_ALERT "SecureDriver: Attack pattern detected! Blocking write.\n");
            return -EINVAL;
        }
    }
    
    // PREVENTION MECHANISM 2: Input Sanitization
    char sanitized_buffer[64] = {0};
    size_t sanitize_size = (count < 64) ? count : 64;
    if (copy_from_user(sanitized_buffer, user_buffer, sanitize_size) == 0) {
        if (!validate_input_safe(sanitized_buffer, sanitize_size)) {
            printk(KERN_WARNING "SecureDriver: Unsafe input detected - blocking\n");
            return -EINVAL;
        }
        sanitize_input(sanitized_buffer, sanitize_size);
        clean_input_buffer(sanitized_buffer, sanitize_size);
    } else {
        // If copy fails, use original buffer but still validate size
        return -EFAULT;
    }
    
    // PREVENTION MECHANISM 3: Check canary before operation
    if (check_canary_integrity(global_data) != 0) {
        printk(KERN_ALERT "SecureDriver: Memory corruption detected! Aborting write.\n");
        report_canary_corruption(current->pid);
        return -EFAULT;
    }
    
    // Safe copy with explicit size limit (use sanitized buffer)
    size_t copy_size = (count < MAX_BUFFER_SIZE) ? count : MAX_BUFFER_SIZE;
    memcpy(global_data->buffer, sanitized_buffer, (copy_size < 64) ? copy_size : 64);
    
    // Null-terminate to prevent string-based attacks
    global_data->buffer[copy_size] = '\0';
    
    // PREVENTION MECHANISM 4: Address Randomization - Validate function pointer range
    if (global_data->callback != NULL) {
        void* normal_cb_addr = (void*)normal_callback;
        if (!validate_address_range(global_data->callback, normal_cb_addr, 0x10000)) {
            printk(KERN_WARNING "SecureDriver: Suspicious function pointer address detected\n");
            global_data->callback = normal_callback;
        }
    }
    
    // PREVENTION MECHANISM 5: Validate function pointer before use
    // Deobfuscate first, then validate
    void* temp_callback = global_data->callback;
    deobfuscate_function_pointer(&temp_callback);
    
    // Only allow known safe function pointers
    if (temp_callback != normal_callback && temp_callback != NULL) {
        printk(KERN_WARNING "SecureDriver: Suspicious function pointer detected: %p\n", 
               temp_callback);
        printk(KERN_ALERT "SecureDriver: Resetting to safe callback\n");
        global_data->callback = normal_callback;
        obfuscate_function_pointer(&global_data->callback);  // Re-obfuscate
    } else {
        // Re-obfuscate if valid
        global_data->callback = temp_callback;
        obfuscate_function_pointer(&global_data->callback);
    }
    
    // PREVENTION MECHANISM 6: Check canary after operation
    if (check_canary_integrity(global_data) != 0) {
        printk(KERN_ALERT "SecureDriver: Memory corruption detected after write!\n");
        report_canary_corruption(current->pid);
        // Reset to safe state
        global_data->callback = normal_callback;
        global_data->is_admin = 0;
        return -EFAULT;
    }
    
    printk(KERN_INFO "SecureDriver: Write completed safely (%zu bytes)\n", copy_size);
    return copy_size;
}

// Secure read function
static ssize_t secure_read(struct file *file, char __user *user_buffer, 
                          size_t count, loff_t *pos) {
    if (!global_data) {
        return -ENOMEM;
    }
    
    // Check canary integrity
    if (check_canary_integrity(global_data) != 0) {
        return -EFAULT;
    }
    
    size_t data_size = sizeof(secure_data_t);
    size_t copy_size = (count < data_size) ? count : data_size;
    
    if (copy_to_user(user_buffer, global_data, copy_size)) {
        return -EFAULT;
    }
    
    return copy_size;
}

// Secure open function
static int secure_open(struct inode *inode, struct file *file) {
    printk(KERN_INFO "SecureDriver: Device opened\n");
    return 0;
}

// Secure release function
static int secure_release(struct inode *inode, struct file *file) {
    printk(KERN_INFO "SecureDriver: Device released\n");
    return 0;
}

// File operations structure
static struct file_operations fops = {
    .owner = THIS_MODULE,
    .read = secure_read,
    .write = secure_write,
    .open = secure_open,
    .release = secure_release,
};

// Module initialization
static int __init secure_init(void) {
    printk(KERN_INFO "SecureDriver: Initializing secure driver\n");
    
    // Allocate secure data structure
    global_data = kmalloc(sizeof(secure_data_t), GFP_KERNEL);
    if (!global_data) {
        printk(KERN_ERR "SecureDriver: Failed to allocate memory\n");
        return -ENOMEM;
    }
    
    // Initialize canaries
    global_data->canary_front = CANARY_VALUE;
    global_data->canary_back = CANARY_VALUE;
    
    // Initialize buffer
    memset(global_data->buffer, 0, MAX_BUFFER_SIZE);
    
    // Set safe default callback with address randomization
    global_data->callback = normal_callback;
    // Obfuscate function pointer to make exploitation harder
    obfuscate_function_pointer(&global_data->callback);
    global_data->is_admin = 0;
    
    // Register character device
    major_number = register_chrdev(0, device_name, &fops);
    if (major_number < 0) {
        printk(KERN_ERR "SecureDriver: Failed to register device\n");
        kfree(global_data);
        return major_number;
    }
    
    // Create device class and file
    secure_class = class_create(THIS_MODULE, "secure");
    if (IS_ERR(secure_class)) {
        printk(KERN_ERR "SecureDriver: Failed to create device class\n");
        unregister_chrdev(major_number, device_name);
        kfree(global_data);
        return PTR_ERR(secure_class);
    }
    
    secure_device = device_create(secure_class, NULL, MKDEV(major_number, 0), 
                                  NULL, device_name);
    if (IS_ERR(secure_device)) {
        printk(KERN_ERR "SecureDriver: Failed to create device\n");
        class_destroy(secure_class);
        unregister_chrdev(major_number, device_name);
        kfree(global_data);
        return PTR_ERR(secure_device);
    }
    
    printk(KERN_INFO "SecureDriver: Driver loaded with major number %d\n", major_number);
    printk(KERN_INFO "SecureDriver: Device created at /dev/%s\n", device_name);
    printk(KERN_INFO "SecureDriver: Canary protection enabled\n");
    printk(KERN_INFO "SecureDriver: Bounds checking enabled\n");
    
    return 0;
}

// Module cleanup
static void __exit secure_exit(void) {
    printk(KERN_INFO "SecureDriver: Unloading secure driver\n");
    
    if (global_data) {
        // Final canary check
        if (check_canary_integrity(global_data) != 0) {
            printk(KERN_ALERT "SecureDriver: WARNING - Canary corruption detected on exit!\n");
        }
        kfree(global_data);
    }
    
    if (secure_device) {
        device_destroy(secure_class, MKDEV(major_number, 0));
    }
    if (secure_class) {
        class_destroy(secure_class);
    }
    unregister_chrdev(major_number, device_name);
    
    printk(KERN_INFO "SecureDriver: Driver unloaded\n");
}

module_init(secure_init);
module_exit(secure_exit);

