module program_counter 
    import rv32i_pkg::*;
(
    input   logic               clk,
    input   logic               rst,
    input   logic   [XLEN-1:0]  pc_next,
    output  logic   [XLEN-1:0]  pc
);

always_ff @(posedge clk, posedge rst)
    if (rst) pc <= IMEM_BASE_ADDR;
    else 
        pc <= pc_next;

endmodule
