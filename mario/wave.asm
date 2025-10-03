section .text
global generate_wave

generate_wave:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    push r14
    push r15

    ; rdi = buffer (int16_t*)
    ; esi = frames (int)
    ; edx = frequency (int)

    ; Check if frequency is 0 or frames is 0
    test edx, edx
    jz .zero_freq
    test esi, esi
    jle .done

    ; Save frequency and frames
    mov r8d, edx            ; r8d = frequency
    mov r9d, esi            ; r9d = frames
    
    ; Calculate halfPeriod = SAMPLE_RATE / (2 * frequency)
    mov eax, 44100
    xor edx, edx
    shl r8d, 1              ; frequency * 2
    jz .zero_freq           ; Overflow check
    div r8d                 ; eax = halfPeriod
    
    mov r12d, eax           ; r12d = halfPeriod
    mov r13d, eax           ; r13d = counter
    mov r14w, 30000         ; r14w = AMPLITUDE
    xor r15d, r15d          ; r15d = loop counter (i)

.loop:
    cmp r15d, r9d
    jge .done

    mov [rdi + r15*2], r14w
    dec r13d
    test r13d, r13d
    jg .continue

    neg r14w
    mov r13d, r12d

.continue:
    inc r15d
    jmp .loop

.zero_freq:
    xor r15d, r15d
    xor eax, eax
.zero_loop:
    cmp r15d, esi
    jge .done
    mov [rdi + r15*2], ax
    inc r15d
    jmp .zero_loop

.done:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret