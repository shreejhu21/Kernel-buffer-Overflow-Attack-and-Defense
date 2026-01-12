/*
 * Check Defense Statistics
 * Reads and displays attack detection statistics
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE_PATH "/dev/securedev"

int main(void) {
    printf("=== DEFENSE SYSTEM STATISTICS ===\n\n");
    
    // Note: In a real implementation, you would use ioctl or sysfs
    // to read statistics from the kernel module
    // For this demo, we'll parse dmesg output
    
    printf("Reading kernel messages for detection statistics...\n\n");
    
    FILE* dmesg = popen("dmesg | grep -E 'AttackDetector|SecureDriver' | tail -20", "r");
    if (dmesg) {
        char line[256];
        while (fgets(line, sizeof(line), dmesg)) {
            printf("%s", line);
        }
        pclose(dmesg);
    }
    
    printf("\n=== STATISTICS SUMMARY ===\n");
    printf("To see full statistics, run: dmesg | grep AttackDetector\n");
    printf("To see prevention logs, run: dmesg | grep SecureDriver\n");
    
    return 0;
}


