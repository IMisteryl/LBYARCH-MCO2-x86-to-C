; Names:
; > Calvara, John Michael J.
; > Quijano, Andrei Gabriel A.

section .data
    kmh_per_ms dq 3.6 ; km/h divided by 3.6 = m/s
    
section .text
bits 64
default rel
global compute_acceleration

compute_acceleration:
    mov ecx, ecx
    cmp rcx, 0
    jle done
    
    mov r9, 0
    mov r10, 0

car: 
    movsd xmm0, [rdx] ; Vi
    movsd xmm1, [rdx + 8] ; Vf
    movsd xmm2, [rdx + 16] ; time
    
    divsd xmm0, [kmh_per_ms] ; Vi to m/s
    divsd xmm1, [kmh_per_ms] ; Vf to m/s
    subsd xmm1, xmm0 ; Vf - Vi
    divsd xmm1, xmm2 ; a = (Vf - Vi) / t
    
    cvtsd2si eax, xmm1 ; double -> int (roud to nearest)
    mov [r8], eax ; result
    
    add r9, 24 ; next row
    add r8, 4 ; next int
    loop car
    
done:
    ret