; Scoring object: rounded pixel-art Bitcoin coin with a centered, bold B.
; Thinner side rim and a wider bright face give the symbol breathing room.
; Uses the existing draw_rect interface and routine name.

draw_scoring_object:
    ; Dark-gold outer rim
    mov word [rect_x], 157
    mov word [rect_y], 48
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 06h
    call draw_rect

    mov word [rect_x], 151
    mov word [rect_y], 52
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 06h
    call draw_rect

    mov word [rect_x], 148
    mov word [rect_y], 56
    mov word [rect_w], 24
    mov word [rect_h], 16
    mov byte [rect_color], 06h
    call draw_rect

    mov word [rect_x], 151
    mov word [rect_y], 72
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 06h
    call draw_rect

    mov word [rect_x], 157
    mov word [rect_y], 76
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 06h
    call draw_rect

    ; Wider bright-gold face: 3-pixel side rim on each side
    mov word [rect_x], 154
    mov word [rect_y], 52
    mov word [rect_w], 12
    mov word [rect_h], 4
    mov byte [rect_color], 0Eh
    call draw_rect

    mov word [rect_x], 151
    mov word [rect_y], 56
    mov word [rect_w], 18
    mov word [rect_h], 16
    mov byte [rect_color], 0Eh
    call draw_rect

    mov word [rect_x], 154
    mov word [rect_y], 72
    mov word [rect_w], 12
    mov word [rect_h], 4
    mov byte [rect_color], 0Eh
    call draw_rect

    ; Dark-brown B, shifted slightly left to center it within the face
    ; Vertical stem
    mov word [rect_x], 155
    mov word [rect_y], 56
    mov word [rect_w], 3
    mov word [rect_h], 16
    mov byte [rect_color], 04h
    call draw_rect

    ; Upper bowl
    mov word [rect_x], 158
    mov word [rect_y], 56
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 04h
    call draw_rect

    mov word [rect_x], 161
    mov word [rect_y], 59
    mov word [rect_w], 3
    mov word [rect_h], 4
    mov byte [rect_color], 04h
    call draw_rect

    ; Middle bar
    mov word [rect_x], 158
    mov word [rect_y], 63
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 04h
    call draw_rect

    ; Lower bowl
    mov word [rect_x], 161
    mov word [rect_y], 66
    mov word [rect_w], 3
    mov word [rect_h], 4
    mov byte [rect_color], 04h
    call draw_rect

    mov word [rect_x], 158
    mov word [rect_y], 70
    mov word [rect_w], 6
    mov word [rect_h], 2
    mov byte [rect_color], 04h
    call draw_rect
    ret

; Scoring object type 2: Ethereum coin. Same rounded coin silhouette as Bitcoin, with a purple face and a centered E. Worth 10 points.
draw_ethereum_object:
    mov word [rect_x], 247
    mov word [rect_y], 48
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 05h
    call draw_rect

    mov word [rect_x], 241
    mov word [rect_y], 52
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 05h
    call draw_rect

    mov word [rect_x], 238
    mov word [rect_y], 56
    mov word [rect_w], 24
    mov word [rect_h], 16
    mov byte [rect_color], 05h
    call draw_rect

    mov word [rect_x], 241
    mov word [rect_y], 72
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 05h
    call draw_rect

    mov word [rect_x], 247
    mov word [rect_y], 76
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 05h
    call draw_rect

    mov word [rect_x], 244
    mov word [rect_y], 52
    mov word [rect_w], 12
    mov word [rect_h], 4
    mov byte [rect_color], 0Dh
    call draw_rect

    mov word [rect_x], 241
    mov word [rect_y], 56
    mov word [rect_w], 18
    mov word [rect_h], 16
    mov byte [rect_color], 0Dh
    call draw_rect

    mov word [rect_x], 244
    mov word [rect_y], 72
    mov word [rect_w], 12
    mov word [rect_h], 4
    mov byte [rect_color], 0Dh
    call draw_rect

    ; Dark-purple E, centered on the face
    ; Vertical stem
    mov word [rect_x], 247
    mov word [rect_y], 56
    mov word [rect_w], 3
    mov word [rect_h], 16
    mov byte [rect_color], 05h
    call draw_rect

    ; Top bar
    mov word [rect_x], 250
    mov word [rect_y], 56
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 05h
    call draw_rect

    ; Middle bar
    mov word [rect_x], 250
    mov word [rect_y], 63
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 05h
    call draw_rect

    ; Bottom bar
    mov word [rect_x], 250
    mov word [rect_y], 69
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 05h
    call draw_rect
    ret
; Scoring object type 3: Dogecoin coin. Same rounded coin silhouette as Bitcoin, with a green face and a centered D. Worth 15 points.
draw_dogecoin_object:
    mov word [rect_x], 97
    mov word [rect_y], 48
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 02h
    call draw_rect

    mov word [rect_x], 91
    mov word [rect_y], 52
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 02h
    call draw_rect

    mov word [rect_x], 88
    mov word [rect_y], 56
    mov word [rect_w], 24
    mov word [rect_h], 16
    mov byte [rect_color], 02h
    call draw_rect

    mov word [rect_x], 91
    mov word [rect_y], 72
    mov word [rect_w], 18
    mov word [rect_h], 4
    mov byte [rect_color], 02h
    call draw_rect

    mov word [rect_x], 97
    mov word [rect_y], 76
    mov word [rect_w], 6
    mov word [rect_h], 4
    mov byte [rect_color], 02h
    call draw_rect

    mov word [rect_x], 94
    mov word [rect_y], 52
    mov word [rect_w], 12
    mov word [rect_h], 4
    mov byte [rect_color], 0Ah
    call draw_rect

    mov word [rect_x], 91
    mov word [rect_y], 56
    mov word [rect_w], 18
    mov word [rect_h], 16
    mov byte [rect_color], 0Ah
    call draw_rect

    mov word [rect_x], 94
    mov word [rect_y], 72
    mov word [rect_w], 12
    mov word [rect_h], 4
    mov byte [rect_color], 0Ah
    call draw_rect

    ; Dark-green D, centered on the face
    ; Vertical stem
    mov word [rect_x], 94
    mov word [rect_y], 56
    mov word [rect_w], 3
    mov word [rect_h], 16
    mov byte [rect_color], 02h
    call draw_rect

    ; Top and bottom bars
    mov word [rect_x], 97
    mov word [rect_y], 56
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 02h
    call draw_rect

    mov word [rect_x], 97
    mov word [rect_y], 69
    mov word [rect_w], 6
    mov word [rect_h], 3
    mov byte [rect_color], 02h
    call draw_rect

    ; Right side of the D
    mov word [rect_x], 103
    mov word [rect_y], 59
    mov word [rect_w], 3
    mov word [rect_h], 10
    mov byte [rect_color], 02h
    call draw_rect
    ret
