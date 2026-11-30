# Lacika driver framework

This directory begins the native driver layer for the Lacika Darwin/XNU
research project.

## Layout

- `board/`: C interfaces for board and SoC platform data and, later, hardware drivers.
- `iokit/`: C++ XNU IOKit services and adapters.
- `Kconfig`: preliminary feature declarations.

## Current implementation

- `board/board.c` validates board identity supplied by the boot environment.
  It does not probe physical hardware.
- `iokit/LacikaPlatformService.cpp` is the first XNU IOKit service integration
  point. It requires XNU headers, matching provider registration, and build
  integration before it can be compiled and loaded in the kernel.

## Important build status

This repository does not yet contain a complete XNU source/build integration.
The Kconfig files document intended options; they are not yet consumed by a
configuration generator or connected to XNU's `conf/files` and build rules.
Do not treat the presence of these files as proof that a kernel can be built.

## Hardware safety and evidence

No MMIO addresses, interrupt numbers, GPIOs, clocks, firmware names, or device
compatible strings are guessed here. The Moto G60 hardware inventory must be
verified from its exact device tree, matching Motorola kernel sources, and
read-only device inspection before any peripheral driver is implemented.

Drivers must be enabled only after their dependencies and hardware behavior
are understood. Never write to flash or alter boot partitions as part of
driver discovery.

## Development order

1. Verify boot-provided platform identity and device-tree handoff.
2. Integrate and test the board information interface.
3. Add one peripheral driver at a time from verified hardware documentation.
4. Add its IOKit service/provider and explicit build registration.
5. Record whether it is source-reviewed, compiled, boot-tested, and
   hardware-tested. These are separate evidence levels.
