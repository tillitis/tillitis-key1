// SPDX-FileCopyrightText: 2026 Tillitis AB <tillitis.se>
// SPDX-License-Identifier: BSD-2-Clause

// Non-returning application handoff.
// Before calling app_handoff(), the firmware is responsible for writing the
// app's starting address to TK1_MMIO_TK1_APP_ADDR.
//
// - Enables syscalls
// - Clears firmware's stack in FW_RAM (not .BSS, resetinfo or .data)
// - Jumps to the app's starting address stored in TK1_MMIO_TK1_APP_ADDR.
// - Hardware is responsible for switching to app mode

    .section ".text"
    .globl app_handoff
    .type app_handoff, @function

app_handoff:
    call syscall_enable

    la a0, _sstackfw
    la a1, _estackfw
clear_stack:
    sw zero, 0(a0)
    addi a0, a0, 4
    blt a0, a1, clear_stack

    // Get address at TK1_MMIO_TK1_APP_ADDR (0xff000030)
    lui a0, 0xff000
    lw a0, 0x030(a0)
    // Jump to it
    jalr zero, 0(a0)
