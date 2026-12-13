# Industrial Condition Monitoring Gateway (ICMG)

An Embedded Linux-based industrial monitoring platform developed in C, focused on systems programming, hardware interfacing, and Linux kernel integration.

## Overview

ICMG is an embedded systems project designed to acquire, process, and monitor industrial sensor data on Linux-based hardware.

The project emphasizes modular software architecture, efficient resource management, hardware communication, and integration between Linux user space and kernel space.

## Platform

- **Hardware:** Raspberry Pi 5
- **Architecture:** ARM64 (AArch64)
- **Operating System:** Linux
- **Language:** C
- **Compiler:** GCC
- **Build System:** GNU Make

## Technical Scope

- C programming and modular software design
- Linux system programming and POSIX interfaces
- Process and thread management
- Memory management and synchronization
- Hardware communication protocols (GPIO, I2C, SPI, UART)
- Linux kernel modules and device drivers
- User-space and kernel-space interaction
- Embedded Linux development and system integration

## Project Structure

```text
industrial_condition_monitoring_gateway/
├── include/
├── src/
│   ├── config/
│   ├── sensor/
│   ├── monitor/
│   └── main.c
├── tests/
│   └── monitor/
├── build/
├── Makefile
├── .gitignore
├── LICENSE
└── README.md
```

## Build

```bash
make
```

Run:

```bash
./build/icmg
```

Clean:

```bash
make clean
```

## License

Distributed under the MIT License. See [LICENSE](LICENSE) for details.

## Author

**Gowrisankar S**

[GitHub](https://github.com/Gowrisankar-GO)