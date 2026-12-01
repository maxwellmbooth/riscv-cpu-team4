module control_unit 
    import riscv_pkg::*;
    import core_pkg::*;
    (
    input logic [31:0] ins_input,
    output imm_src_t imm_src,
    output alu_op_t alu_control,
    output logic reg_write,
    output logic mem_write,
    output rd_sel_t result_src,
    output alu_a_sel_t alu_src_a,
    output alu_b_sel_t alu_src,
    output load_op_t load_ext,
    output branch_op_t branch_op,
    output store_op_t store_op
);

    always_comb begin
        // Default control signals
        imm_src = IMM_NONE;
        alu_src = ALU_B_SEL_RS2;
        alu_control = ALU_ADD;
        reg_write = 1'b0;
        mem_write = 1'b0;
        result_src = RD_SEL_ALU;
        alu_src_a = ALU_A_SEL_RS1;
        load_ext = LOAD_INVALID;
        branch_op = BRANCH_INVALID;
        store_op = STORE_INVALID;


        case (ins_input[6:0])
            OP_ALU: begin
                //ADD
                if (ins_input[14:12] == 3'b000 && ins_input[31:25] == 7'b0000000)
                    
                    reg_write = 1'b1;
            end

            OP_ALU_IMM: begin
                //ADDI
                if (ins_input[14:12] == 3'b000) begin
                    imm_src = IMM_I;
                    alu_src = ALU_B_SEL_IMM;
                    reg_write = 1'b1;
                end
            end

            OP_LUI: begin
                imm_src = IMM_U;
                result_src = RD_SEL_IMM;
                reg_write = 1'b1;
            end

            OP_BRANCH: begin
                //BNE
                if (ins_input[14:12] == 3'b001) begin

                    imm_src = IMM_B;
                    alu_control = ALU_SUB;
                    branch_op = BNE;
                end
            end

            OP_LOAD: begin
                case (ins_input[14:12])

                    3'b000: load_ext = LOAD_BYTE;   // LB
                    3'b001: load_ext = LOAD_HALF;   // LH
                    3'b010: load_ext = LOAD_WORD;   // LW
                    3'b100: load_ext = LOAD_BYTEU;  // LBU
                    3'b101: load_ext = LOAD_HALFU;  // LHU

                    default: load_ext = LOAD_INVALID;

                endcase

                if (load_ext != LOAD_INVALID) begin
                    imm_src = IMM_I;
                    alu_src_a = ALU_A_SEL_RS1;
                    alu_src = ALU_B_SEL_IMM;
                    alu_control = ALU_ADD;
                    reg_write = 1'b1;
                    result_src = RD_SEL_MEM;
                end
            end

            OP_STORE: begin
                //SB
                if (ins_input[14:12] == 3'b000) begin

                    imm_src = IMM_S;
                    alu_src = ALU_B_SEL_IMM;
                    mem_write = 1'b1;
                    store_op = STORE_BYTE;
                end
            end

            OP_JAL: begin
                //JAL
                imm_src = IMM_J;
                reg_write = 1'b1;
                result_src = RD_SEL_PC;
                alu_src_a = ALU_A_SEL_PC;
                alu_src = ALU_B_SEL_IMM;
                branch_op = JAL;
            end

            OP_JALR: begin
                //JALR
                if (ins_input[14:12] == 3'b000) begin

                    imm_src = IMM_I;
                    reg_write = 1'b1;
                    alu_src = ALU_B_SEL_IMM;
                    result_src = RD_SEL_PC;
                    branch_op = JALR;
                end
            end

            OP_AUIPC: begin 
                //AUIPC
                imm_src = IMM_U;
                alu_src = ALU_B_SEL_IMM;
                alu_src_a = ALU_A_SEL_PC;
                reg_write = 1'b1;
            end


            default: begin end
        endcase
    end
endmodule

// assign src_a = alu_src_a ? pc : rd1;
// assign src_b = alu_src   ? imm_ext : rd2;
