; BIOS teletype text in graphics mode. Coordinates are text cells (8x8).
; Inputs: DH=row, DL=column, SI=address of zero-terminated string, BL=color.
print_string:
    push ax
    push bx
    push cx
    push dx
    push si
    mov ah, 02h
    xor bh, bh
    int 10h                  ; set cursor position
.next_char:
    lodsb
    test al, al
    jz .done
    mov ah, 0Eh
    xor bh, bh
    int 10h                  ; BIOS teletype output
    jmp .next_char
.done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
; Same inputs as print_string (DH=row, DL=column, SI=string, BL=colour),
; but draws the characters into the buffer in [draw_segment] using the
; BIOS 8x8 ROM font, so gameplay HUD text is part of the buffered frame.
; Only the character pixels are drawn (transparent background).
print_string_buffered:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es
    cld
    mov ax, [draw_segment]
    mov es, ax

    ; DI = row*8*320 + column*8
    xor ch, ch
    mov cl, dl
    mov al, dh
    xor ah, ah
    mov dx, 2560
    mul dx
    shl cx, 1
    shl cx, 1
    shl cx, 1
    add ax, cx
    mov di, ax

.next_char:
    lodsb
    test al, al
    jz .done
    push si
    push di
    push ds
    xor ah, ah                  ; SI = font + char*8
    shl ax, 1
    shl ax, 1
    shl ax, 1
    mov si, [rom_font_off]
    add si, ax
    mov ds, [rom_font_seg]
    mov dh, 8
.font_row:
    lodsb
    mov ah, al
    mov cx, 8
.font_bit:
    shl ah, 1
    jnc .blank
    mov [es:di], bl
.blank:
    inc di
    loop .font_bit
    add di, 312
    dec dh
    jnz .font_row
    pop ds
    pop di
    pop si
    add di, 8
    jmp .next_char

.done:
    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; Gets the address of the BIOS 8x8 font (INT 10h AX=1130h BH=03h).
init_rom_font:
    push ax
    push bx
    push cx
    push dx
    push bp
    push es
    mov ax, 1130h
    mov bh, 03h
    int 10h
    mov [rom_font_off], bp
    mov [rom_font_seg], es
    pop es
    pop bp
    pop dx
    pop cx
    pop bx
    pop ax
    ret

rom_font_off dw 0
rom_font_seg dw 0
