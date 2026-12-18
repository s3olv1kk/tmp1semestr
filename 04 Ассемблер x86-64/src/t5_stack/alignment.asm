; Опыт Windows x64. Единственная вызываемая подпрограмма читает RSP.
; По аргументу 0 соблюдаем соглашение, по 1 смещаем стек на 8 байт.
section .text
global probe_alignment
probe_alignment:
    test ecx,ecx
    jnz .shift
    sub rsp,40               ; резерв 32 и 8 для выравнивания
    call .read
    add rsp,40
    ret
.shift:
    sub rsp,32               ; только резерв, в этом опыте RSP % 16 = 8
    call .read
    add rsp,32
    ret
.read:
    lea rax,[rsp+8]          ; RSP вызывающей стороны до записи адреса возврата
    and eax,15               ; младшие четыре бита дают остаток от деления на 16
    ret
