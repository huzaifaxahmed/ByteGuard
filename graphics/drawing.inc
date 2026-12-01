; Rectangle drawing routine for VGA Mode 13h.
; Shared parameters: rect_x, rect_y, rect_w, rect_h, rect_color.
; draw_offset_x/y translate existing sprite artwork to dynamic positions.

draw_rect:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
    push es

    ; Apply the current object's translation.
    mov ax, [draw_offset_x]
    add [rect_x], ax
    mov ax, [draw_offset_y]
    add [rect_y], ax

    ; Skip rectangles whose top-left corner is outside the screen.
    cmp word [rect_x], 320
    jae .done
    cmp word [rect_y], 200
    jae .done

    ; Clip width at the right edge.
    mov ax, [rect_x]
    add ax, [rect_w]
    cmp ax, 320
    jbe .width_ok
    mov ax, 320
    sub ax, [rect_x]
    mov [rect_w], ax
.width_ok:
    ; Clip height at the bottom edge.
    mov ax, [rect_y]
    add ax, [rect_h]
    cmp ax, 200
    jbe .height_ok
    mov ax, 200
    sub ax, [rect_y]
    mov [rect_h], ax
.height_ok:
    cld
    mov ax, [draw_segment]
    mov es, ax
    mov bp, [rect_y]
.row:
    mov ax, bp
    mov bx, 320
    mul bx
    add ax, [rect_x]
    mov di, ax
    mov cx, [rect_w]
    mov al, [rect_color]
    rep stosb
    inc bp
    mov ax, bp
    sub ax, [rect_y]
    cmp ax, [rect_h]
    jb .row

.done:
    pop es
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; Shared rectangle parameters and sprite translation.
rect_x          dw 0
rect_y          dw 0
rect_w          dw 0
rect_h          dw 0
rect_color      db 0
draw_offset_x   dw 0
draw_offset_y   dw 0
draw_segment    dw 0A000h
