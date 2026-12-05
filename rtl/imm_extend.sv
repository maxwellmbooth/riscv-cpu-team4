module imm_extend
    import riscv_pkg::*;
(
    input logic [2:0] imm_src,
    input logic [XLEN-1:7] imm_input,
    output logic[XLEN-1:0] imm_ext
);
always_comb begin
        case (imm_src)
            // I-type
            IMM_I: imm_ext = {{20{imm_input[31]}}, imm_input[31:20]};

            // S-type
            IMM_S: imm_ext = {{20{imm_input[31]}}, imm_input[31:25], imm_input[11:7]};

            // B-type
            IMM_B: imm_ext = {{19{imm_input[31]}}, imm_input[31], imm_input[7],
                           imm_input[30:25], imm_input[11:8], 1'b0};

            // U-type
            IMM_U: imm_ext = {imm_input[31:12], 12'b0};

            // J-type
            IMM_J: imm_ext = {{11{imm_input[31]}}, imm_input[31], imm_input[19:12],
                           imm_input[20], imm_input[30:21], 1'b0};

            IMM_NONE: imm_ext = 32'b0;

            default: imm_ext = 32'b0;
        endcase
    end
endmodule
