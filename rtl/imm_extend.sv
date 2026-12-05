module imm_extend
    import riscv_pkg::*;
(
    input logic [2:0] imm_src_i,
    input logic [XLEN-1:7] imm_input_i,
    output logic[XLEN-1:0] imm_ext_o
);
always_comb begin
        case (imm_src_i)
            // I-type
            IMM_I: imm_ext_o = {{20{imm_input_i[31]}}, imm_input_i[31:20]};

            // S-type
            IMM_S: imm_ext_o = {{20{imm_input_i[31]}}, imm_input_i[31:25], imm_input_i[11:7]};

            // B-type
            IMM_B: imm_ext_o = {{19{imm_input_i[31]}}, imm_input_i[31], imm_input_i[7],
                           imm_input_i[30:25], imm_input_i[11:8], 1'b0};

            // U-type
            IMM_U: imm_ext_o = {imm_input_i[31:12], 12'b0};

            // J-type
            IMM_J: imm_ext_o = {{11{imm_input_i[31]}}, imm_input_i[31], imm_input_i[19:12],
                           imm_input_i[20], imm_input_i[30:21], 1'b0};

            IMM_NONE: imm_ext_o = 32'b0;

            default: imm_ext_o = 32'b0;
        endcase
    end
endmodule
