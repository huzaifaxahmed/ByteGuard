; Game-ending object: a round red computer virus.
; Stepped bands form a circular body; short spikes and eyes make it readable.
; Uses only the existing draw_rect routine.

draw_ending_object:
    ; Outer red virus body: rounded 6 / 18 / 24 / 24 / 18 / 6 silhouette
    mov word [rect_x], 52
    mov word [rect_y], 98
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 04h
    call draw_rect

    mov word [rect_x], 46
    mov word [rect_y], 102
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 04h
    call draw_rect

    mov word [rect_x], 43
    mov word [rect_y], 106
    mov word [rect_w], 24
    mov word [rect_h], 12
    mov byte [rect_color], 04h
    call draw_rect

    mov word [rect_x], 46
    mov word [rect_y], 118
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 04h
    call draw_rect

    mov word [rect_x], 52
    mov word [rect_y], 122
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 04h
    call draw_rect

    ; Virus spikes around the circular body
    mov word [rect_x], 52
    mov word [rect_y], 92
    mov word [rect_w], 6
    mov word [rect_h], 6
    mov byte [rect_color], 0Ch
    call draw_rect

    mov word [rect_x], 37
    mov word [rect_y], 109
    mov word [rect_w], 6
    mov word [rect_h], 6
    mov byte [rect_color], 0Ch
    call draw_rect

    mov word [rect_x], 67
    mov word [rect_y], 109
    mov word [rect_w], 6
    mov word [rect_h], 6
    mov byte [rect_color], 0Ch
    call draw_rect

    mov word [rect_x], 52
    mov word [rect_y], 126
    mov word [rect_w], 6
    mov word [rect_h], 6
    mov byte [rect_color], 0Ch
    call draw_rect

    ; Two white eyes
    mov word [rect_x], 49
    mov word [rect_y], 109
    mov word [rect_w], 4
    mov word [rect_h], 5
    mov byte [rect_color], 0Fh
    call draw_rect

    mov word [rect_x], 58
    mov word [rect_y], 109
    mov word [rect_w], 4
    mov word [rect_h], 5
    mov byte [rect_color], 0Fh
    call draw_rect
    ret
