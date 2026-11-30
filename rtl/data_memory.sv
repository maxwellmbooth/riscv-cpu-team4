module data_memory #(
    parameter int ADDR_WIDTH = 17 
)(
    input logic     clk_i,
    input logic [ADDR_WIDTH - 1:0]     addr_i,
    input logic [3:0]    byte_en_i, //which bytes to write 
    input logic [31:0]  wdata_i,       
    output logic [31:0]  rdata_o
    //4 bytes from addr
    
);
    //storage 
    //work out the addresses of the 3 bytes after addr_i

    
    logic[7:0] mem [0: 2**ADDR_WIDTH -1];
    //making the memory "boxes"

    
    //split mem into 3 parts + write each byte seperately 

    initial $readmemh("data.hex", mem, 'h10000);

    assign rdata_o = {mem[addr_i + ADDR_WIDTH'(3)], mem[addr_i + ADDR_WIDTH'(2)], mem[addr_i + ADDR_WIDTH'(1)], mem[addr_i]};

    always_ff @ (posedge clk_i) begin
        if (byte_en_i[0]) mem[addr_i] <= wdata_i[7:0];//only write one byte (lowest endian)
        if (byte_en_i[1]) mem[addr_i + ADDR_WIDTH'(1)] <= wdata_i[15:8];//only writes lowest two bytes
        if(byte_en_i[2]) mem[addr_i + ADDR_WIDTH'(2)] <= wdata_i[23:16]; //only writes lowest 3 bytes
        if (byte_en_i[3]) mem[addr_i + ADDR_WIDTH'(3)] <= wdata_i[31:24];


    end

endmodule 
