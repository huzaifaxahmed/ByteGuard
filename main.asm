; BIT RUSH - FAST COAL Project
; Assemble from this directory:
; nasm -f bin main.asm -o game.com
; Run in DOSBox: game.com

[org 0x0100]
jmp start

%include "graphics/video.inc"
%include "graphics/drawing.inc"
%include "graphics/text.inc"
%include "graphics/bg.inc"
%include "objects/collect.inc"
%include "objects/score.inc"
%include "objects/end.inc"
%include "screens/start.inc"
%include "screens/game.inc"
%include "screens/over.inc"

start:
    call video_mode_13h

menu_loop:
    call draw_start_screen
wait_for_start:
    xor ah, ah
    int 16h
    cmp al, 13
    je begin_game
    cmp al, 27
    je exit_game
    jmp wait_for_start

begin_game:
    call initialize_game
    call game_loop
    call draw_gameover_screen
wait_for_over:
    xor ah, ah
    int 16h
    cmp al, 27
    je exit_game
    cmp al, 13
    je menu_loop
    jmp wait_for_over

exit_game:
    call video_text_mode
    mov ax, 4C00h
    int 21h
