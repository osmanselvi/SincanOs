MBALIGN  equ  1 << 0            ; Sayfa sınırlarına hizala
MEMINFO  equ  1 << 1            ; Bellek haritasını sağla
FLAGS    equ  MBALIGN | MEMINFO ; Multiboot bayrakları
MAGIC    equ  0x1BADB002        ; Bootloader'ın bloğu bulması için sihirli sayı
CHECKSUM equ -(MAGIC + FLAGS)   ; Checksum

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .bss
align 16
stack_bottom:
resb 16384 ; 16 KB yığın (stack) alanı
stack_top:

section .text
global _start:function (_start.end - _start)
_start:
    mov esp, stack_top  ; Yığın işaretçisini (Stack Pointer) ayarla

    extern kernel_main
    call kernel_main    ; C kernel fonksiyonunu çağır

    cli
.hang:
    hlt
    jmp .hang
.end:
