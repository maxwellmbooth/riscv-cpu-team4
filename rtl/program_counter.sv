module program_counter 
    import riscv_pkg::*;
    import core_pkg::*;
(
    input   logic               clk,
    input   logic               rst,
    input   logic   [XLEN-1:0]  pc_next,
    input   logic               pc_next_valid,
    output  logic   [XLEN-1:0]  pc,
    output  logic               pc_valid
);

always_ff @(posedge clk, posedge rst) begin
    
    if (rst) begin
        pc <= IMEM_BASE_ADDR;
        pc_valid <= 1'b1;
    end
    else begin
        pc_valid <= pc_next_valid;
        if (pc_next_valid)
            pc <= pc_next;
    end

end

endmodule
