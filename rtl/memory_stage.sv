module memory_stage

    import riscv_pkg::*;//import package
( 
    input logic mem_re_i, //1 ins load
    input logic    clk_i, 
    /* verilator lint_off UNUSED */
    input logic [XLEN -1:0] addr_i,
    /* verilator lint_on UNUSED */
    input logic [XLEN - 1:0] store_data_i,//rs2
    input logic mem_we_i, //1 = instruction is store 
    input store_op_t store_op_i,
    input load_op_t load_op_i, 
    output logic [XLEN -1:0] load_data_o
);

    logic [3:0] byte_en;
    logic [XLEN - 1:0] raw;


//which bytes to write 
    always_comb begin
        byte_en = 4'b0000;
        if (mem_we_i) begin
        case(store_op_i)
            STORE_BYTE: byte_en = 4'b0001;
            STORE_HALF: byte_en = 4'b0011;
            STORE_WORD: byte_en = 4'b1111;
            default:    byte_en = 4'b0000;
        endcase
    end
    end 

    cache dmem (
        .clk_i    (clk_i),
        .addr_i   (addr_i[16:0]),
        .byte_en_i(byte_en),
        .wdata_i  (store_data_i),
        .re_i(raw),
        .rdata_o  (raw),
        /* verilator lint_off PINCONNECTEMPTY */
        .hit_o    ()
        /* verilator lint_on PINCONNECTEMPTY */
    );

    always_comb begin
        case (load_op_i)
            LOAD_BYTE:  load_data_o = {{24{raw[7]}},  raw[7:0]};   //lb:  copy sign bit
            LOAD_BYTEU: load_data_o = {24'b0,         raw[7:0]};   //lbu: fill with 0s
            LOAD_HALF:  load_data_o = {{16{raw[15]}}, raw[15:0]};  //lh
            LOAD_HALFU: load_data_o = {16'b0,         raw[15:0]};  //lhu
            LOAD_WORD: load_data_o = raw;                          //lw
            default:   load_data_o = '0;

        endcase
    end
endmodule
