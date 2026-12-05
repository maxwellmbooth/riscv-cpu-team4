module cache# (parameter int ADDR_WIDTH = 17)(
    input logic     clk_i,
    input logic [ADDR_WIDTH - 1:0]     addr_i,
    input logic [3:0]    byte_en_i, //which bytes to write 
    input logic [31:0]  wdata_i, 
    input logic     re_i,        
    output logic [31:0]  rdata_o,
    output logic        hit_o //returns 1 if this access was a hit 
    //4 bytes from addr
);

//initliase parameters

localparam int SETS = 512;
localparam int INDEX_BITS = 9;
localparam int OFFSET_BITS = 2;
localparam int TAG_BITS = ADDR_WIDTH - INDEX_BITS - OFFSET_BITS; //tag bits is just whats left over from the addr

//split address 
logic[TAG_BITS - 1:0] tag;
logic[INDEX_BITS - 1:0] index;
logic[OFFSET_BITS - 1:0] offset;


assign tag    = addr_i[ADDR_WIDTH-1:INDEX_BITS+OFFSET_BITS];
assign index  = addr_i[INDEX_BITS+OFFSET_BITS-1:OFFSET_BITS];
assign offset = addr_i[OFFSET_BITS-1:0];

//cache storage: way 0 and way 1 
//two address that share a way can both be stored at once 
// valid - 1 if this slot holds real data 
// tag - which address the stored word belolngs to 
// data - stored word 

logic                valid0 [SETS];
logic                valid1 [SETS];
logic [TAG_BITS-1:0] tag0   [SETS];
logic [TAG_BITS-1:0] tag1   [SETS];
logic [31:0]         data0  [SETS];
logic [31:0]         data1  [SETS];
logic                lru    [SETS];              // 0 = replace way 0 next, 1 = replace way 1 next


//initialise values in that they start empty so no leftover tags 
initial begin 
for (int i=0; i < SETS; i++) begin 

    valid0[i] = 1'b0;
    valid1[i] = 1'b0;
    lru[i] = 1'b0;

    //going through each bit of valid0 and valid1 and resetting them 
end 

end 



//check if its a hit 
//check both ways, then check that tag matches the address 


logic hit0, hit1, hit;

assign hit0 = valid0[index] && (tag0[index] == tag);
assign hit1 = valid1[index] && (tag1[index] == tag);
assign hit = hit0 || hit1; //is in either way


//we have to rearrange the way the data is laid out in the cache so that enable still works 

logic [ADDR_WIDTH-1:0] word_addr;
logic [3:0]            mem_byte_en;
logic [31:0]           mem_wdata;
logic [31:0]           mem_rdata;

assign word_addr = {addr_i[ADDR_WIDTH - 1:OFFSET_BITS], {OFFSET_BITS{1'b0}}}; //replace leftover offsets with 0s

assign mem_byte_en = byte_en_i << offset; 

assign mem_wdata = wdata_i << {offset, 3'b000};


data_memory #(.ADDR_WIDTH(ADDR_WIDTH)) dmem (
    .clk_i    (clk_i),
    .addr_i   (word_addr),
    .byte_en_i(mem_byte_en),                     
    .wdata_i  (mem_wdata),
    .rdata_o  (mem_rdata)       // the whole aligned word
);

//we want to pick the cached word on a hit, the memory word on a miss, then shift right so the byte ends up in [7:0]

logic [31:0] word;

//to be continued, assign word and only count it as a hit if this is a load or store instruction 
//then always_ff @ posedge  update cache on rising clock edge and implement lru rule 


 
assign word = hit0 ? data0[index] : (hit1 ? data1[index] : mem_rdata);

assign rdata_o = word >> {offset, 3'b000};

assign hit_o   = hit && (re_i || (byte_en_i != 4'b0000));

//on rising clock edge update cache, lru 
//if a way it used, point lru at the other way because that one is now least recently used


always_ff @(posedge clk_i) begin 
    if (byte_en_i != 4'b0000) begin
        //update cached copy if its a hit (store)
        if (hit0) begin 
            for (int i= 0; i < 4; i++ )
                if (mem_byte_en[i]) data0[index][8*i +: 8] <= mem_wdata[8*i +: 8];
            lru[index] <= 1'b1;
        end else if (hit1) begin 

            
            for (int i = 0; i < 4; i++)
                if (mem_byte_en[i]) data1[index][8*i +: 8] <= mem_wdata[8*i +: 8];
            lru[index] <= 1'b0;
        end 

    end 
        else if (re_i) begin 
            //load, same for way 1 
            if (hit0) begin 
                lru[index] <= 1'b1; //hit in way 0 
            end 
            else if (hit1) begin 
                lru[index] <= 1'b0;
            end 
            else if (lru[index] == 1'b0) begin
                //miss, copy word into way 0 
                valid0[index] <= 1'b1;
                tag0[index]   <= tag;
                data0[index]  <= mem_rdata;
                lru[index]    <= 1'b1;
            end 
            else begin 
                //miss, copy word into way 1 

                valid1[index] <= 1'b1;
                tag1[index]   <= tag;
                data1[index]  <= mem_rdata;
                lru[index]    <= 1'b0;

        end 
        //otherwise (do nothing)

    end 

end 

endmodule 


/* explanation of always_ff:


changes whats stored in cache and accoutns for 3 cases 

- if we store,

hit in way 0: update the stored word in way 0
hit in way 1: update way 1
miss: neither if is true, so nothing happens. a store doesn't add new words to the cache (no-write-allocate)
then 8*b + 8 takes the next 8 bits, spatial locaility



*/ 

