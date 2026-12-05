module fetch 
    import core_pkg::*;
    import riscv_pkg::*;
(
    input   logic                       clk_i,
    input   logic                       rst_i,
    input   logic                       redirect_i,
    input   logic   [XLEN-1:0]          branch_addr_i,
    output  logic   [INSTR_WIDTH-1:0]   instr_o,
    output  logic   [XLEN-1:0]          pc_o,
    output  logic   [XLEN-1:0]          pc_plus4_o, //provided for return register
    output  logic                       instr_valid_o
);

logic [XLEN-1:0] pc_next;
logic pc_next_valid;

always_comb begin
    pc_plus4_o = pc_o + INSTR_BYTES;
    pc_next = redirect_i ? branch_addr_i : pc_plus4_o;
    pc_next_valid =
        (pc_next >= IMEM_BASE_ADDR) && //not less than base address
        (pc_next <= IMEM_MAX_ADDR) && //not greater than max imem address
        (pc_next[1:0] == 2'b00); //address not misaligned (specifically for 4-byte instructions)
end

program_counter program_counter (
    .clk_i(clk_i),
    .rst_i(rst_i),
    .pc_next_i(pc_next),
    .pc_next_valid_i(pc_next_valid),
    .pc_o(pc_o),
    .pc_valid_o(instr_valid_o)
);

instr_mem instr_mem (
    .pc_i(pc_o),
    .instr_o(instr_o)
);

endmodule
