// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vdut.h for the primary calling header

#ifndef VERILATED_VDUT___024ROOT_H_
#define VERILATED_VDUT___024ROOT_H_  // guard

#include "verilated.h"

class Vdut__Syms;

class Vdut___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    VL_IN8(zero,0,0);
    VL_OUT8(imm_src,2,0);
    VL_OUT8(alu_control,2,0);
    VL_OUT8(alu_src,0,0);
    VL_OUT8(reg_write,0,0);
    VL_OUT8(mem_write,0,0);
    VL_OUT8(result_src,1,0);
    VL_OUT8(pc_src,1,0);
    VL_OUT8(alu_src_a,0,0);
    VL_OUT8(load_ext,2,0);
    VL_IN(ins_input,31,0);

    // INTERNAL VARIABLES
    Vdut__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vdut___024root(Vdut__Syms* symsp, const char* name);
    ~Vdut___024root();
    VL_UNCOPYABLE(Vdut___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);


#endif  // guard
