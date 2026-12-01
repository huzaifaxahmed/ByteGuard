; VGA mode 13h = 320x200, 256 colours, packed pixel framebuffer.
video_mode_13h:
    mov ax, 0013h
    int 10h

    ; --- PALETTE HACK ---
    ; 1. Read RGB values of Sky Blue (09h)
    mov ax, 1015h
    mov bx, 0009h
    int 10h
    
    ; 2. Write those exact RGB values into Black (00h)
    mov ax, 1010h
    mov bx, 0000h
    int 10h
    ret

video_text_mode:
    mov ax, 0003h
    int 10h
    ret