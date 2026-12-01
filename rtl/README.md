# rtl

| File | Author |
|---|---|

## Instruction Decode

### Modules

- `control_unit.sv` - Decodes instructions and generates control signals.
- `imm_extend.sv` - Extracts and extends immediates to 32 bits.
- `riscv_pkg.sv` - Defines instruction opcodes, immediate formats, ALU operations, branch operations and memory operations.
- `core_pkg.sv` - Defines datapath selection signals, memory configuration and PC redirection.

Both the control unit and immediate extender use combinational logic and do not require a clock or reset.

### Supported Instructions

| Instruction | Opcode | Funct3 | Funct7 |
|---|---|---|---|
| ADD | 0110011 | 000 | 0000000 |
| ADDI | 0010011 | 000 | - |
| LUI | 0110111 | - | - |
| AUIPC | 0010111 | - | - |
| BNE | 1100011 | 001 | - |
| LB | 0000011 | 000 | - |
| LH | 0000011 | 001 | - |
| LW | 0000011 | 010 | - |
| LBU | 0000011 | 100 | - |
| LHU | 0000011 | 101 | - |
| SB | 0100011 | 000 | - |
| JAL | 1101111 | - | - |
| JALR | 1100111 | 000 | - |

These instructions cover the minimum instruction set required for the reference program and verification tests, with additional load instructions and AUIPC implemented for future extensions.

### Control Signals

| Signal | Width | Description |
|---|---|---|
| `imm_src` | 3 | Immediate format selection |
| `alu_src_a` | 1 | First ALU operand selection |
| `alu_src` | 2 | Second ALU operand selection |
| `alu_control` | 4 | ALU operation selection |
| `reg_write` | 1 | Register write enable |
| `mem_write` | 1 | Data memory write enable |
| `result_src` | 2 | Register writeback selection |
| `branch_op` | 4 | Branch or jump operation selection |
| `load_ext` | 3 | Load format and extension selection |
| `store_op` | 2 | Store format selection |

Control signals use enumerated types defined in `riscv_pkg.sv` and `core_pkg.sv`.

### imm_src

| Binary | Decimal | Identifier | Immediate Type |
|---|---|---|---|
| 000 | 0 | IMM_I | I-type |
| 001 | 1 | IMM_S | S-type |
| 010 | 2 | IMM_B | B-type |
| 011 | 3 | IMM_U | U-type |
| 100 | 4 | IMM_J | J-type |
| 111 | 7 | IMM_NONE | Immediate not required |

I-type, S-type, B-type and J-type immediates are sign-extended to 32 bits.

U-type immediates occupy the upper 20 bits, with the lower 12 bits cleared.

IMM_NONE and unsupported immediate selections return zero.

### alu_src_a

| Binary | Decimal | Identifier | ALU Operand A |
|---|---|---|---|
| 0 | 0 | ALU_A_SEL_RS1 | RS1 data |
| 1 | 1 | ALU_A_SEL_PC | Current PC |

The PC is selected for JAL and AUIPC, allowing the ALU to calculate PC-relative addresses.

### alu_src

| Binary | Decimal | Identifier | ALU Operand B |
|---|---|---|---|
| 00 | 0 | ALU_B_SEL_RS2 | RS2 data |
| 01 | 1 | ALU_B_SEL_IMM | Extended immediate |

The immediate is selected for immediate arithmetic, memory addressing and jump target calculations.

### alu_control

| Binary | Decimal | Identifier | Operation |
|---|---|---|---|
| 0000 | 0 | ALU_INVALID | Output zero |
| 0001 | 1 | ALU_ADD | Addition |
| 0010 | 2 | ALU_SUB | Subtraction |
| 0011 | 3 | ALU_SLT | Signed less than |
| 0100 | 4 | ALU_SLTU | Unsigned less than |
| 0101 | 5 | ALU_SLL | Logical left shift |
| 0110 | 6 | ALU_SRL | Logical right shift |
| 0111 | 7 | ALU_SRA | Arithmetic right shift |
| 1000 | 8 | ALU_OR | Bitwise OR |
| 1001 | 9 | ALU_XOR | Bitwise XOR |
| 1010 | 10 | ALU_AND | Bitwise AND |

All operations are implemented within the ALU. ADD and SUB are currently selected by the control unit.

LUI no longer requires a PASS B operation, as the extended immediate can be selected directly by the writeback multiplexer.

### ALU Comparison Signals

| Signal | Width | Description |
|---|---|---|
| `eq_o` | 1 | Both operands are equal |
| `lt_o` | 1 | Operand A is less than operand B using signed comparison |
| `ltu_o` | 1 | Operand A is less than operand B using unsigned comparison |

Comparison signals are generated independently of the selected ALU operation.

These signals are passed directly to the branch unit rather than returned to the control unit.

### reg_write

| Value | Operation |
|---|---|
| 0 | Register write disabled |
| 1 | Register write enabled |

The final register write enable is generated in `top.sv`:

```systemverilog
assign rd_we = reg_write && instr_valid;
```

This prevents invalid instructions from writing to the register file.

Reset is handled internally by the register file and takes priority over register writes.

The register file also prevents writes to x