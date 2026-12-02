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
    test ecx, ecx
    jle done
    mov ecx, ecx

car: 
    movsd xmm0, [rdx]      ; Vi
    movsd xmm1, [rdx + 8]  ; Vf
    movsd xmm2, [rdx + 16] ; time
    
    subsd xmm1, xmm0         ; Vf - Vi
    divsd xmm1, [kmh_per_ms] ; Vf to m/s
    divsd xmm1, xmm2         ; a = (Vf - Vi) / t
    
    cvtsd2si eax, xmm1 ; double -> int (roud to nearest)
    mov [r8], eax      ; result
    
    add rdx, 24 ; next row
    add r8, 4   ; next int
    dec rcx
    jnz car
    
done:
    ret