/*
 * Privilege Escalation Checker
 * Verifies if we gained root access after exploit
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    printf("=== PRIVILEGE ESCALATION CHECKER ===\n");
    printf("Checking if we gained root access...\n\n");
    
    // Check current user ID
    uid_t current_uid = getuid();
    gid_t current_gid = getgid();
    
    printf("Current User ID: %d\n", current_uid);
    printf("Current Group ID: %d\n", current_gid);
    
    if (current_uid == 0) {
        printf("\n[!] SUCCESS! PRIVILEGE ESCALATION ACHIEVED!\n");
        printf("[!] We have gained ROOT access!\n");
        printf("[!] UID 0 = Root user\n");
        printf("[!] The exploit worked!\n");
        
        // Demonstrate root access
        printf("\n[*] Demonstrating root access:\n");
        printf("Running 'id' command:\n");
        system("id");
        
        printf("\nRunning 'whoami' command:\n");
        system("whoami");
        
        printf("\nRunning 'ls -la /root' command:\n");
        system("ls -la /root");
        
        printf("\n[*] ROOT ACCESS CONFIRMED!\n");
        printf("[*] The kernel exploit successfully escalated privileges!\n");
        
    } else {
        printf("\n[-] Privilege escalation not achieved\n");
        printf("[-] Current UID: %d (not root)\n", current_uid);
        printf("[-] The exploit may not have worked\n");
        printf("[-] Try running the exploit again\n");
    }
    
    return 0;
}

