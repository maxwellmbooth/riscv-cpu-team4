module instr_mem 
    import rv32i_pkg::*;
(
    input   logic   [XLEN-1:0]          pc,
    output  logic   [INSTR_WIDTH-1:0]   instr
);

localparam int IMEM_ARRAY_SIZE = IMEM_SIZE / INSTR_BYTES;
logic [INSTR_WIDTH-1:0] imem_array [IMEM_ARRAY_SIZE-1:0];

localparam int IMEM_INDEX_WIDTH = $clog2(IMEM_ARRAY_SIZE);
logic [IMEM_INDEX_WIDTH-1:0] pc_word;

initial 
    //populate instruction memory with the
    //instructions in program.hex
    $readmemh("program.hex", imem_array);

//word_addressing
assign pc_word = IMEM_INDEX_WIDTH'((pc - IMEM_BASE_ADDR) / INSTR_BYTES);
assign instr = imem_array[pc_word];

endmodule
