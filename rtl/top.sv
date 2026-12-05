module top
    import riscv_pkg::*;
    import core_pkg::*;
(
    input logic clk,
    input logic rst,
    input logic trigger,
    output logic [XLEN-1:0] a0
);

    // Fetch signals
    logic [XLEN-1:0] pc, pc_next, pc_plus4;
    logic [INSTR_WIDTH-1:0] instruction;
    logic pc_next_valid, instr_valid;
    pc_redirect_t pc_redirect;

    // Control signals
    alu_a_sel_t alu_a_sel;
    alu_b_sel_t alu_b_sel;
    alu_op_t alu_op;
    amo_alu_op_t amo_alu_op;
    branch_op_t branch_op;
    imm_src_t imm_src;
    rd_sel_t rd_sel;
    load_op_t load_op;
    store_op_t store_op;
    logic reg_write, mem_write, amo_instr;

    // Register file signals
    logic [4:0] rs1_addr, rs2_addr, rd_addr;
    logic [XLEN-1:0] rs1_data, rs2_data, rd_data;
    logic rd_we;

    // Execute signals
    logic [XLEN-1:0] imm;
    logic [XLEN-1:0] alu_a, alu_b, alu_res;
    logic alu_eq, alu_lt, alu_ltu;
    logic [XLEN-1:0] mem_addr;

    // Memory signals
    logic [XLEN-1:0] load_data;
    logic [XLEN-1:0] store_data;
    logic [XLEN-1:0] amo_alu_res;


    // Fetch
    assign pc_plus4 = pc + INSTR_BYTES;
    assign pc_next = pc_redirect.valid ? pc_redirect.target : pc_plus4;

    assign pc_next_valid =
        (pc_next >= IMEM_BASE_ADDR) &&
        (pc_next <= IMEM_MAX_ADDR) &&
        (pc_next[1:0] == 2'b00);

    program_counter program_counter_inst (
        .clk_i(clk),
        .rst_i(rst),
        .pc_next_i(pc_next),
        .pc_next_valid_i(pc_next_valid),
        .pc_o(pc),
        .pc_valid_o(instr_valid)
    );

    instr_mem instr_mem_inst (
        .pc_i(pc),
        .instr_o(instruction)
    );


    // Decode
    control_unit control_unit_inst (
        .ins_input_i(instruction),
        .imm_src_o(imm_src),
        .alu_control_o(alu_op),
        .amo_alu_control_o(amo_alu_op),
        .reg_write_o(reg_write),
        .mem_write_o(mem_write),
        .result_src_o(rd_sel),
        .alu_src_a_o(alu_a_sel),
        .alu_src_b_o(alu_b_sel),
        .load_ext_o(load_op),
        .branch_op_o(branch_op),
        .store_op_o(store_op),
        .amo_instr_o(amo_instr)
    );

    imm_extend imm_extend_inst (
        .imm_src_i(imm_src),
        .imm_input_i(instruction[31:7]),
        .imm_ext_o(imm)
    );


    // Register file
    assign rs1_addr = instruction[19:15];
    assign rs2_addr = instruction[24:20];
    assign rd_addr  = instruction[11:7];

    assign rd_we = reg_write && instr_valid;

    regfile regfile_inst (
        .clk_i(clk),
        .rst_i(rst),
        .rs1_addr_i(rs1_addr),
        .rs2_addr_i(rs2_addr),
        .rd_addr_i(rd_addr),
        .rd_data_i(rd_data),
        .rd_we_i(rd_we),
        .rs1_data_o(rs1_data),
        .rs2_data_o(rs2_data),
        .a0_o(a0)
    );


    // Execute
    assign alu_a = (alu_a_sel == ALU_A_SEL_PC) ? pc : rs1_data;
    assign alu_b = (alu_b_sel == ALU_B_SEL_IMM) ? imm : rs2_data;
    assign mem_addr = amo_instr ? rs1_data : alu_res;

    alu alu_inst (
        .a_i(alu_a),
        .b_i(alu_b),
        .op_i(alu_op),
        .res_o(alu_res),
        .eq_o(alu_eq),
        .lt_o(alu_lt),
        .ltu_o(alu_ltu)
    );

    branch_unit branch_unit_inst (
        .branch_op_i(branch_op),
        .alu_eq_i(alu_eq),
        .alu_lt_i(alu_lt),
        .alu_ltu_i(alu_ltu),
        .pc_i(pc),
        .imm_i(imm),
        .alu_res_i(alu_res),
        .pc_redirect_o(pc_redirect)
    );


    // Memory
    assign store_data = amo_instr ? amo_alu_res : rs2_data;

    memory_stage memory_stage_inst (
        .clk_i(clk),
        .addr_i(mem_addr),
        .store_data_i(store_data),
        .mem_we_i(mem_write && instr_valid && !rst),
        .store_op_i(store_op),
        .load_op_i(load_op),
        .load_data_o(load_data)
    );

    amo_alu amo_alu_inst (
        .a_i(load_data),
        .b_i(rs2_data),
        .op_i(amo_alu_op),
        .res_o(amo_alu_res)
    );


    // Writeback
    writeback writeback_inst (
        .rd_sel_i(rd_sel),
        .alu_result_i(alu_res),
        .imm_i(imm),
        .load_data_i(load_data),
        .pc_plus4_i(pc_plus4),
        .rd_data_o(rd_data)
    );

endmodule
