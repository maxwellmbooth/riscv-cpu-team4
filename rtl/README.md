# rtl

| file | author |
| --- | --- |

## Instruction Decode

### Modules

- `decode/control_unit.sv` - Decodes instructions and generates control signals.
- `decode/imm_extend.sv` - Extracts and extends immediates to 32 bits.

Both modules use combinational logic and do not require a clock or reset.

### Supported Instructions

| Instruction | Opcode | Funct3 | Funct7 |
|---|---|---|---|
| ADD  | 0110011 | 000 | 0000000 |
| ADDI | 0010011 | 000 | - |
| LUI  | 0110111 | -   | - |
| BNE  | 1100011 | 001 | - |
| LBU  | 0000011 | 100 | - |
| SB   | 0100011 | 000 | - |
| JAL  | 1101111 | -   | - |
| JALR | 1100111 | 000 | - |

These instructions cover the minimum instruction set required
for the reference program and verification tests.

### Control Signals

| Signal | Width | Description |
|---|---|---|
| imm_src | 3 | Immediate format selection |
| alu_src | 1 | Second ALU operand selection |
| alu_control | 3 | ALU operation selection |
| reg_write | 1 | Register file write enable |
| mem_write | 1 | Data memory write enable |
| result_src | 2 | Register write-back selection |
| pc_src | 2 | Next PC selection |
| zero | 1 | Zero flag input from ALU |

### imm_src

| Binary | Decimal | Immediate Type |
|---|---|---|
| 000 | 0 | I-type |
| 001 | 1 | S-type |
| 010 | 2 | B-type |
| 011 | 3 | U-type |
| 100 | 4 | J-type |
| 111 | 7 | Immediate not required |

### alu_src

| Value | ALU Operand B |
|---|---|
| 0 | RD2 |
| 1 | ImmExt |

### alu_control

| Binary | Decimal | Operation |
|---|---|---|
| 000 | 0 | ADD |
| 001 | 1 | SUB |
| 111 | 7 | PASS B |

PASS B outputs the second ALU operand without modification.
This is required for LUI.

The ALU must also provide a zero flag, which is high when
the ALU result is zero.

### result_src

| Binary | Decimal | Write-back Value |
|---|---|---|
| 00 | 0 | ALUResult |
| 01 | 1 | ReadData |
| 10 | 2 | PC + 4 |

### pc_src

| Binary | Decimal | Next PC |
|---|---|---|
| 00 | 0 | PC + 4 |
| 01 | 1 | PC + ImmExt |
| 10 | 2 | ALUResult with bit 0 cleared |

For BNE, the branch is taken when the zero flag is low.

### Control Signal Truth Table

All signal values below are in decimal.

| Instruction | imm_src | alu_src | alu_control | reg_write | mem_write | result_src | pc_src |
|---|---|---|---|---|---|---|---|
| ADD           | 7 | 0 | 0 | 1 | 0 | 0 | 0 |
| ADDI          | 0 | 1 | 0 | 1 | 0 | 0 | 0 |
| LUI           | 3 | 1 | 7 | 1 | 0 | 0 | 0 |
| BNE taken     | 2 | 0 | 1 | 0 | 0 | 0 | 1 |
| BNE not taken | 2 | 0 | 1 | 0 | 0 | 0 | 0 |
| LBU           | 0 | 1 | 0 | 1 | 0 | 1 | 0 |
| SB            | 1 | 1 | 0 | 0 | 1 | 0 | 0 |
| JAL           | 4 | 0 | 0 | 1 | 0 | 2 | 1 |
| JALR          | 0 | 1 | 0 | 1 | 0 | 2 | 2 |
| Default       | 7 | 0 | 0 | 0 | 0 | 0 | 0 |

### Datapath Requirements

- The ALU must support ADD, SUB and PASS B.
- The ALU must output a zero flag for branch instructions.
- The PC and result multiplexers require three inputs.
- The register file must prevent writes to x0.
- Data memory must support byte writes and unsigned byte reads.
- The least significant bit of the JALR target must be cleared.

### Unit Testing

Unit tests are located in `tb/unit/decode/`:

- `imm_extend_tb.cpp`
- `control_unit_tb.cpp`

Tests use Verilator and Google Test.

The control unit testbench covers all eight supported instructions,
both BNE outcomes, unsupported instructions and control signal
transitions between instructions.

#### Running the Control Unit Tests

From the repository root:

```bash
verilator --cc --exe --build \
    --top-module control_unit \
    --prefix Vdut \
    --Mdir obj_control_unit \
    -CFLAGS "-std=c++17 -pthread" \
    -LDFLAGS "-lgtest -pthread" \
    rtl/decode/control_unit.sv \
    "$PWD/tb/unit/decode/control_unit_tb.cpp"

./obj_control_unit/Vdut
```
