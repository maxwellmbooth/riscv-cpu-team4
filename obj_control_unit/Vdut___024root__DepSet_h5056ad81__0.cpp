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
    vlSelf->imm_src = 7U;
    vlSelf->alu_src = 0U;
    vlSelf->alu_control = 0U;
    vlSelf->reg_write = 0U;
    vlSelf->mem_write = 0U;
    vlSelf->result_src = 0U;
    vlSelf->alu_src_a = 0U;
    vlSelf->load_ext = 2U;
    if ((1U & (~ (vlSelf->ins_input >> 6U)))) {
        if ((0x20U & vlSelf->ins_input)) {
            if ((1U & (~ (vlSelf->ins_input >> 4U)))) {
                if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                    if ((1U & (~ (vlSelf->ins_input 
                                  >> 2U)))) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                if ((0U == (7U & (vlSelf->ins_input 
                                                  >> 0xcU)))) {
                                    vlSelf->mem_write = 1U;
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((1U & (~ (vlSelf->ins_input >> 5U)))) {
            if ((0x10U & vlSelf->ins_input)) {
                if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                    if ((4U & vlSelf->ins_input)) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                vlSelf->alu_src_a = 1U;
                            }
                        }
                    }
                }
            }
            if ((1U & (~ (vlSelf->ins_input >> 4U)))) {
                if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                    if ((1U & (~ (vlSelf->ins_input 
                                  >> 2U)))) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                if ((0x4000U & vlSelf->ins_input)) {
                                    if ((1U & (~ (vlSelf->ins_input 
                                                  >> 0xdU)))) {
                                        vlSelf->load_ext 
                                            = ((0x1000U 
                                                & vlSelf->ins_input)
                                                ? 5U
                                                : 4U);
                                    }
                                } else if ((0x2000U 
                                            & vlSelf->ins_input)) {
                                    if ((1U & (~ (vlSelf->ins_input 
                                                  >> 0xcU)))) {
                                        vlSelf->load_ext = 2U;
                                    }
                                } else {
                                    vlSelf->load_ext 
                                        = ((0x1000U 
                                            & vlSelf->ins_input)
                                            ? 1U : 0U);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->pc_src = 0U;
    if ((0x40U & vlSelf->ins_input)) {
        if ((0x20U & vlSelf->ins_input)) {
            if ((1U & (~ (vlSelf->ins_input >> 4U)))) {
                if ((8U & vlSelf->ins_input)) {
                    if ((4U & vlSelf->ins_input)) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                vlSelf->imm_src = 4U;
                                vlSelf->reg_write = 1U;
                                vlSelf->result_src = 2U;
                                vlSelf->pc_src = 1U;
                            }
                        }
                    }
                } else if ((4U & vlSelf->ins_input)) {
                    if ((2U & vlSelf->ins_input)) {
                        if ((1U & vlSelf->ins_input)) {
                            if ((0U == (7U & (vlSelf->ins_input 
                                              >> 0xcU)))) {
                                vlSelf->imm_src = 0U;
                                vlSelf->reg_write = 1U;
                                vlSelf->result_src = 2U;
                                vlSelf->pc_src = 2U;
                            }
                        }
                    }
                } else if ((2U & vlSelf->ins_input)) {
                    if ((1U & vlSelf->ins_input)) {
                        if ((1U == (7U & (vlSelf->ins_input 
                                          >> 0xcU)))) {
                            vlSelf->imm_src = 2U;
                            if ((1U & (~ (IData)(vlSelf->zero)))) {
                                vlSelf->pc_src = 1U;
                            }
                        }
                    }
                }
                if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                    if ((4U & vlSelf->ins_input)) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                if ((0U == (7U & (vlSelf->ins_input 
                                                  >> 0xcU)))) {
                                    vlSelf->alu_src = 1U;
                                }
                            }
                        }
                    }
                    if ((1U & (~ (vlSelf->ins_input 
                                  >> 2U)))) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                if ((1U == (7U & (vlSelf->ins_input 
                                                  >> 0xcU)))) {
                                    vlSelf->alu_control = 1U;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if ((0x20U & vlSelf->ins_input)) {
            if ((0x10U & vlSelf->ins_input)) {
                if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                    if ((4U & vlSelf->ins_input)) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                vlSelf->imm_src = 3U;
                                vlSelf->alu_src = 1U;
                                vlSelf->alu_control = 7U;
                                vlSelf->reg_write = 1U;
                            }
                        }
                    } else if ((2U & vlSelf->ins_input)) {
                        if ((1U & vlSelf->ins_input)) {
                            if ((IData)((0U == (0xfe007000U 
                                                & vlSelf->ins_input)))) {
                                vlSelf->reg_write = 1U;
                            }
                        }
                    }
                }
            } else if ((1U & (~ (vlSelf->ins_input 
                                 >> 3U)))) {
                if ((1U & (~ (vlSelf->ins_input >> 2U)))) {
                    if ((2U & vlSelf->ins_input)) {
                        if ((1U & vlSelf->ins_input)) {
                            if ((0U == (7U & (vlSelf->ins_input 
                                              >> 0xcU)))) {
                                vlSelf->imm_src = 1U;
                                vlSelf->alu_src = 1U;
                            }
                        }
                    }
                }
            }
        } else if ((0x10U & vlSelf->ins_input)) {
            if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                if ((4U & vlSelf->ins_input)) {
                    if ((2U & vlSelf->ins_input)) {
                        if ((1U & vlSelf->ins_input)) {
                            vlSelf->imm_src = 3U;
                            vlSelf->alu_src = 1U;
                        }
                    }
                } else if ((2U & vlSelf->ins_input)) {
                    if ((1U & vlSelf->ins_input)) {
                        if ((0U == (7U & (vlSelf->ins_input 
                                          >> 0xcU)))) {
                            vlSelf->imm_src = 0U;
                            vlSelf->alu_src = 1U;
                        }
                    }
                }
                if ((1U & (~ (vlSelf->ins_input >> 2U)))) {
                    if ((2U & vlSelf->ins_input)) {
                        if ((1U & vlSelf->ins_input)) {
                            if ((0U == (7U & (vlSelf->ins_input 
                                              >> 0xcU)))) {
                                vlSelf->reg_write = 1U;
                            }
                        }
                    }
                }
            }
        } else if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
            if ((1U & (~ (vlSelf->ins_input >> 2U)))) {
                if ((2U & vlSelf->ins_input)) {
                    if ((1U & vlSelf->ins_input)) {
                        if ((0x4000U & vlSelf->ins_input)) {
                            if ((1U & (~ (vlSelf->ins_input 
                                          >> 0xdU)))) {
                                vlSelf->imm_src = 0U;
                                vlSelf->alu_src = 1U;
                                vlSelf->reg_write = 1U;
                            }
                        } else if ((0x2000U & vlSelf->ins_input)) {
                            if ((1U & (~ (vlSelf->ins_input 
                                          >> 0xcU)))) {
                                vlSelf->imm_src = 0U;
                                vlSelf->alu_src = 1U;
                                vlSelf->reg_write = 1U;
                            }
                        } else {
                            vlSelf->imm_src = 0U;
                            vlSelf->alu_src = 1U;
                            vlSelf->reg_write = 1U;
                        }
                    }
                }
            }
        }
        if ((1U & (~ (vlSelf->ins_input >> 5U)))) {
            if ((1U & (~ (vlSelf->ins_input >> 4U)))) {
                if ((1U & (~ (vlSelf->ins_input >> 3U)))) {
                    if ((1U & (~ (vlSelf->ins_input 
                                  >> 2U)))) {
                        if ((2U & vlSelf->ins_input)) {
                            if ((1U & vlSelf->ins_input)) {
                                if ((0x4000U & vlSelf->ins_input)) {
                                    if ((1U & (~ (vlSelf->ins_input 
                                                  >> 0xdU)))) {
                                        vlSelf->result_src = 1U;
                                    }
                                } else if ((0x2000U 
                                            & vlSelf->ins_input)) {
                                    if ((1U & (~ (vlSelf->ins_input 
                                                  >> 0xcU)))) {
                                        vlSelf->result_src = 1U;
                                    }
                                } else {
                                    vlSelf->result_src = 1U;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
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
    if (VL_UNLIKELY((vlSelf->zero & 0xfeU))) {
        Verilated::overWidthError("zero");}
}
#endif  // VL_DEBUG
