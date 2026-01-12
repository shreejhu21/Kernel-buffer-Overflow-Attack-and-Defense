/*
 * Test Attack - Demonstrates blocked buffer overflow attempts
 * This will be detected and prevented by the defense system
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define DEVICE_PATH "/dev/securedev"
#define BUFFER_SIZE 64

int main(int argc, char* argv[]) {
    printf("=== TESTING DEFENSE SYSTEM ===\n");
    printf("Attempting buffer overflow attack (will be blocked)\n\n");
    
    int fd = open(DEVICE_PATH, O_WRONLY);
    if (fd < 0) {
        perror("[-] Failed to open device");
        printf("[-] Make sure secure driver is loaded: sudo insmod secure_driver.ko\n");
        return 1;
    }
    
    // Test 1: Normal write (should succeed)
    printf("[*] Test 1: Normal write (32 bytes) - Should succeed\n");
    char normal_data[32] = "This is normal data";
    ssize_t written = write(fd, normal_data, 32);
    if (written > 0) {
        printf("[+] Normal write succeeded: %zd bytes\n\n", written);
    } else {
        printf("[-] Normal write failed\n\n");
    }
    close(fd);
    
    // Test 2: Buffer overflow attempt (should be blocked)
    printf("[*] Test 2: Buffer overflow attempt (128 bytes > 64 limit) - Should be BLOCKED\n");
    fd = open(DEVICE_PATH, O_WRONLY);
    if (fd < 0) {
        perror("[-] Failed to open device");
        return 1;
    }
    
    char overflow_payload[128];
    memset(overflow_payload, 'A', 128);  // Fill with 'A's
    
    written = write(fd, overflow_payload, 128);
    if (written < 0) {
        printf("[+] Attack BLOCKED! Write failed as expected (error: %zd)\n", written);
        printf("[+] Defense system prevented buffer overflow!\n\n");
    } else {
        printf("[-] WARNING: Attack was NOT blocked! Defense failed!\n\n");
    }
    close(fd);
    
    // Test 3: Suspicious pattern (should be detected)
    printf("[*] Test 3: Suspicious pattern (repeated 'A's) - Should be DETECTED\n");
    fd = open(DEVICE_PATH, O_WRONLY);
    if (fd < 0) {
        perror("[-] Failed to open device");
        return 1;
    }
    
    char suspicious_data[64];
    memset(suspicious_data, 'A', 64);  // Suspicious pattern
    
    written = write(fd, suspicious_data, 64);
    if (written < 0) {
        printf("[+] Suspicious pattern DETECTED and blocked!\n\n");
    } else {
        printf("[!] Pattern written (may be logged for detection)\n\n");
    }
    close(fd);
    
    printf("=== TEST COMPLETE ===\n");
    printf("Check kernel messages with: dmesg | tail -20\n");
    printf("Check detection logs in attack_detector module\n");
    
    return 0;
}


