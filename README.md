# MonstaTek M1 - Advanced Custom Firmware (Windows Optimized)

This repository contains a feature-enhanced fork of the **MonstaTek M1** firmware. It is specifically optimized for stable development and compilation on **Windows** using the ARM GNU Toolchain and STM32CubeIDE.

## 🚀 Added Features

### 📡 Expanded Sub-GHz Frequencies
*   Added **434.42 MHz** (Common vehicle/weather telemetry).
*   Added **868.35 MHz** (European LoRa/IoT/Gate standard).

### 🛠️ GPIO Status Monitor
*   Turns the M1 into a real-time logic probe.
*   Monitor the HIGH/LOW state of 6+ external pins simultaneously.
*   Accessible via the Main Menu.

### 🎨 ASCII Art Generator
*   A retro gallery featuring a Skull, Ghost, and Robot.
*   Uses optimized fonts for the M1's ERC240160 display.

### 👋 Hello M1
*   Verification app for testing UI updates and event handling.

## 🛡️ Stability & Windows Build Fixes
This fork solves the notorious **"Internal Compiler Error: Segmentation Fault"** when building on Windows by:
1.  Applying `#pragma GCC optimize ("O0")` to the `stm32h5xx_hal_dma_ex.c` driver.
2.  Configuring specific CMake flags to bypass buggy optimization passes (`evrp`, `vrp`) in the ARM compiler.
3.  **Result:** Full DMA support is maintained, ensuring the device boots and displays correctly (no black screen bricking).

## 📦 Build Instructions (Windows)
1.  **Requirement:** STM32CubeIDE 2.1.0+ and CMake.
2.  **Environment:** Ensure your IDE `PATH` includes the ARM Toolchain, CMake, and SRecord.
3.  **Build:** Use the Hammer icon in STM32CubeIDE.
4.  **Flash:** Use `MonstaTek_M1_v0800_wCRC.bin` found in the `build` folder.

---
*Developed by savalaserg with CLI-assisted optimization.*
