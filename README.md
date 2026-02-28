# MonstaTek M1 Custom Firmware

This repository contains custom firmware for the **MonstaTek M1** digital multitool. It is based on the official source code with added applications and critical build fixes for compiling on Windows environments.

## 🚀 New Applications

### 1. Hello M1
A simple greeting application to verify system integrity and UI rendering.

### 2. ASCII Art Generator
A retro-inspired gallery of ASCII art.
*   **Features:** Includes Skull, Ghost, and Robot art.
*   **Controls:** Use `LEFT`/`RIGHT` to cycle through the art, and `BACK` to exit to the main menu.

## 🛠️ Windows Build Fixes

This version includes specialized fixes to bypass known bugs in the ARM GNU Toolchain (GCC) when building on Windows:
- **DMA Stub Driver:** Implemented `m1_csrc/dma_stubs.c` to resolve "internal compiler errors" (segmentation faults) caused by the official STM32H5 DMA Extended drivers.
- **Optimization Overrides:** Configured specific files to use `-O0` where necessary to maintain compiler stability.
- **CMake Integration:** Enhanced `CMakeLists.txt` and `Makefile` for easier command-line building without a full IDE.

## 📦 How to Build

### Option A: STM32CubeIDE (Recommended)
1. Import the project into STM32CubeIDE.
2. Ensure the `PATH` in project properties includes the ARM Toolchain, CMake, and SRecord.
3. Click the **Hammer (Build)** icon.

### Option B: Command Line
1. Ensure `cmake`, `make`, and `arm-none-eabi-gcc` are in your PATH.
2. Run `make all`.

## 💾 Installation
1. Locate the compiled binary: `build/MonstaTek_M1_v0800_wCRC.bin`.
2. Copy the `.bin` file to the root of your M1's microSD card.
3. On the device, navigate to **Settings > Firmware Update** and select the file.

---
*Disclaimer: This is experimental firmware. Use at your own risk.*
