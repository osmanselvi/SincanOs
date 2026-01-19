; Defined in isr.c
[extern isr_handler]
[extern irq_handler]

; Common ISR code
isr_common_stub:
    pusha           ; Pushes edi,esi,ebp,esp,ebx,edx,ecx,eax
    mov ax, ds      ; Lower 16-bits of eax = ds.
    push eax        ; save the data segment descriptor
    mov ax, 0x10  ; kernel data segment descriptor
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    
    call isr_handler
    
    pop eax        ; reload the original data segment descriptor
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    popa           ; Pops edi,esi,ebp...
    add esp, 8     ; Cleans up the pushed error code and pushed ISR number
    iret           ; pops 5 things at once: CS, EIP, EFLAGS, SS, and ESP

; Common IRQ code
irq_common_stub:
    pusha
    mov ax, ds
    push eax
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    call irq_handler

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    popa
    add esp, 8
    iret

; Exceptions
global isr0
isr0:
    push byte 0
    push byte 0
    jmp isr_common_stub

global isr1
isr1:
    push byte 0
    push byte 1
    jmp isr_common_stub

global isr2
isr2:
    push byte 0
    push byte 2
    jmp isr_common_stub

global isr3
isr3:
    push byte 0
    push byte 3
    jmp isr_common_stub

global isr4
isr4:
    push byte 0
    push byte 4
    jmp isr_common_stub

global isr5
isr5:
    push byte 0
    push byte 5
    jmp isr_common_stub

global isr6
isr6:
    push byte 0
    push byte 6
    jmp isr_common_stub

global isr7
isr7:
    push byte 0
    push byte 7
    jmp isr_common_stub

global isr8
isr8:
    push byte 8
    jmp isr_common_stub

global isr9
isr9:
    push byte 0
    push byte 9
    jmp isr_common_stub

global isr10
isr10:
    push byte 10
    jmp isr_common_stub

global isr11
isr11:
    push byte 11
    jmp isr_common_stub

global isr12
isr12:
    push byte 12
    jmp isr_common_stub

global isr13
isr13:
    push byte 13
    jmp isr_common_stub

global isr14
isr14:
    push byte 14
    jmp isr_common_stub

global isr15
isr15:
    push byte 0
    push byte 15
    jmp isr_common_stub

global isr16
isr16:
    push byte 0
    push byte 16
    jmp isr_common_stub

global isr17
isr17:
    push byte 0
    push byte 17
    jmp isr_common_stub

global isr18
isr18:
    push byte 0
    push byte 18
    jmp isr_common_stub

global isr19
isr19:
    push byte 0
    push byte 19
    jmp isr_common_stub

global isr20
isr20:
    push byte 0
    push byte 20
    jmp isr_common_stub

global isr21
isr21:
    push byte 0
    push byte 21
    jmp isr_common_stub

global isr22
isr22:
    push byte 0
    push byte 22
    jmp isr_common_stub

global isr23
isr23:
    push byte 0
    push byte 23
    jmp isr_common_stub

global isr24
isr24:
    push byte 0
    push byte 24
    jmp isr_common_stub

global isr25
isr25:
    push byte 0
    push byte 25
    jmp isr_common_stub

global isr26
isr26:
    push byte 0
    push byte 26
    jmp isr_common_stub

global isr27
isr27:
    push byte 0
    push byte 27
    jmp isr_common_stub

global isr28
isr28:
    push byte 0
    push byte 28
    jmp isr_common_stub

global isr29
isr29:
    push byte 0
    push byte 29
    jmp isr_common_stub

global isr30
isr30:
    push byte 0
    push byte 30
    jmp isr_common_stub

global isr31
isr31:
    push byte 0
    push byte 31
    jmp isr_common_stub

; IRQ definitions
global irq0
irq0:
    push byte 0
    push byte 32
    jmp irq_common_stub

global irq1
irq1:
    push byte 1
    push byte 33
    jmp irq_common_stub

global irq2
irq2:
    push byte 2
    push byte 34
    jmp irq_common_stub

global irq3
irq3:
    push byte 3
    push byte 35
    jmp irq_common_stub

global irq4
irq4:
    push byte 4
    push byte 36
    jmp irq_common_stub

global irq5
irq5:
    push byte 5
    push byte 37
    jmp irq_common_stub

global irq6
irq6:
    push byte 6
    push byte 38
    jmp irq_common_stub

global irq7
irq7:
    push byte 7
    push byte 39
    jmp irq_common_stub

global irq8
irq8:
    push byte 8
    push byte 40
    jmp irq_common_stub

global irq9
irq9:
    push byte 9
    push byte 41
    jmp irq_common_stub

global irq10
irq10:
    push byte 10
    push byte 42
    jmp irq_common_stub

global irq11
irq11:
    push byte 11
    push byte 43
    jmp irq_common_stub

global irq12
irq12:
    push byte 12
    push byte 44
    jmp irq_common_stub

global irq13
irq13:
    push byte 13
    push byte 45
    jmp irq_common_stub

global irq14
irq14:
    push byte 14
    push byte 46
    jmp irq_common_stub

global irq15
irq15:
    push byte 15
    push byte 47
    jmp irq_common_stub
