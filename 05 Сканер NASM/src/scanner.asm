default rel
global find_sig, scan_file, scan_dir, count_sig
extern report_result
SYS_READ        equ 0
SYS_OPEN        equ 2
SYS_CLOSE       equ 3
SYS_GETDENTS64  equ 217
O_RDONLY        equ 0
O_DIRECTORY     equ 0x10000
D_RECLEN        equ 16
D_TYPE          equ 18
D_NAME          equ 19
DT_REG          equ 8
BUF_SIZE        equ 4*1024*1024
DIR_BUF_SIZE    equ 32768
PATH_BUF_SIZE   equ 4096
section .bss
    alignb 16
file_buf:   resb BUF_SIZE
dir_buf:    resb DIR_BUF_SIZE
path_buf:   resb PATH_BUF_SIZE
prefix_len: resq 1
section .text

; rdi и rsi задают буфер, rdx и rcx задают образец.
find_sig:
    test rcx, rcx
    jz   .not_found
    cmp  rsi, rcx
    jb   .not_found
    mov  r8, rsi
    sub  r8, rcx
    xor  r9, r9
.outer:
    cmp  r9, r8
    ja   .not_found
    lea  r11, [rdi + r9]
    xor  r10, r10
.inner:
    mov  al, [r11 + r10]
    cmp  al, [rdx + r10]
    jne  .next
    inc  r10
    cmp  r10, rcx
    jb   .inner
    mov  rax, r9
    ret
.next:
    inc  r9
    jmp  .outer
.not_found:
    mov  rax, -1
    ret

scan_file:
    xor eax, eax
    jmp read_file
count_sig:
    mov eax, 1
read_file:
    push rbx
    push r12
    push r13
    push r14
    sub  rsp, 8
    mov  [rsp], rax     ; 0 — первое смещение, 1 — число совпадений
    mov  r12, rsi
    mov  r13, rdx
    mov  eax, SYS_OPEN
    mov  esi, O_RDONLY
    xor  edx, edx
    syscall
    test rax, rax
    js   .error
    mov  rbx, rax
    xor  r14, r14
.read_loop:
    mov  rdx, BUF_SIZE
    sub  rdx, r14
    jz   .read_done
    xor  eax, eax
    mov  rdi, rbx
    lea  rsi, [file_buf]
    add  rsi, r14
    syscall
    test rax, rax
    js   .error_close
    jz   .read_done
    add  r14, rax
    jmp  .read_loop
.read_done:
    mov  eax, SYS_CLOSE
    mov  rdi, rbx
    syscall
    lea  rdi, [file_buf]
    mov  rsi, r14
    mov  rdx, r12
    mov  rcx, r13
    cmp  qword [rsp], 0
    jne  .count
    call find_sig
    jmp  .exit
.count:
    xor  ebx, ebx
.again:
    call find_sig
    test rax, rax
    js   .total
    inc  rbx
    inc  rax
    add  rdi, rax
    sub  rsi, rax
    jmp  .again
.total:
    mov  rax, rbx
    jmp  .exit
.error_close:
    mov  eax, SYS_CLOSE
    mov  rdi, rbx
    syscall
.error:
    mov  rax, -2
.exit:
    add  rsp, 8
    pop  r14
    pop  r13
    pop  r12
    pop  rbx
    ret

; Один уровень каталога. Подкаталоги пропускаются.
scan_dir:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    sub  rsp, 8
    mov  r12, rsi
    mov  r13, rdx
    xor  r15, r15
    lea  r8, [path_buf]
    xor  ecx, ecx
.copy_dir:
    mov  al, [rdi + rcx]
    mov  [r8 + rcx], al
    test al, al
    jz   .copy_dir_done
    inc  rcx
    cmp  rcx, PATH_BUF_SIZE - 256
    jb   .copy_dir
    jmp  .fail
.copy_dir_done:
    test rcx, rcx
    jz   .add_slash
    cmp  byte [r8 + rcx - 1], '/'
    je   .slash_ok
.add_slash:
    mov  byte [r8 + rcx], '/'
    inc  rcx
.slash_ok:
    mov  [prefix_len], rcx
    mov  eax, SYS_OPEN
    mov  esi, O_RDONLY | O_DIRECTORY
    xor  edx, edx
    syscall
    test rax, rax
    js   .fail
    mov  rbx, rax
.read_dir:
    mov  eax, SYS_GETDENTS64
    mov  rdi, rbx
    lea  rsi, [dir_buf]
    mov  edx, DIR_BUF_SIZE
    syscall
    test rax, rax
    js   .fail_close
    jz   .done
    mov  rbp, rax
    xor  r14, r14
.next_entry:
    cmp  r14, rbp
    jae  .read_dir
    lea  r8, [dir_buf]
    add  r8, r14
    cmp  byte [r8 + D_TYPE], DT_REG
    jne  .advance
    lea  rsi, [r8 + D_NAME]
    lea  rdi, [path_buf]
    add  rdi, [prefix_len]
.copy_name:
    mov  al, [rsi]
    mov  [rdi], al
    inc  rsi
    inc  rdi
    test al, al
    jnz  .copy_name
    lea  rdi, [path_buf]
    mov  rsi, r12
    mov  rdx, r13
    call scan_file
    mov  [rsp], rax
    test rax, rax
    js   .report
    inc  r15
.report:
    lea  rdi, [path_buf]
    mov  rsi, [rsp]
    call report_result wrt ..plt
.advance:
    lea  r8, [dir_buf]
    movzx eax, word [r8 + r14 + D_RECLEN]
    add  r14, rax
    jmp  .next_entry
.done:
    mov  eax, SYS_CLOSE
    mov  rdi, rbx
    syscall
    mov  rax, r15
    jmp  .exit
.fail_close:
    mov  eax, SYS_CLOSE
    mov  rdi, rbx
    syscall
.fail:
    mov  rax, -1
.exit:
    add  rsp, 8
    pop  r15
    pop  r14
    pop  r13
    pop  r12
    pop  rbp
    pop  rbx
    ret
section .note.GNU-stack noalloc noexec nowrite progbits
