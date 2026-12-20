<!-- 
    copyright: Copyright (c) 2026 Lukenar11 (Luke Matthes)
    license:   https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
    author:    Lukenar11 (Luke Matthes)
-->

# Building **MoleculeOS**

Building **MoleculeOS** is not very hard.<br>
The build system is based on **GNU Make** and provides various targets that can be used to build and clean the project or individual modules.

---

## Required Software

To build **MoleculeOS**, you’ll need various **compilers**, **linkers**, and other **development tools**.<br>
The build system supports multiple toolchains for each supported architecture.

### Supported C Compilers

- `clang`
- `gcc` (must be configured for the target architecture)
- `i686-elf-gcc`

### Supported C++ Compilers

- `clang++`
- `g++` (must be configured for the target architecture)
- `i686-elf-g++`

### Supported Linkers

- `ld.lld`
- `ld`
- `ld.bfd`
- `i686-elf-ld`
- `i686-elf-ld.bfd`

### Supported Assemblers

- `nasm`

### Other Required Tools

- `make` (GNU Make)

### Optional Tools

The following programs are only required for specific build targets:

- `qemu-system-i386` (QEMU system emulator for i386)
- `grub-mkrescue` (for creating bootable ISO images)

### Recommended Toolchain

For **MoleculeOS**, the use of the **LLVM toolchain** is recommended.
It consists of the following components:

- `C compiler:` clang
- `C++ compiler:` clang++
- `Linker:` ld.lld
- `Assembler:` nasm
- `Bootloader:` grub-mkrescue
- `Emulator:` qemu-system-i386

This combination is also the default configuration of the build system.

---

## Building a Single Module

If you don't want to rebuild the complete project, but only a specific module, you can use a specific Make target.

The command always follows this format:

```bash
    make [Path]/[Module]
```

### Examples

```bash
    make drivers/vga
    make drivers/ps2
    make kernel/filesys
    make arch/i386/iso
```

### Examples of invalid module make targets:

```bash
    make drivers
    make drivers/ps2/
    make kernel
    make arch
```

### Notes

- If the entire build was previously deleted, the full project will be built, not just the specified module.
- If the build is not complete, other build steps will be executed.
- Parent modules cannot be built. A specific module must always be specified.

---

## Deleting a Single Build Module

You can not only build individual modules, you also can delete individual modules from the build.

The command follows this format:

```bash
    make clean-[Path]/[Module]
```

### Examples:

```bash
    make clean-drivers/vga
    make clean-drivers/ps2
    make clean-kernel/filesys
    make clean-arch/i386/iso
```

### Examples of invalid commands:

```bash
    make clean-drivers
    make clean-drivers/ps2/
    make clean-kernel
    make clean-arch
```

### Notes 

- Parent modules or directories cannot be cleaned up.
- You must always can delete a specific already built module.

---

## Building the complete Project

Building the complete project is also easy.
All it takes is a single command:

```bash
    make all
```

This builds all modules and components of the project.

---

## Clear the complete build

To remove all build artifacts from the project, you can use the following target:

```bash
    make clean
```

This clears the complete build.

---

## Create an **ISO Image**

The default build output of **MoleculeOS** is an executable **ELF** file.
To run the operating system in an emulator, for example, you can also create a bootable **ISO image**.

An **ISO image** contains the built project and the boot configuration, allowing it to be used as a virtual optical drive in an emulator, for example.

Creating an **ISO image** requires just one command:

```bash
    make iso
```

### Notes

- If the project is not fully built or if required build artifacts are missing, the missing build steps will be executed automatically before the **ISO image** is created.

---

## Run the **ISO Image**

The build system also provides a `run` target.
This allows you to automatically start the operating system in an emulator.

The emulator used depends on the selected target architecture.
The previously created **ISO image** is used.

To run it, use the following command:

```bash
    make run
```

### Notes

- If an **ISO image** does not exist, the build system will be created automatically before the emulator starts.

---

## Selecting the **Compiler**, **Linker**, **Architecture**, and **configurations**

For all build commands, the **compiler**, **linker*, **target architecture**, and **general configurations** can be specified using optional variables.

### Available Variables

- `ARCHITECTURE` – specifies the target architecture
- `CONFIG` – specifies general configurations
- `C_COMPILER` – specifies the C compiler
- `CPP_COMPILER` – specifies the C++ compiler
- `LINKER` – specifies the linker

### General Syntax

```bash
    make [command] C_COMPILER=[CCompiler] CPP_COMPILER=[C++Compiler] ARCHITECTURE=[Architecture] LINKER=[Linker]
```

### Examples:

```bash
    make all ARCHITECTURE=i386
    make all C_COMPILER=clang CPP_COMPILER=clang++ ARCHITECTURE=i386 LINKER=ld.lld
    make drivers/vga C_COMPILER=clang CPP_COMPILER=clang++ ARCHITECTURE=i386 LINKER=ld.lld
    make iso LINKER=ld.bfd
```

### Notes

- You must not use all variables.
- Missing values are automatically replaced by the build system’s default values.

---
