module control_unit 
    import riscv_pkg::*;
    import core_pkg::*;
    (
    input logic [31:0] ins_input_i,
    output imm_src_t imm_src_o,
    output alu_op_t alu_control_o,
    output amo_alu_op_t amo_alu_control_o,
    output logic reg_write_o,
    output logic mem_write_o,
    output rd_sel_t result_src_o,
    output alu_a_sel_t alu_src_a_o,
    output alu_b_sel_t alu_src_b_o,
    output load_op_t load_ext_o,
    output branch_op_t branch_op_o,
    output store_op_t store_op_o,
    output logic amo_instr_o
);

    always_comb begin
        // Default control signals
        imm_src_o = IMM_NONE;
        alu_src_b_o = ALU_B_SEL_RS2;
        alu_control_o = ALU_ADD;
        amo_alu_control_o = AMO_INVALID;
        reg_write_o = 1'b0;
        mem_write_o = 1'b0;
        result_src_o = RD_SEL_ALU;
        alu_src_a_o = ALU_A_SEL_RS1;
        load_ext_o = LOAD_INVALID;
        branch_op_o = BRANCH_INVALID;
        store_op_o = STORE_INVALID;
        amo_instr_o = 1'b0;


        case (ins_input_i[6:0])
            OP_ALU: begin
                //ADD
                if (ins_input_i[14:12] == 3'b000 && ins_input_i[31:25] == 7'b0000000)
                    
                    reg_write_o = 1'b1;
            end

            OP_ALU_IMM: begin
                //ADDI
                if (ins_input_i[14:12] == 3'b000) begin
                    imm_src_o = IMM_I;
                    alu_src_b_o = ALU_B_SEL_IMM;
                    reg_write_o = 1'b1;
                end
            end

            OP_LUI: begin
                imm_src_o = IMM_U;
                result_src_o = RD_SEL_IMM;
                reg_write_o = 1'b1;
            end

            OP_BRANCH: begin
                //BNE
                if (ins_input_i[14:12] == 3'b001) begin

                    imm_src_o = IMM_B;
                    alu_control_o = ALU_SUB;
                    branch_op_o = BNE;
                end
            end

            OP_LOAD: begin
                case (ins_input_i[14:12])

                    3'b000: load_ext_o = LOAD_BYTE;   // LB
                    3'b001: load_ext_o = LOAD_HALF;   // LH
                    3'b010: load_ext_o = LOAD_WORD;   // LW
                    3'b100: load_ext_o = LOAD_BYTEU;  // LBU
                    3'b101: load_ext_o = LOAD_HALFU;  // LHU

                    default: load_ext_o = LOAD_INVALID;

                endcase

                if (load_ext_o != LOAD_INVALID) begin
                    imm_src_o = IMM_I;
                    alu_src_a_o = ALU_A_SEL_RS1;
                    alu_src_b_o = ALU_B_SEL_IMM;
                    alu_control_o = ALU_ADD;
                    reg_write_o = 1'b1;
                    result_src_o = RD_SEL_MEM;
                end
            end

            OP_STORE: begin
                //SB
                if (ins_input_i[14:12] == 3'b000) begin

                    imm_src_o = IMM_S;
                    alu_src_b_o = ALU_B_SEL_IMM;
                    mem_write_o = 1'b1;
                    store_op_o = STORE_BYTE;
                end
            end

            OP_JAL: begin
                //JAL
                imm_src_o = IMM_J;
                reg_write_o = 1'b1;
                result_src_o = RD_SEL_PC;
                alu_src_a_o = ALU_A_SEL_PC;
                alu_src_b_o = ALU_B_SEL_IMM;
                branch_op_o = JAL;
            end

            OP_JALR: begin
                //JALR
                if (ins_input_i[14:12] == 3'b000) begin

                    imm_src_o = IMM_I;
                    reg_write_o = 1'b1;
                    alu_src_b_o = ALU_B_SEL_IMM;
                    result_src_o = RD_SEL_PC;
                    branch_op_o = JALR;
                end
            end

            OP_AUIPC: begin 
                //AUIPC
                imm_src_o = IMM_U;
                alu_src_b_o = ALU_B_SEL_IMM;
                alu_src_a_o = ALU_A_SEL_PC;
                reg_write_o = 1'b1;
            end

            OP_AMO: begin 
                //AMO
                if (ins_input_i[14:12] == 3'b010) begin
                    
                    unique case(ins_input_i[31:27])
                        //5'b00010: amo_alu_control_o = LR_W;
                        //5'b00011: amo_alu_control_o = SC_W;
                        5'b00001: amo_alu_control_o = AMO_SWAP_W;
                        5'b00000: amo_alu_control_o = AMO_ADD_W;
                        5'b00100: amo_alu_control_o = AMO_XOR_W;
                        5'b01100: amo_alu_control_o = AMO_AND_W;
                        5'b01000: amo_alu_control_o = AMO_OR_W;
                        5'b10000: amo_alu_control_o = AMO_MIN_W;
                        5'b10100: amo_alu_control_o = AMO_MAX_W;
                        5'b11000: amo_alu_control_o = AMO_MINU_W;
                        5'b11100: amo_alu_control_o = AMO_MAXU_W;
                        default: amo_alu_control_o = AMO_INVALID;
                    endcase

                    if (amo_alu_control_o != AMO_INVALID) begin 
                        amo_instr_o = 1'b1;
                        reg_write_o = 1'b1;
                        mem_write_o = 1'b1;
                        result_src_o = RD_SEL_MEM;
                        load_ext_o = LOAD_WORD;
                        store_op_o = STORE_WORD;
                    end
                end
            end

            default: begin end
        endcase
    end
endmodule

// assign src_a = alu_src_a_o ? pc : rd1;
// assign src_b = alu_src_b_o   ? imm_ext : rd2;
