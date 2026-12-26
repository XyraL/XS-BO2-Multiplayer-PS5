/* The four compiled menu scripts, built into the payload. */
    .section .rodata.builtin_scripts, "a"
    .macro script name, file
    .p2align 4
    .globl \name, \name\()_end
\name:
    .incbin "\file"
\name\()_end:
    .endm
    script script_rank, "rank.gscbin"
    script script_ambientpackage, "ambientpackage.gscbin"
    script script_development_dvars, "development_dvars.gscbin"
    script script_sticky_grenade, "sticky_grenade.gscbin"
