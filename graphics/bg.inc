; BIT RUSH background: blue digital sky and dark platform.

draw_background:
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
    ; Sky
    mov word [rect_x], 0
    mov word [rect_y], 0
    mov word [rect_w], 320
    mov word [rect_h], 200
    mov byte [rect_color], 09h
    call draw_rect

    ; Blocky clouds
    mov word [rect_x], 24
    mov word [rect_y], 18
    mov word [rect_w], 70
    mov word [rect_h], 12
    mov byte [rect_color], 0Fh
    call draw_rect
    mov word [rect_x], 42
    mov word [rect_y], 30
    mov word [rect_w], 24
    mov word [rect_h], 10
    mov byte [rect_color], 0Fh
    call draw_rect
    mov word [rect_x], 205
    mov word [rect_y], 34
    mov word [rect_w], 82
    mov word [rect_h], 12
    mov byte [rect_color], 0Fh
    call draw_rect
    mov word [rect_x], 232
    mov word [rect_y], 22
    mov word [rect_w], 24
    mov word [rect_h], 12
    mov byte [rect_color], 0Fh
    call draw_rect

    ; Lava-like floor strip and dark stone base
    mov word [rect_x], 0
    mov word [rect_y], 174
    mov word [rect_w], 320
    mov word [rect_h], 18
    mov byte [rect_color], 06h
    call draw_rect
    mov word [rect_x], 0
    mov word [rect_y], 192
    mov word [rect_w], 320
    mov word [rect_h], 8
    mov byte [rect_color], 08h
    call draw_rect
    ret
