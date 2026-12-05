module program_counter 
    import riscv_pkg::*;
    import core_pkg::*;
(
    input   logic               clk_i,
    input   logic               rst_i,
    input   logic   [XLEN-1:0]  pc_next_i,
    input   logic               pc_next_valid_i,
    output  logic   [XLEN-1:0]  pc_o,
    output  logic               pc_valid_o
);

always_ff @(posedge clk_i, posedge rst_i) begin
    
    if (rst_i) begin
        pc_o <= IMEM_BASE_ADDR;
        pc_valid_o <= 1'b1;
    end
    else begin
        pc_valid_o <= pc_next_valid_i;
        if (pc_next_valid_i)
            pc_o <= pc_next_i;
    end

end

endmodule
