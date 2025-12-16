# STM32 Bare-Metal ADC Data Acquisition System

##  Overview
This project implements a high-performance, bare-metal data acquisition system on the **STM32F411 Blackpill** microcontroller. It demonstrates advanced embedded systems concepts by creating an autonomous data pipeline that offloads the CPU entirely.

The system samples an analog sensor at a precise **100Hz frequency** using a hardware timer trigger, transfers the data to memory via **Direct Memory Access (DMA)**, and transmits the results to a PC via **UART**.

**Key Highlights:**
* **Bare Metal:** No HAL or Standard Peripheral Libraries used. Direct Register Access only.
* **Zero CPU Overhead:** Data transfer (ADC → RAM) is handled entirely by DMA.
* **Simulation Ready:** Fully verified using **Renode Emulator** with custom platform scripts.

---

##  Architecture
The system relies on hardware peripheral chaining to minimize CPU intervention:
1.  **TIM2 (Timer):** Configured to overflow exactly 100 times per second (100Hz). It generates a **TRGO** (Trigger Output) signal.
2.  **ADC1 (Analog-to-Digital Converter):** configured to listen for the TIM2 TRGO signal. It performs a conversion only when triggered.
3.  **DMA2 (Direct Memory Access):** Automatically moves the conversion result from the ADC data register to a variable in SRAM.
4.  **UART1 (Serial Communication):** Transmits the processed data to the host PC at **115200 baud**.

---

##  Hardware & Tools
### Hardware
* **Microcontroller:** STM32F411CEU6 (Blackpill)
* **Debugger:** ST-Link V2
* **Connection:** USB-to-TTL Adapter (PA9/PA10)

### Software Toolchain
* **Compiler:** ARM GNU Toolchain (`arm-none-eabi-gcc`)
* **Simulator:** Renode Framework
* **Build System:** Manual Command Line / Make (Optional)

---

##  How to Build & Run (Simulation)
This project includes a full Renode simulation environment, allowing verification without physical hardware.

### 1. Prerequisites
Ensure you have [Renode](https://renode.io/) and [ARM GCC](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain) installed and added to your system PATH.

### 2. Compile the Firmware
Run the following command in the project root to build the `firmware.elf` binary:
```bash
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -g -T linker.ld main.c startup.c -o firmware.elf -nostdlib