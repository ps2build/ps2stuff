/*	  Copyright (C) 2000,2001,2002  Sony Computer Entertainment America

       	  This file is subject to the terms and conditions of the GNU Lesser
	  General Public License Version 2.1. See the file "COPYING" in the
	  main directory of this archive for more details.                             */

#include "ps2s/core.h"

namespace Core {

const char* ev0_Name[COP0_NUM_PERF_EVENTS] = {
    "PRFEVT_0_NOTHING",
    "PRFEVT_0_PROCESSOR_CYCLE",
    "PRFEVT_0_SINGLE_INST_ISSUE",
    "PRFEVT_0_BRANCH_ISSUED",
    "PRFEVT_0_BTAC_MISS",
    "PRFEVT_0_TLB_MISS",
    "PRFEVT_0_ICACHE_MISS",
    "PRFEVT_0_DTLB_ACCESSED",
    "PRFEVT_0_NON_BLOCK_LOAD",
    "PRFEVT_0_WBB_SINGLE_REQUEST",
    "PRFEVT_0_WBB_BURST_REQUEST",
    "PRFEVT_0_CPU_ADDRESS_BUS_BUSY(BUS_CLOCKS)",
    "PRFEVT_0_INSTRUCTION_COMPLETED",
    "PRFEVT_0_NON_BDS_INSTRUCTION_COMPLETED",
    "PRFEVT_0_COP2_INSTRUCTION_COMPLETED",
    "PRFEVT_0_LOAD_COMPLETED",
    "PRFEVT_0_NO_EVENT"
};

const char* ev1_Name[COP0_NUM_PERF_EVENTS] = {
    "PRFEVT_1_LOW_ORDER_BRANCH_ISSUES",
    "PRFEVT_1_PROCESSOR_CYCLE",
    "PRFEVT_1_DUAL_INSTRUCTION_ISSUE",
    "PRFEVT_1_BRANCH_MISPREDICTED",
    "PRFEVT_1_TLB_MISS",
    "PRFEVT_1_DTLB_MISS",
    "PRFEVT_1_DCACHE_MISS",
    "PRFEVT_1_WBB_SINGLE_REQUEST_UNAVAILABLE",
    "PRFEVT_1_WBB_BURST_REQUEST_UNAVAILABLE",
    "PRFEVT_1_WBB_BURST_REQUEST_ALMOST_FULL",
    "PRFEVT_1_WBB_BURST_REQUEST_FULL",
    "PRFEVT_1_CPU_DATA_BUS_BUSY(BUS_CLOCKS)   ",
    "PRFEVT_1_INSTRUCTION_COMPLETED",
    "PRFEVT_1_NON_BDS_INSTRUCTION_COMPLETED",
    "PRFEVT_1_COP1_INSTRUCTION_COMPLETED",
    "PRFEVT_1_STORE_COMPLETED",
    "PRFEVT_1_NO_EVENT"
};

void SetupPerfCounters(uint32_t evt_0, uint32_t evt_1)
{
    // PCCR: CTE (bit 31), EVENT1 (bits 19:15), U1 (bit 14),
    // EVENT0 (bits 9:5), U0 (bit 4).
    register uint32_t pccr asm("$8") = 0x80000000u
        | ((evt_1 & 31) << 15) | (1u << 14)
        | ((evt_0 & 31) << 5) | (1u << 4);

    // The LLVM assembler does not know MTPS and MTPC. The words are the
    // encodings, and MTPS reads PCCR from $8.
    asm __volatile__(
        ".set	noreorder				\n"
        ".word	0x4080c800	# mtps $zero, 0	\n"
        "sync.p					\n"
        ".word	0x4080c801	# mtpc $zero, 0	\n"
        ".word	0x4080c803	# mtpc $zero, 1	\n"
        "sync.p					\n"
        ".word	0x4088c800	# mtps $8, 0	\n"
        "sync.p					\n"
        ".set	reorder					\n"
        : // no output
        : "r"(pccr));
}

}; // end core
