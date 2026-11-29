module fetch 
    import rv32i_pkg::*;
(
    input   logic                       clk_i,
    input   logic                       rst_i,
    input   logic                       redirect_i,
    input   logic   [XLEN-1:0]          branch_addr_i,
    output  logic   [INSTR_WIDTH-1:0]   instr_o,
    output  logic   [XLEN-1:0]          pc_o,
    output  logic   [XLEN-1:0]          pc_incr_o
);

logic [XLEN-1:0] pc_next;

always_comb begin
    pc_incr_o = pc_o + INSTR_BYTES;
    pc_next = redirect_i ? branch_addr_i : pc_incr_o;
end

program_counter program_counter (
    .clk(clk_i),
    .rst(rst_i),
    .pc_next(pc_next),
    .pc(pc_o)
);

instr_mem instr_mem (
    .pc(pc_o),
    .instr(instr_o)
);

endmodule
