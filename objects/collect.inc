; Player-controlled collector: traditional pixel-art firewall shield.
; Broad shoulders and straighter upper sides, tapering only near the bottom.
; Uses draw_rect and the existing shared rectangle variables.

draw_collecting_object:
    ; Outer cyan shield: chamfered top corners, broad body, pointed base
    mov word [rect_x], 150
    mov word [rect_y], 145
    mov word [rect_w], 20
    mov word [rect_h], 4
    mov byte [rect_color], 0Bh
    call draw_rect

    mov word [rect_x], 145
    mov word [rect_y], 149
    mov word [rect_w], 30
    mov word [rect_h], 7
    mov byte [rect_color], 0Bh
    call draw_rect

    mov word [rect_x], 145
    mov word [rect_y], 156
    mov word [rect_w], 30
    mov word [rect_h], 6
    mov byte [rect_color], 0Bh
    call draw_rect

    mov word [rect_x], 148
    mov word [rect_y], 162
    mov word [rect_w], 24
    mov word [rect_h], 5
    mov byte [rect_color], 0Bh
    call draw_rect

    mov word [rect_x], 152
    mov word [rect_y], 167
    mov word [rect_w], 16
    mov word [rect_h], 4
    mov byte [rect_color], 0Bh
    call draw_rect

    mov word [rect_x], 157
    mov word [rect_y], 171
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 0Bh
    call draw_rect

    ; Dark-blue inset, echoing the broad shield silhouette
    mov word [rect_x], 151
    mov word [rect_y], 149
    mov word [rect_w], 18
    mov word [rect_h], 6
    mov byte [rect_color], 01h
    call draw_rect

    mov word [rect_x], 151
    mov word [rect_y], 155
    mov word [rect_w], 18
    mov word [rect_h], 5
    mov byte [rect_color], 01h
    call draw_rect

    mov word [rect_x], 154
    mov word [rect_y], 160
    mov word [rect_w], 12
    mov word [rect_h], 5
    mov byte [rect_color], 01h
    call draw_rect

    mov word [rect_x], 158
    mov word [rect_y], 165
    mov word [rect_w], 4
    mov word [rect_h], 5
    mov byte [rect_color], 01h
    call draw_rect

    ; Bright firewall core
    mov word [rect_x], 158
    mov word [rect_y], 153
    mov word [rect_w], 4
    mov word [rect_h], 7
    mov byte [rect_color], 0Fh
    call draw_rect
    ret
