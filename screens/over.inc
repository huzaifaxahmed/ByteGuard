; Game-over screen. Final score is updated before display.
draw_gameover_screen:
    call draw_background
    mov dh, 6
    mov dl, 15
    mov si, over_text
    mov bl, 0Fh
    call print_string

    ; Build final score string from the live score.
    mov ax, [game_score]
    mov bx, 10
    mov di, final_score_text+16
    mov cx, 4
.convert_score:
    xor dx, dx
    div bx
    add dl, '0'
    mov [di], dl
    dec di
    loop .convert_score

    mov dh, 10
    mov dl, 12
    mov si, final_score_text
    mov bl, 0Eh
    call print_string

    mov dh, 15
    mov dl, 8
    mov si, restart_text
    mov bl, 0Fh
    call print_string
    ret

over_text db 'GAME OVER',0
final_score_text db 'FINAL SCORE: 0000',0
restart_text db 'ENTER: MENU   ESC: QUIT',0
