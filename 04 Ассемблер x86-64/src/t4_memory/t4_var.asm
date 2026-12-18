; t4_var.asm - индивидуальная функция задания 4, ВАРИАНТ 1.
;
; Прототип: size_t count_byte(const uint8_t* p, size_t n, uint8_t b)
; Что делает: количество байтов, равных b, среди первых n.
;
; Алгоритм (псевдокод):
;   count = 0
;   i = 0
;   пока i < n:            ; сравнение беззнаковое (size_t)!
;       если p[i] == b: count = count + 1
;       i = i + 1
;   вернуть count
;
; Распределение по регистрам:
;   R10 - указатель чтения (идёт по массиву)
;   R11 - счётчик оставшихся байтов n
;   ECX - значение b (с которым сравниваем)
;   EAX/RAX - накопленный ответ (count)

%include "abi.inc"

section .text
global count_byte

count_byte:
    mov  r10, ARG1          ; r10 = p (указатель на массив)
    mov  r11, ARG2          ; r11 = n (сколько байтов осталось просмотреть)
    movzx ecx, ARG3b        ; cl = b (искомый байт; movzx обнулил старшие биты)
    xor  eax, eax           ; count = 0
.loop:
    test r11, r11           ; просмотрели все n байтов?
    jz   .done              ; да - ответ уже в RAX
    cmp  cl, byte [r10]     ; текущий байт равен b? (cl это 8 бит, размер ясен)
    je   .found             ; равен - увеличиваем счётчик
.next:
    inc  r10                ; не равен - просто идём дальше
    dec  r11
    jmp  .loop
.found:
    inc  rax                ; count = count + 1
    jmp  .next
.done:
    ret                     ; size_t результат в RAX