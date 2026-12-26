/*
 * DB_FindXAssetHeader hook for multiplayer, copied into an executable
 * allocation in the game. It can replace several scripts.
 *
 * PS5 executable pages are execute-only: this code must never read from its
 * own allocation. Its two addresses are imm64 operands filled in by the
 * payload, and the script list lives in a separate read/write allocation.
 *
 * The list is pairs of 8-byte pointers, <script name>, <script tree>, ending
 * with a zero name. Names in the list are lower case with '/'.
 *
 * Only caller-saved registers that carry no arguments are touched (rax,
 * r8-r11), so the original call continues with edi/rsi/edx/ecx intact.
 */
    .intel_syntax noprefix
    .section .rodata.xs_hook, "a"
    .p2align 4
    .globl xs_hook_begin, xs_hook_list_imm, xs_hook_ret_imm, xs_hook_end

xs_hook_begin:
    cmp     edi, 0x31               /* scriptparsetree; 3 bytes, see hook_can_run */
    jne     .Lorig
    .byte   0x49, 0xbb              /* movabs r11, <script list> */
xs_hook_list_imm:
    .quad   0
.Lentry:
    mov     r10, qword ptr [r11]
    test    r10, r10
    je      .Lorig
    xor     eax, eax
.Lloop:
    movzx   r8d, byte ptr [rsi + rax]
    movzx   r9d, byte ptr [r10 + rax]
    sub     r8d, 0x41
    cmp     r8d, 25
    ja      .Lnot_upper
    add     r8d, 0x20
.Lnot_upper:
    add     r8d, 0x41
    cmp     r8d, 0x5c
    jne     .Lcompare
    mov     r8d, 0x2f
.Lcompare:
    cmp     r8d, r9d
    jne     .Lskip
    test    r9d, r9d
    je      .Lmatch
    inc     rax
    jmp     .Lloop
.Lskip:
    add     r11, 16
    jmp     .Lentry
.Lmatch:
    mov     rax, qword ptr [r11 + 8]
    ret
.Lorig:
    /* DB_FindXAssetHeader's first 20 bytes:
       push rbp; mov rbp,rsp; push r15..r12; push rbx; sub rsp,0xb8 */
    .byte   0x55, 0x48, 0x89, 0xe5, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55
    .byte   0x41, 0x54, 0x53, 0x48, 0x81, 0xec, 0xb8, 0x00, 0x00, 0x00
    .byte   0x48, 0xb8              /* movabs rax, <DB_FindXAssetHeader + 20> */
xs_hook_ret_imm:
    .quad   0
    jmp     rax
xs_hook_end:
