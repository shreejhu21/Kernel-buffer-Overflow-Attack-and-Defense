/*
 * Vulnerable Kernel Driver - Real Exploitation
 * Contains actual buffer overflow vulnerability
 * WARNING: This is a real vulnerable driver!
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cred.h>
#include <linux/sched.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Vulnerable driver for real exploitation");

static int major_number;
static char device_name[] = "vulndev";

// Vulnerable data structure
typedef struct {
    char buffer[64];           // Small buffer - vulnerable to overflow
    void (*callback)(void);    // Function pointer that can be overwritten
    int is_admin;              // Admin flag
    char padding[32];          // Additional padding
} vuln_data_t;

static vuln_data_t* global_data = NULL;

// Normal callback function
static void normal_callback(void) {
    printk(KERN_INFO "VulnDriver: Normal callback executed\n");
}

// Admin callback function - this is what we want to execute
static void admin_callback(void) {
    printk(KERN_INFO "VulnDriver: ADMIN CALLBACK EXECUTED - PRIVILEGE ESCALATION!\n");
    
    // Real privilege escalation - modify current process credentials
    struct cred *new_creds;
    new_creds = prepare_kernel_cred(current);
    if (new_creds) {
        new_creds->uid.val = 0;
        new_creds->gid.val = 0;
        new_creds->euid.val = 0;
        new_creds->egid.val = 0;
        new_creds->suid.val = 0;
        new_creds->sgid.val = 0;
        new_creds->fsuid.val = 0;
        new_creds->fsgid.val = 0;
        
        commit_creds(new_creds);
        printk(KERN_INFO "VulnDriver: Process credentials modified to root!\n");
    }
    
    global_data->is_admin = 1;
}

// Vulnerable write function - REAL BUFFER OVERFLOW
static ssize_t vuln_write(struct file *file, const char __user *user_buffer, 
                          size_t count, loff_t *pos) {
    printk(KERN_INFO "VulnDriver: Write called with %zu bytes\n", count);
    
    if (!global_data) {
        printk(KERN_ERR "VulnDriver: Global data not initialized\n");
        return -ENOMEM;
    }
    