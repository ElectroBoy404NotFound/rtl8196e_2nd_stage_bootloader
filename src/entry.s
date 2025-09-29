    .section .init
    .globl _entry

    .set noreorder
    .set mips1
    
_entry:
    la $sp, _stack_top
    move $fp, $sp

    li $t0, 0xb8002000
    li $t1, 0x4A000000
    sw $t1, 0($t0)
    nop

    jal cmain
    nop

    li $t0, 0xb8002000
    li $t1, 0x4C000000
    sw $t1, 0($t0)
    nop

hang:
    j hang
    nop
