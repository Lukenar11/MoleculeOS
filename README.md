<!-- 
    copyright: Copyright (c) 2026 Lukenar11 (Luke Matthes)
    license:   https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
    author:    Lukenar11 (Luke Matthes)
-->

# MoleculeOS

**MoleculeOS** is a minimalist, text-based *i386* monolithic operating system, developed in C++ as a hobby project.

The goal of this project is to create a clearly structured, 
modular learning and experimentation system that makes the fundamental building blocks of an operating system understandable and transparent - hence the name *MoleculeOS*.

---

## Features (current / planned)

- Minimal 32‑bit kernel in C++
- VGA text mode output
- Basic hardware initialization
- Interrupt Descriptor Table (IDT)
- Global Descriptor Table (GDT)
- Simple endless-loop
- simple ATA-PIO-driver
- block-allocator System Heap
- PS/2 Keyboard input
- Shell Interpreter
- Simple Terminal
- grub Boot-Setup
- custom direct RAM flat file-system
- central APIs for all components
- strict separation between architecture-specific and non-architecture-specific code

---

## Design Philosophy

MoleculeOS is intentionally simple:

- no paging  
- no multitasking  
- no 64‑bit mode  
- no complex drivers

The goal is to understand the *essence* of OS development without unnecessary complexity.

---

## Current Boot Output

Below is the current state of MoleculeOS running in QEMU:

![MoleculeOS boot screenshot](docs/README/images/std-srceen-v3.png)

Below is the current state of MoleculeOS running in QEMU (deliberately triggered panic with a division by 0):

![MoleculeOS panic screenshot](docs/README/images/kernel-panic-v2.png)

## Demo Preview

![Demo Preview](docs/README/videos/molecule-os-using-v3.gif)

---

## Build & Run

For build **instructions**, supported **toolchains**, **compiler/linker** selection, **target architectures**, and available **build targets**,<br>
please read the [documentation](docs/MoleculeOS/build/01-building-moleculeos.md).

The **README** only provides a short overview of the project.<br>
The complete and build instructions are contained in the **documentation ([**`docs/`**](docs/))**.
