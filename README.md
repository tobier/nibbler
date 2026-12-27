# nibbler

A 4-bit CPU of my own design for educational use,
written in Verilog for the Sipeed Tang Nano 20K FPGA board.

I'm building it to learn Verilog and the FPGA toolchain.
It isn't a copy of an existing CPU, and it isn't trying to be the best possible one.

> [!NOTE]
> Work in progress. The instruction set is still changing, and there is no hardware implementation yet.

## Overview

Being a 4-bit CPU, it has a word size of four bits, or a *nibble*.

It supports a 12-bit address space, or 4096 nibbles, shared by program and data (known as [Von Neumann architecture](https://en.wikipedia.org/wiki/Von_Neumann_architecture)).

There are four programmer-visisble registers:

- **A**, a four-bit accumulator
- **P**, a twelve-bit pointer
- **PC**, a twelve-bit program counter
- **SP**, an eight-bit stack pointer.

Instructions are either two our four nibbles long,
with four bits reserved for the opcode.

The full instruction set is described in [ISA.md](docs/ISA.md).

## Status
 
- [x] Main opcodes
- [x] Branch conditions
- [ ] Operate instructions
- [ ] Assembler
- [ ] CPU running in simulation
- [ ] CPU running on the board
 
## Example programs
 
The purpose of the example programs are to test the toolchain and CPU design.

- [ ] Blink an LED, from the CPU
- [ ] Text over the serial port
- [ ] A small game with video, sound and external controls
- [ ] A tiny programming language

## License

Released under the MIT NON-AI License. See [LICENSE](LICENSE) for the full text.
 