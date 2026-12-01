#!/bin/bash

rm -rf obj_dir
rm -f *.vcd

SCRIPT_DIR=$(dirname "$(realpath "$0")")
cd $SCRIPT_DIR

bash assemble.sh reference/pdf.s

verilator   -Wall --trace \
            -cc ../rtl/riscv_pkg.sv \
                ../rtl/core_pkg.sv \
                ../rtl/fetch.sv \
                ../rtl/program_counter.sv \
                ../rtl/instr_mem.sv \
            --exe unit_tests/verify_fetch.cpp \
            --top-module fetch \
            -CFLAGS "-std=c++17" \
            -LDFLAGS "-lgtest -lgtest_main -lpthread" \

make -j -C obj_dir/ -f Vfetch.mk

./obj_dir/Vfetch