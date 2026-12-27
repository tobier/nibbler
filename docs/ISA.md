# Instruction set architecture

**Version:** 0.1 (draft)

> [!NOTE]
> This should be considered a living document until version 1.0

## Conventions

These are the conventions used in this document.

- Signed values use two's complement. Comparisons are unsigned.
- `M[x]` is the nibble at address `x`.
- `{x, y}` joins values, with `x` as the high part.
- `~x` inverts every bit of `x`.
- In the Flags column, `Z C` means both are updated and `-` means unchanged.

## Registers

There are four programmer-visible registers.

| Register | Width | Group | Purpose |
|---|---|---|---|
| `A` | 4 | General | Accumulator |
| `P` | 12 | General | Pointer |
| `PC` | 12 | Control | Program counter |
| `SP` | 8 | Control | Stack pointer |

### Flags

| Flag | Name | Meaning |
|---|---|---|
| `Z` | Zero | The result was 0 |
| `C` | Carry | Addition: the result went past 15. Subtraction and compare: there was *no* borrow |

### Internal registers

To be decided.

## Memory map

> [!WARNING]
> Draft. Addresses may change.

| Range | Use |
|---|---|
| `000`-`DFF` | Program and data |
| `E00`-`EFF` | Memory-mapped I/O |
| `F00`-`FFF` | Stack |

Each address holds one nibble, giving a total of 4096 words.

### Stack

The stack grows from `FFF` downward to `F00`. The address of the top of the stack is `{F, SP}`. 
`SP` wraps around on overflow, without warning.

### Reset state

To be decided.

## Instruction formats

| Format | Layout | Nibbles |
|---|---|---|
| `abs12` | opcode, address (3 nibbles) | 4 |
| `rel8` | opcode, condition, offset (2 nibbles) | 4 |
| `imm4` | opcode, value | 2 |
| `opr` | opcode, sub-op | 2 |

Opcodes `11xx` are 2 nibbles long. All others are 4.

## Main opcodes

| Opcode | Mnemonic | Format | Operation | Flags | Cycles |
|---|---|---|---|---|---|
| `0000` | `STA` | `abs12` | `M[addr] = A` | `- -` | - |
| `0001` | `LDA` | `abs12` | `A = M[addr]` | `Z -` | - |
| `0010` | `STP` | `abs12` | `M[addr..addr+2] = P` | `- -` | - |
| `0011` | `LDP` | `abs12` | `P = M[addr..addr+2]` | `- -` | - |
| `0100` | `ADD` | `abs12` | `A = A + M[addr] + C` | `Z C` | - |
| `0101` | `SUB` | `abs12` | `A = A + ~M[addr] + C` | `Z C` | - |
| `0110` | `AND` | `abs12` | `A = A & M[addr]` | `Z -` | - |
| `0111` | `XOR` | `abs12` | `A = A ^ M[addr]` | `Z -` | - |
| `1000` | `JMP` | `abs12` | `PC = addr` | `- -` | - |
| `1001` | `BR` | `rel8` | `if condition: PC = PC + offset` | `- -` | - |
| `1010` | `CALL` | `abs12` | `push PC; PC = addr` | `- -` | - |
| `1011` | `CMP` | `abs12` | flags of `A + ~M[addr] + 1` | `Z C` | - |
| `1100` | `LDI` | `imm4` | `A = imm4` | `Z -` | - |
| `1101` | `ADI` | `imm4` | `A = A + imm4 + C` | `Z C` | - |
| `1110` | `CPI` | `imm4` | flags of `A + ~imm4 + 1` | `Z C` | - |
| `1111` | `OPR` | `opr` | See [Operate instructions](#operate-instructions) | Varies | - |

`BR` and `OPR` are not written directly. 
Use the mnemonics in the sections below.

### Notes

- Number of cycles per instruction are yet to be decided.

## Branch conditions

The offset is signed (-128 to +127 nibbles) and counted from the instruction after the branch.

| Condition | Mnemonic | Branch if | After `CMP` / `CPI` |
|---|---|---|---|
| `0000` | `BEQ` | `Z = 1` | A = x |
| `0001` | `BNE` | `Z = 0` | A ≠ x |
| `0010` | `BGE` | `C = 1` | A ≥ x |
| `0011` | `BLT` | `C = 0` | A < x |
| `0100` | `BGT` | `C = 1` and `Z = 0` | A > x |
| `0101` | `BLE` | `C = 0` or `Z = 1` | A ≤ x |
| `0110` | `BTS` | `A[3] = 1` | |
| `0111` | `BTC` | `A[3] = 0` | |
| `1xxx` | | Reserved | |

Comparisons are unsigned. `BTS` and `BTC` test the top bit of `A` directly, not a flag.

## Operate instructions

`OPR`, mnemonic for *operate*, are instructions that require no addressing.
Since these instructions are fixed to two nibbles,
there are 16 additional instructions available to the CPUthat don't take up separate opcodes.

> [!WARNING]
> This is only a draft and sub-opcodes may change.

| Sub-op | Mnemonic | Operation | Flags | Cycles |
|---|---|---|---|---|
| `1100` | `CLC` | `C = 0` | `- C` | - |
| `1101` | `SEC` | `C = 1` | `- C` | - |
| `1110` | `RET` | `pop PC` | `- -` | - |
| `1111` | `HLT` | Halt the CPU | `- -` | - |

## Design notes

Added when deemed neccessary.

## Changelog

- **0.1:** First draft.