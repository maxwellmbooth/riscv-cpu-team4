module control_unit (
    input  logic [31:0] ins_input,
    input  logic zero,

    output logic [2:0] imm_src,
    output logic [2:0] alu_control,
    output logic alu_src,
    output logic reg_write,
    output logic mem_write,
    output logic [1:0] result_src,
    output logic [1:0] pc_src,
    output logic alu_src_a,
    output logic [2:0] load_ext
);

    // Instruction opcodes
    localparam logic [6:0] OP_ARITH = 7'b0110011;
    localparam logic [6:0] OP_ARITHI = 7'b0010011;
    localparam logic [6:0] OP_LOAD = 7'b0000011;
    localparam logic [6:0] OP_STORE = 7'b0100011;
    localparam logic [6:0] OP_BRANCH = 7'b1100011;
    localparam logic [6:0] OP_LUI = 7'b0110111;
    localparam logic [6:0] OP_JAL = 7'b1101111;
    localparam logic [6:0] OP_JALR = 7'b1100111;
    localparam logic [6:0] OP_AUIPC = 7'b0010111;

    // Immediate formats
    localparam logic [2:0] IMM_I = 3'd0;
    localparam logic [2:0] IMM_S = 3'd1;
    localparam logic [2:0] IMM_B = 3'd2;
    localparam logic [2:0] IMM_U = 3'd3;
    localparam logic [2:0] IMM_J = 3'd4;
    localparam logic [2:0] IMM_NONE = 3'd7;

    // ALU operations
    localparam logic [2:0] ALU_ADD = 3'd0;
    localparam logic [2:0] ALU_SUB = 3'd1;
    localparam logic [2:0] ALU_PASS = 3'd7;

    // Result selection
    localparam logic [1:0] RESULT_ALU = 2'd0;
    localparam logic [1:0] RESULT_MEM = 2'd1;
    localparam logic [1:0] RESULT_PC4 = 2'd2;

    // Program counter selection
    localparam logic [1:0] PC_PLUS_4 = 2'd0;
    localparam logic [1:0] PC_TARGET = 2'd1;
    localparam logic [1:0] PC_REG = 2'd2;

    //Load byte selection 
    localparam logic [2:0] LB = 3'b000;
    localparam logic [2:0] LH = 3'b001;
    localparam logic [2:0] LW = 3'b010;
    localparam logic [2:0] LBU = 3'b100;
    localparam logic [2:0] LHU = 3'b101;


    always_comb begin

        // Default control signals
        imm_src = IMM_NONE;
        alu_src = 1'b0;
        alu_control = ALU_ADD;
        reg_write = 1'b0;
        mem_write = 1'b0;
        result_src = RESULT_ALU;
        pc_src = PC_PLUS_4;
        alu_src_a = 1'b0;
        load_ext = LW;
        

        case (ins_input[6:0])
            OP_ARITH: begin
                //ADD
                if (ins_input[14:12] == 3'b000 && ins_input[31:25] == 7'b0000000)
                    reg_write = 1'b1;
            end

            OP_ARITHI: begin
                //ADDI
                if (ins_input[14:12] == 3'b000) begin
                    imm_src = IMM_I;
                    alu_src = 1'b1;
                    reg_write = 1'b1;
                end
            end

            OP_LUI: begin
                imm_src = IMM_U;
                alu_src = 1'b1;
                alu_control = ALU_PASS;
                reg_write = 1'b1;
            end

            OP_BRANCH: begin
                //BNE
                if (ins_input[14:12] == 3'b001) begin

                    imm_src = IMM_B;
                    alu_control = ALU_SUB;

                    if (!zero) begin
                        pc_src = PC_TARGET;
                    end
                end
            end

            OP_LOAD: begin
                case (ins_input[14:12])

                    // LB
                    3'b000: begin
                        imm_src    = IMM_I;
                        alu_src    = 1'b1;
                        reg_write  = 1'b1;
                        result_src = RESULT_MEM;
                        load_ext  = LB;
                    end
                    // LH
                    3'b001: begin
                        imm_src    = IMM_I;
                        alu_src    = 1'b1;
                        reg_write  = 1'b1;
                        result_src = RESULT_MEM;
                        load_ext  = LH;
                    end

                    // LW
                    3'b010: begin
                        imm_src    = IMM_I;
                        alu_src    = 1'b1;
                        reg_write  = 1'b1;
                        result_src = RESULT_MEM;
                        load_ext  = LW;
                    end

                    // LBU
                    3'b100: begin
                        imm_src    = IMM_I;
                        alu_src    = 1'b1;
                        reg_write  = 1'b1;
                        result_src = RESULT_MEM;
                        load_ext  = LBU;
                    end

                    // LHU
                    3'b101: begin
                        imm_src    = IMM_I;
                        alu_src    = 1'b1;
                        reg_write  = 1'b1;
                        result_src = RESULT_MEM;
                        load_ext  = LHU;
                    end

                    default: begin
                    end

                endcase
            end

            OP_STORE: begin
                //SB
                if (ins_input[14:12] == 3'b000) begin

                    imm_src = IMM_S;
                    alu_src = 1'b1;
                    mem_write = 1'b1;
                end
            end

            OP_JAL: begin
                //JAL
                imm_src = IMM_J;
                reg_write = 1'b1;
                result_src = RESULT_PC4;
                pc_src = PC_TARGET;
            end

            OP_JALR: begin
                //JALR
                if (ins_input[14:12] == 3'b000) begin

                    imm_src = IMM_I;
                    alu_src = 1'b1;
                    reg_write = 1'b1;
                    result_src = RESULT_PC4;
                    pc_src = PC_REG;
                end
            end

            OP_AUIPC: begin 
                //AUIPC
                imm_src = IMM_U;
                alu_src = 1'b1;
                alu_src_a = 1'b1;
            end


            default: begin end
        endcase
    end
endmodule

// assign src_a = alu_src_a ? pc : rd1;
// assign src_b = alu_src   ? imm_ext : rd2;