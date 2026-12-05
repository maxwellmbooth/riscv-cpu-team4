package riscv_pkg;
    // PARAMETERS
    localparam int XLEN = 32;
    localparam int INSTR_WIDTH = 32;
    localparam int INSTR_BYTES = INSTR_WIDTH / 8;
    localparam logic [XLEN-1:0] PC_RESET = '0;

    // ENUMS
    // RV32I opcodes
    typedef enum logic[6:0] {
        OP_LOAD = 7'b0000011,
        OP_MISC_MEM = 7'b0001111,
        OP_STORE = 7'b0100011,
        OP_ALU_IMM = 7'b0010011,
        OP_ALU = 7'b0110011,
        OP_AUIPC = 7'b0010111,
        OP_LUI = 7'b0110111,
        OP_BRANCH = 7'b1100011,
        OP_JALR = 7'b1100111,
        OP_JAL = 7'b1101111,
        OP_SYSTEM = 7'b1110011,
        OP_AMO = 7'b0101111
    } opcode_t;
    
    // Instruction types
    // Immediate formats
    typedef enum logic [2:0] {
        IMM_I = 3'd0,
        IMM_S = 3'd1,
        IMM_B = 3'd2,
        IMM_U = 3'd3,
        IMM_J = 3'd4,
        IMM_NONE = 3'd7
    } imm_src_t;
    
    // ALU operations
    typedef enum logic[3:0] {
        ALU_INVALID,
        ALU_ADD,
        ALU_SUB,
        ALU_SLT,
        ALU_SLTU,
        ALU_SLL,
        ALU_SRL,
        ALU_SRA,
        ALU_OR,
        ALU_XOR,
        ALU_AND
    } alu_op_t;

    // Atomic ALU operations
    typedef enum logic[3:0] {
        AMO_INVALID,
        LR_W,
        SC_W,
        AMO_SWAP_W,
        AMO_ADD_W,
        AMO_XOR_W,
        AMO_AND_W,
        AMO_OR_W,
        AMO_MIN_W,
        AMO_MAX_W,
        AMO_MINU_W,
        AMO_MAXU_W
    } amo_alu_op_t;
    
    // Branch operations
    typedef enum logic[3:0] {
        BRANCH_INVALID,
        BEQ,
        BNE,
        BLT,
        BGE,
        BLTU,
        BGEU,
        JAL,
        JALR
    } branch_op_t;
    
    // Store operations
    typedef enum logic[1:0] {
        STORE_INVALID,
        STORE_BYTE,
        STORE_HALF,
        STORE_WORD
    } store_op_t;
    
    // Load operations
    typedef enum logic[2:0] {
        LOAD_INVALID,
        LOAD_BYTE,
        LOAD_BYTEU,
        LOAD_HALF,
        LOAD_HALFU,
        LOAD_WORD
    } load_op_t;

    // FUNCTIONS
    // Determine which bits to load based on load instruction and offset
    function automatic logic [XLEN-1:0] load_format (
        input logic [XLEN-1:0] rdata,
        input logic [1:0] offset,
        input load_op_t op
    );
        logic [7:0] byte_lane_data = rdata[offset*8 +: 8];
        logic [15:0] half_lane_data = offset[1] ? rdata[31:16] : rdata[15:0];
        unique case (op)
            LOAD_BYTE: return {{24{byte_lane_data[7]}},  byte_lane_data};
            LOAD_BYTEU: return {24'd0,byte_lane_data};
            LOAD_HALF: return {{16{half_lane_data[15]}}, half_lane_data};
            LOAD_HALFU: return {16'd0, half_lane_data};
            default: return rdata;
        endcase
    endfunction
endpackage
