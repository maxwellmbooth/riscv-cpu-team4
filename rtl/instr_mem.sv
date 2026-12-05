module instr_mem 
    import core_pkg::*;
    import riscv_pkg::*;
(
    input   logic   [XLEN-1:0]          pc_i,
    output  logic   [INSTR_WIDTH-1:0]   instr_o
);

localparam int IMEM_INDEX_WIDTH = $clog2(IMEM_SIZE);
logic [IMEM_INDEX_WIDTH-1:0] pc_byte;
logic [7:0] imem_array [0: IMEM_SIZE-1];

initial 
    //populate instruction memory with the
    //instructions in program.hex
    $readmemh("program.hex", imem_array);

//byte addressing to access 32-bit instruction
always_comb begin
    pc_byte = IMEM_INDEX_WIDTH'(pc_i - IMEM_BASE_ADDR);
    for (int i = 0; i < INSTR_BYTES; ++i) begin 
        instr_o[i*8 +: 8] = imem_array[pc_byte + IMEM_INDEX_WIDTH'(i)];
    end
end

endmodule
