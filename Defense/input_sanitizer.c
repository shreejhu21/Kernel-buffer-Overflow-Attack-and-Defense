/*
 * Input Sanitization Module - Cleans and validates input data
 * Prevents malicious input patterns from reaching vulnerable code
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Input sanitization module for defense system");

// Sanitize input data - remove dangerous characters and patterns
int sanitize_input(char* data, size_t size) {
    size_t i;
    int sanitized = 0;
    
    for (i = 0; i < size && i < 64; i++) {
        // Remove null bytes (common in exploits)
        if (data[i] == '\0' && i < size - 1) {
            data[i] = ' ';  // Replace with space
            sanitized = 1;
        }
        
        // Remove control characters (except newline, tab)
        if (data[i] < 0x20 && data[i] != '\n' && data[i] != '\t') {
            data[i] = ' ';  // Replace with space
            sanitized = 1;
        }
        
        // Remove high-bit characters (potential encoding attacks)
        if ((unsigned char)data[i] > 0x7F) {
            data[i] = '?';  // Replace with question mark
            sanitized = 1;
        }
    }
    
    if (sanitized) {
        printk(KERN_WARNING "InputSanitizer: Input sanitized - dangerous characters removed\n");
    }
    
    return sanitized;
}

// Validate input contains only safe characters
int validate_input_safe(const char* data, size_t size) {
    size_t i;
    
    for (i = 0; i < size && i < 64; i++) {
        // Check for printable ASCII only
        if (data[i] < 0x20 || data[i] > 0x7E) {
            if (data[i] != '\n' && data[i] != '\t' && data[i] != '\0') {
                printk(KERN_WARNING "InputSanitizer: Unsafe character detected: 0x%02x\n", 
                       (unsigned char)data[i]);
                return 0;  // Unsafe input
            }
        }
    }
    
    return 1;  // Safe input
}

// Clean input buffer - remove suspicious patterns
void clean_input_buffer(char* buffer, size_t size) {
    size_t i;
    
    // Remove repeated null bytes (common exploit pattern)
    for (i = 0; i < size - 1; i++) {
        if (buffer[i] == '\0' && buffer[i+1] == '\0') {
            memset(buffer + i, ' ', 2);
        }
    }
    
    // Null-terminate to prevent string-based attacks
    if (size > 0) {
        buffer[size - 1] = '\0';
    }
}

// Export symbols
EXPORT_SYMBOL(sanitize_input);
EXPORT_SYMBOL(validate_input_safe);
EXPORT_SYMBOL(clean_input_buffer);

// Module initialization
static int __init sanitizer_init(void) {
    printk(KERN_INFO "InputSanitizer: Initializing input sanitization module\n");
    printk(KERN_INFO "InputSanitizer: Input validation and cleaning enabled\n");
    return 0;
}

// Module cleanup
static void __exit sanitizer_exit(void) {
    printk(KERN_INFO "InputSanitizer: Unloading input sanitization module\n");
}

module_init(sanitizer_init);
module_exit(sanitizer_exit);


