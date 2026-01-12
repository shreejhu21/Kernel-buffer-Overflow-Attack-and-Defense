# 🛡️ Kernel Buffer Overflow: Attack & Defense Lab

[![Kernel Security](https://img.shields.io/badge/Focus-Kernel%20Security-blueviolet)](#)
[![Status](https://img.shields.io/badge/Status-Educational%20Lab-success)](#)
[![License](https://img.shields.io/badge/License-MIT-green)](#)

A comprehensive educational laboratory demonstrating a real-world **Kernel-level Buffer Overflow** vulnerability, exploitation techniques for privilege escalation, and advanced defense mechanisms.

![Defense Architecture](Images/defense_modules.png)

---

## 📖 Overview

This project is designed to bridge the gap between theoretical memory corruption and practical kernel security. It provides a dual-perspective environment:

1.  **The Attack Perspective**: Demonstrates how a simple bounds-checking error in a driver leads to a full system compromise.
2.  **The Defense Perspective**: Implements layered security modules (Deception, Sanitization, Randomization) to mitigate and detect such threats.

### ⚠️ Ethical Warning 
> **Disclaimer**: This repository contains a functional kernel exploit. It is intended strictly for educational purposes and cybersecurity research. Running these modules results in memory corruption; only execute within a **dedicated Virtual Machine (e.g., Ubuntu VM)**.

---

## 🏗️ Repository Structure

| Directory | Description |
| :--- | :--- |
| [**`Attack/`**](./Attack) | Contains the vulnerable driver and exploit programs designed to escalate user privileges to root. |
| [**`Defense/`**](./Defense) | Contains hardened drivers and real-time monitoring modules that detect and block exploit attempts. |
| [**`Documentation/`**](./Documentation) | Full technical reports, setup guides, and LaTeX source files for the research paper. |
| [**`Images/`**](./Images) | Visual aids, system architecture diagrams, and exploit demonstrations. |

---

## ⚔️ The Attack

The attack demonstrates how overflowing a static buffer in kernel space can overwrite adjacent function pointers. 

![Exploit Attempt](Images/exploit_attempt.png)

1.  **Vulnerable Driver**: A character device driver that lacks input validation.
2.  **Exploit Engine**: Crafted payload that triggers a return-to-kernel-function attack.
3.  **Privilege Escalation**: Successfully modifies task credentials to achieve `UID 0` (Root).

---

## 🛡️ The Defense

Standard security is often not enough. This project implements a multi-layered defense system:

*   **Input Sanitizer**: Real-time validation of user-supplied buffer sizes.
*   **Address Randomizer**: Simulates kernel-level ASLR for critical pointers.
*   **Deception Module**: Implements "Honeypot" memory regions to trap automated exploits.
*   **Attack Detector**: Monitors syslogs for signature-based memory corruption patterns.

---

## 🚀 Quick Start

### Prerequisites
*   Ubuntu Linux (recommended 20.04+)
*   Kernel headers: `sudo apt install build-essential linux-headers-$(uname -r)`

### 1. Build the Lab
```bash
# Clone the repository and build all components
make all
```

### 2. Run Attack Demonstration
```bash
# This loads the vulnerable driver and executes the exploit
make run-attack
```

### 3. Run Defense Demonstration
```bash
# This loads the secure layers and verifies the exploit is blocked
make run-defense
```

### 4. Cleanup
```bash
make clean
```

![Exploit Success](Images/exploit_success.png)

---

## 📚 Documentation & Research

For a deep dive into the technical implementation, please refer to the documents in the `Documentation/` folder:
- **[Combined Attack & Defense Report](./Documentation/Combined_Attack_Defense_Report.tex)**: The complete research paper.
- **[Attack Guide](./Documentation/README.md)**: Detailed breakdown of the exploit logic.
- **[Defense Guide](./Documentation/DEFENSE_README.md)**: Logic behind the mitigation modules.

---

## ⚖️ License

This project is licensed under the MIT License. See the `LICENSE` file for details (if provided).
