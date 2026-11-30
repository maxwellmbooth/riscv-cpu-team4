package rv32i_pkg;
    localparam int XLEN = 32; //data width of the registers

    localparam int INSTR_WIDTH = 32;
    localparam int INSTR_BYTES = INSTR_WIDTH / 8;

    localparam int IMEM_SIZE = 2**12;
    localparam logic [XLEN-1:0] IMEM_BASE_ADDR = XLEN'(hBFC00000);
    localparam logic [XLEN-1:0] IMEM_MAX_ADDR = IMEM_BASE_ADDR + IMEM_SIZE - XLEN'(1);
endpackage
