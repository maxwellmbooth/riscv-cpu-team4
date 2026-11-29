//two helpers, store(addr,data,op) and load(addr,op)
// memory stores bytes, but cpu asks for different sizes
//the cpu says !store this value, but only 1 byte, and mem stage switches on the right no. of byte enables
/*sb → 1 byte
sh → 2 bytes
sw → 4 bytes


loading: memory always hands back 4 bytes. if the cpu only asked for 1 or 2, memory stage keeps those and fills the rest of the 32 bits:

lbu / lhu (unsigned) → fill with 0s
lb / lh (signed) → fill with copies of the top bit, so negative numbers stay negative
lw → keep all 4 bytes as they are


we must test does each ins read and write the exact byte it should? 

stores write the right number of bytes: sb changes 1 byte, sh 2, sw 4. nothing else in memory changes
loads fill the top bits correctly: unsigned loads add 0s, signed loads copy the sign bit. we check both a negative byte (top bit 1) and a positive one (top bit 0)
data comes back the same as it went in: store a value, load it back, and it matches
nothing is written when it shouldn't be: with mem_we_i off, memory stays the same

*/