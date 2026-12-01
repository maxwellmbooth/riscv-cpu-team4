module load_extend (
    input logic [31:0] read_data,
    input logic [1:0] addr_offset,
    input logic [2:0] load_ext,
    output logic [31:0] load_data
);

    logic [7:0] word_byte;
    logic [15:0] word_half;

    // Load extension control encodings
    localparam LB = 3'b000;
    localparam LH = 3'b001;
    localparam LW = 3'b010;
    localparam LBU = 3'b100;
    localparam LHU = 3'b101;

    always_comb begin
        case (addr_offset)
            2'b00: word_byte = read_data[7:0];
            2'b01: word_byte = read_data[15:8];
            2'b10: word_byte = read_data[23:16];
            2'b11: word_byte = read_data[31:24];

            default: word_byte = 8'b0;
        endcase
    end

    assign word_half = addr_offset[1] ? read_data[31:16] : read_data[15:0];

    always_comb begin
        case(load_ext)
            // LB: Sign-extend byte
            LB: load_data = {{24{word_byte[7]}}, word_byte};

            // LH: Sign-extend halfword
            LH: load_data = {{16{word_half[15]}}, word_half};

            // LW: Return entire word
            LW: load_data = read_data;

            // LBU: Zero-extend byte
            LBU: load_data = {24'b0, word_byte};

            // LHU: Zero-extend halfword
            LHU: load_data = {16'b0, word_half};

            default: load_data = 32'b0;
        endcase
    end

endmodule