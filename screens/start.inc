; BIT RUSH start screen.
draw_start_screen:
    call draw_background
    mov dh, 4
    mov dl, 16
    mov si, title_text
    mov bl, 0Ch
    call print_string

    mov dh, 8
    mov dl, 4
    mov si, subtitle_text
    mov bl, 0Fh
    call print_string

    mov dh, 12
    mov dl, 5
    mov si, controls_text
    mov bl, 0Fh
    call print_string

    mov dh, 16
    mov dl, 10
    mov si, enter_text
    mov bl, 0Eh
    call print_string
    ret

title_text    db 'BIT RUSH',0
subtitle_text db 'COLLECT CRYPTO. AVOID THE VIRUS!',0
controls_text db 'LEFT/RIGHT ARROWS TO MOVE',0
enter_text    db 'PRESS ENTER TO START',0
