; Names:
; > Calvara, John Michael J.
; > Quijano, Andrei Gabriel A.
%include "io64.inc"

default rel
section .data
    kmh_per_ms dq 3.6 ; km/h divided by 3.6 = m/s
    
section .text
global compute_acceleration

compute_acceleration:
    ;(V_final - V_initial) / time
    mov ecx, ecx
    cmp rcx, 0
    jle done
    
    mov r9, 0
    mov r10, 0

car: 
    movsd xmm0, [rdx + r9*8] ; Vi
    movsd xmm1, [rdx + r9*16] ; Vf
    movsd xmm2, [rdx + r9*24] ; time
    
    divsd xmm0, [kmh_per_ms] ; Vi to m/s
    divsd xmm1, [kmh_per_ms] ; Vf to m/s
    subsd xmm1, xmm0 ; Vf - Vi
    divsd xmm1, xmm2 ; a = (Vf - Vi) / t
    
    cvtsd2si eax, xmm1 ; double -> int (roud to nearest)
    mov [r8 + r10*4], eax ; result
    
    add r9, 3 ; next row
    inc r10 ; next int
    loop car
    
done:
    ret