// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vdut.h for the primary calling header

#include "verilated.h"

#include "Vdut___024root.h"

VL_INLINE_OPT void Vdut___024root___combo__TOP__0(Vdut___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vdut__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vdut___024root___combo__TOP__0\n"); );
    // Body
    vlSelf->imm_ext = ((4U & (IData)(vlSelf->imm_src))
                        ? ((2U & (IData)(vlSelf->imm_src))
                            ? (((- (IData)((1U & (vlSelf->imm_input 
                                                  >> 0x18U)))) 
                                << 0xcU) | (0xfffU 
                                            & (vlSelf->imm_input 
                                               >> 0xdU)))
                            : ((1U & (IData)(vlSelf->imm_src))
                                ? (((- (IData)((1U 
                                                & (vlSelf->imm_input 
                                                   >> 0x18U)))) 
                                    << 0xcU) | (0xfffU 
                                                & (vlSelf->imm_input 
                                                   >> 0xdU)))
                                : (((- (IData)((1U 
                                                & (vlSelf->imm_input 
                                                   >> 0x18U)))) 
                                    << 0x15U) | ((0x100000U 
                                                  & (vlSelf->imm_input 
                                                     >> 4U)) 
                                                 | ((0xff000U 
                                                     & (vlSelf->imm_input 
                                                        << 7U)) 
                                                    | ((0x800U 
                                                        & (vlSelf->imm_input 
                                                           >> 2U)) 
                                                       | (0x7feU 
                                                          & (vlSelf->imm_input 
                                                             >> 0xdU))))))))
                        : ((2U & (IData)(vlSelf->imm_src))
                            ? ((1U & (IData)(vlSelf->imm_src))
                                ? (0xfffff000U & (vlSelf->imm_input 
                                                  << 7U))
                                : (((- (IData)((1U 
                                                & (vlSelf->imm_input 
                                                   >> 0x18U)))) 
                                    << 0xdU) | ((0x1000U 
                                                 & (vlSelf->imm_input 
                                                    >> 0xcU)) 
                                                | ((0x800U 
                                                    & (vlSelf->imm_input 
                                                       << 0xbU)) 
                                                   | ((0x7e0U 
                                                       & (vlSelf->imm_input 
                                                          >> 0xdU)) 
                                                      | (0x1eU 
                                                         & vlSelf->imm_input))))))
                            : ((1U & (IData)(vlSelf->imm_src))
                                ? (((- (IData)((1U 
                                                & (vlSelf->imm_input 
                                                   >> 0x18U)))) 
                                    << 0xcU) | ((0xfe0U 
                                                 & (vlSelf->imm_input 
                                                    >> 0xdU)) 
                                                | (0x1fU 
                                                   & vlSelf->imm_input)))
                                : (((- (IData)((1U 
                                                & (vlSelf->imm_input 
                                                   >> 0x18U)))) 
                                    << 0xcU) | (0xfffU 
                                                & (vlSelf->imm_input 
                                                   >> 0xdU))))));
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
    if (VL_UNLIKELY((vlSelf->imm_src & 0xf8U))) {
        Verilated::overWidthError("imm_src");}
    if (VL_UNLIKELY((vlSelf->imm_input & 0xfe000000U))) {
        Verilated::overWidthError("imm_input");}
}
#endif  // VL_DEBUG
