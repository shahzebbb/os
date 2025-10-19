global gdt_flush

gdt_flush:
    MOV eax, [esp + 4]    ; Load the address of the GDT pointer
    LGDT [eax]            ; Load the GDT
    
    MOV eax, 0x10
    MOV ds, ax
    MOV es, ax
    MOV fs, ax
    MOV gs, ax
    MOV ss, ax
    JMP 0x08:.flush_done
.flush_done:
    RET
