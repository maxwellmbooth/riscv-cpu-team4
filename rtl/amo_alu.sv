module amo_alu  
    import riscv_pkg::*;
(
    input logic [XLEN-1:0] a_i,
    input logic [XLEN-1:0] b_i,
    input amo_alu_op_t op_i,
    output logic [XLEN-1:0] res_o
);

    logic lt, ltu;
    assign lt = ($signed(a_i) < $signed(b_i));
    assign ltu = (a_i < b_i);
    
    always_comb begin
        unique case(op_i)
            AMO_INVALID: res_o = '0;
            AMO_SWAP_W: res_o = b_i;
            AMO_ADD_W: res_o = a_i + b_i;
            AMO_XOR_W: res_o = a_i ^ b_i;
            AMO_AND_W: res_o = a_i & b_i;
            AMO_OR_W: res_o = a_i | b_i;
            AMO_MIN_W: res_o = lt ? a_i : b_i;
            AMO_MAX_W: res_o = lt ? b_i : a_i;
            AMO_MINU_W: res_o = ltu ? a_i : b_i;
            AMO_MAXU_W: res_o = ltu ? b_i : a_i;
            default: res_o = '0;
        endcase
    end
    
endmodule
