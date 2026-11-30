// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdut.h for the primary calling header

#include "verilated.h"

#include "Vdut___024root.h"

VL_INLINE_OPT void Vdut___024root___combo__TOP__0(Vdut___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdut__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdut___024root___combo__TOP__0\n"); );
    // Init
    CData/*7:0*/ load_extend__DOT__word_byte;
    SData/*15:0*/ load_extend__DOT__word_half;
    // Body
    if ((2U & (IData)(vlSelf->addr_offset))) {
        load_extend__DOT__word_byte = (0xffU & ((1U 
                                                 & (IData)(vlSelf->addr_offset))
                                                 ? 
                                                (vlSelf->read_data 
                                                 >> 0x18U)
                                                 : 
                                                (vlSelf->read_data 
                                                 >> 0x10U)));
        load_extend__DOT__word_half = (0xffffU & (vlSelf->read_data 
                                                  >> 0x10U));
    } else {
        load_extend__DOT__word_byte = (0xffU & ((1U 
                                                 & (IData)(vlSelf->addr_offset))
                                                 ? 
                                                (vlSelf->read_data 
                                                 >> 8U)
                                                 : vlSelf->read_data));
        load_extend__DOT__word_half = (0xffffU & vlSelf->read_data);
    }
    vlSelf->load_data = ((4U & (IData)(vlSelf->load_ext))
                          ? ((2U & (IData)(vlSelf->load_ext))
                              ? 0U : ((1U & (IData)(vlSelf->load_ext))
                                       ? (IData)(load_extend__DOT__word_half)
                                       : (IData)(load_extend__DOT__word_byte)))
                          : ((2U & (IData)(vlSelf->load_ext))
                              ? ((1U & (IData)(vlSelf->load_ext))
                                  ? 0U : vlSelf->read_data)
                              : ((1U & (IData)(vlSelf->load_ext))
                                  ? (((- (IData)((1U 
                                                  & ((IData)(load_extend__DOT__word_half) 
                                                     >> 0xfU)))) 
                                      << 0x10U) | (IData)(load_extend__DOT__word_half))
                                  : (((- (IData)((1U 
                                                  & ((IData)(load_extend__DOT__word_byte) 
                                                     >> 7U)))) 
                                      << 8U) | (IData)(load_extend__DOT__word_byte)))));
}

void Vdut___024root___eval(Vdut___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdut__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdut___024root___eval\n"); );
    // Body
    Vdut___024root___combo__TOP__0(vlSelf);
}

#ifdef VL_DEBUG
void Vdut___024root___eval_debug_assertions(Vdut___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdut__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdut___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->addr_offset & 0xfcU))) {
        Verilated::overWidthError("addr_offset");}
    if (VL_UNLIKELY((vlSelf->load_ext & 0xf8U))) {
        Verilated::overWidthError("load_ext");}
}
#endif  // VL_DEBUG
