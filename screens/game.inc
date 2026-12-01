; BIT RUSH gameplay and state.
; Each sprite's original artwork is translated using draw_offset_x/y.

; -------------------- GAME STATE --------------------
player_x        dw 145             ; left edge of shield (0..290)
player_y        dw 145
bitcoin_x       dw 40
bitcoin_y       dw 0               ; top of Bitcoin sprite
ethereum_x      dw 145
ethereum_y      dw 55
dogecoin_x      dw 245
dogecoin_y      dw 100
virus_x         dw 90
virus_y         dw 25

game_score      dw 0
elapsed_ticks   dw 0
last_tick_lo    dw 0
last_tick_hi    dw 0
tick_phase      dw 0
game_finished   db 0
spawn_seed      dw 37
old_player_x    dw 145
old_bitcoin_x   dw 35
old_bitcoin_y   dw 0
old_ethereum_x  dw 145
old_ethereum_y  dw 48
old_dogecoin_x  dw 255
old_dogecoin_y  dw 90
old_virus_x     dw 90
old_virus_y     dw 20
btc_cooldown    dw 0
eth_cooldown    dw 0
doge_cooldown   dw 0
virus_cooldown  dw 0
btc_waiting     db 0
eth_waiting     db 0
doge_waiting    db 0
virus_waiting   db 0
offscreen_segment dw 0
background_segment dw 0
hitbox_x dw 0
hitbox_y dw 0
hitbox_w dw 0
hitbox_h dw 0

score_text      db 'SCORE: 0000',0
timer_text      db 'TIME: 120',0

; -------------------- INITIALIZATION --------------------
initialize_game:
    ; Set up the off-screen buffers once (background + frame).
    ; If they cannot be set up, offscreen_segment stays 0 and the game
    ; falls back to the original direct drawing.
    call setup_frame_buffers
    mov word [draw_segment], 0A000h
    cmp word [offscreen_segment], 0
    je .buffer_ready
    mov ax, [background_segment]
    mov [draw_segment], ax          ; draw_background below goes here
.buffer_ready:
    mov word [player_x], 145
    mov word [player_y], 145

    ; Seed the pseudo-random generator from the BIOS clock.
    ; (Done BEFORE the first next_spawn_x so the starting lanes vary.)
    ; Since the player presses Enter at a different time each run,
    ; the starting seed (and therefore spawn sequence) changes.
    push es
    mov ax, 0040h
    mov es, ax
    mov ax, [es:006Ch]
    xor ax, [es:006Eh]
    pop es
    or ax, ax
    jnz .seed_ready
    mov ax, 0A53Dh
.seed_ready:
    mov [spawn_seed], ax

    ; Give each object a different randomized starting lane.
    call next_spawn_x
    mov [bitcoin_x], ax
    mov word [bitcoin_y], 0
    call next_spawn_x
    mov [ethereum_x], ax
    mov word [ethereum_y], 48
    call next_spawn_x
    mov [dogecoin_x], ax
    mov word [dogecoin_y], 90
    call next_spawn_x
    mov [virus_x], ax
    mov word [virus_y], 20

    mov word [game_score], 0
    mov word [elapsed_ticks], 0
    mov word [tick_phase], 0
    mov byte [game_finished], 0

    mov word [btc_cooldown], 0
    mov word [eth_cooldown], 0
    mov word [doge_cooldown], 0
    mov word [virus_cooldown], 0
    mov byte [btc_waiting], 0
    mov byte [eth_waiting], 0
    mov byte [doge_waiting], 0
    mov byte [virus_waiting], 0
    mov word [old_player_x], 145
    mov word [old_bitcoin_x], 35
    mov word [old_bitcoin_y], 0
    mov word [old_ethereum_x], 145
    mov word [old_ethereum_y], 48
    mov word [old_dogecoin_x], 255
    mov word [old_dogecoin_y], 90
    mov word [old_virus_x], 90
    mov word [old_virus_y], 20

    ; Read BIOS clock tick count at 0040:006C.
    push es
    mov ax, 0040h
    mov es, ax
    mov ax, [es:006Ch]
    mov [last_tick_lo], ax
    mov ax, [es:006Eh]
    mov [last_tick_hi], ax
    pop es

    call draw_background
    cmp word [offscreen_segment], 0
    je .first_frame
    mov ax, [offscreen_segment]
    mov [draw_segment], ax
    call init_rom_font              ; for drawing the HUD into the buffer
.first_frame:
    call draw_gameplay_screen
    ret

; -------------------- MAIN GAME LOOP --------------------
game_loop:
.check_input:
    call read_game_key

    ; Check whether BIOS clock has advanced. One BIOS tick is ~55 ms.
    call check_clock_tick
    cmp ax, 0
    je .check_input

    ; One update per BIOS tick (~18 updates per second).
    call update_game
    cmp byte [game_finished], 1
    je .death_pause

    call draw_gameplay_screen
    jmp .check_input

.death_pause:
    ; Draw the final gameplay frame so the player can see the contact.
    call draw_gameplay_screen
    ; Keep that frame visible for approximately one second (18 BIOS ticks).
    mov cx, 18
.death_wait:
    call check_clock_tick
    cmp ax, 0
    je .death_wait
    loop .death_wait

.finished:
    mov word [draw_segment], 0A000h
    ret

; Non-blocking keyboard check. INT 16h/AH=01h sets ZF if no key.
read_game_key:
    mov ah, 01h    ;peeks at keyboard buffer 
    int 16h
    jz .no_key

    xor ah, ah
    int 16h                    ; consume key; AH=scan code for arrows
    cmp ah, 4Bh                ; left arrow scan code
    je .left
    cmp ah, 4Dh                ; right arrow scan code
    je .right
    cmp al, 27                 ; Escape ends current game
    je .escape
.no_key:
    ret
.left:
    cmp word [player_x], 4
    jbe .left_edge
    sub word [player_x], 6
    ret
.left_edge:
    mov word [player_x], 0
    ret
.right:
    cmp word [player_x], 285
    jae .right_edge
    add word [player_x], 6
    ret
.right_edge:
    mov word [player_x], 290
    ret
.escape:
    mov byte [game_finished], 1
    ret

; AX=1 if a new BIOS tick occurred, AX=0 otherwise.
check_clock_tick:
    push bx
    push dx
    push es
    mov ax, 0040h
    mov es, ax
    mov bx, [es:006Ch]
    mov dx, [es:006Eh]
    cmp bx, [last_tick_lo]
    jne .new_tick
    cmp dx, [last_tick_hi]
    jne .new_tick
    xor ax, ax
    jmp .clock_done
.new_tick:
    mov [last_tick_lo], bx
    mov [last_tick_hi], dx
    mov ax, 1
.clock_done:
    pop es
    pop dx
    pop bx
    ret

; Update falling objects, collisions and elapsed time.
update_game:
    inc word [elapsed_ticks]

    ; Every ~18 BIOS ticks, one displayed second has elapsed.
    inc word [tick_phase]
    cmp word [tick_phase], 18
    jb .move_objects
    mov word [tick_phase], 0

.move_objects:
    ; Faster falling: coins move 4 px/tick, virus moves 5 px/tick.
    call update_respawn_cooldowns
    cmp byte [btc_waiting], 1
    je .skip_btc
    add word [bitcoin_y], 4
.skip_btc:
    cmp byte [eth_waiting], 1
    je .skip_eth
    add word [ethereum_y], 4
.skip_eth:
    cmp byte [doge_waiting], 1
    je .skip_doge
    add word [dogecoin_y], 4
.skip_doge:
    cmp byte [virus_waiting], 1
    je .skip_virus
    add word [virus_y], 5
.skip_virus:

    ; Score objects reaching the bottom respawn at the top.
    cmp byte [btc_waiting], 1
    je .check_ethereum
    cmp word [bitcoin_y], 180
    jb .check_ethereum
    call schedule_bitcoin
.check_ethereum:
    cmp byte [eth_waiting], 1
    je .check_dogecoin
    cmp word [ethereum_y], 180
    jb .check_dogecoin
    call schedule_ethereum
.check_dogecoin:
    cmp byte [doge_waiting], 1
    je .check_virus
    cmp word [dogecoin_y], 180
    jb .check_virus
    call schedule_dogecoin
.check_virus:
    cmp byte [virus_waiting], 1
    je .collisions
    cmp word [virus_y], 180
    jb .collisions
    call schedule_virus

.collisions:
    call check_bitcoin_collision
    cmp byte [game_finished], 1
    je .timer_check
    call check_ethereum_collision
    cmp byte [game_finished], 1
    je .timer_check
    call check_dogecoin_collision
    cmp byte [game_finished], 1
    je .timer_check
    call check_virus_collision

.timer_check:
    ; 2184 BIOS ticks is approximately 120 seconds (18.2 Hz).
    cmp word [elapsed_ticks], 2184
    jb .update_hud
    mov byte [game_finished], 1
.update_hud:
    call update_hud_strings
    ret

; -------------------- OBJECT RESPAWNING --------------------
; A simple varying sequence keeps the objects from respawning in one lane.
; 16-bit xorshift pseudo-random generator.
; Returns a horizontal spawn coordinate in AX (0..280).
random_next:
    push bx
    push cx
    mov ax, [spawn_seed]
    ; x ^= x << 7
    mov bx, ax
    mov cl, 7
    shl bx, cl
    xor ax, bx
    ; x ^= x >> 9
    mov bx, ax
    mov cl, 9
    shr bx, cl
    xor ax, bx
    ; x ^= x << 8
    mov bx, ax
    mov cl, 8
    shl bx, cl
    xor ax, bx
    or ax, ax
    jnz .store
    mov ax, 0A53Dh
.store:
    mov [spawn_seed], ax
    pop cx
    pop bx
    ret

next_spawn_x:
    push bx
    push dx
    call random_next
    xor dx, dx
    mov bx, 281
    div bx
    mov ax, dx
    pop dx
    pop bx
    ret

respawn_bitcoin:
    call next_spawn_x
    mov [bitcoin_x], ax
    mov word [bitcoin_y], 0
    ret
respawn_ethereum:
    call next_spawn_x
    mov [ethereum_x], ax
    mov word [ethereum_y], 0
    ret
respawn_dogecoin:
    call next_spawn_x
    mov [dogecoin_x], ax
    mov word [dogecoin_y], 0
    ret
respawn_virus:
    call next_spawn_x
    mov [virus_x], ax
    mov word [virus_y], 0
    ret

; -------------------- SPAWN FREQUENCY CONTROL --------------------
; Approximate spawn ratio over time: 5 Dogecoin : 3 Ethereum : 1 Bitcoin.
; Cooldowns in BIOS ticks (~55 ms): Doge 9, Ethereum 15, Bitcoin 45.
; Virus respawns after 18 ticks to make hazards more common.
schedule_bitcoin:
    mov byte [btc_waiting], 1
    mov word [btc_cooldown], 45
    ret
schedule_ethereum:
    mov byte [eth_waiting], 1
    mov word [eth_cooldown], 15
    ret
schedule_dogecoin:
    mov byte [doge_waiting], 1
    mov word [doge_cooldown], 9
    ret
schedule_virus:
    mov byte [virus_waiting], 1
    mov word [virus_cooldown], 18
    ret

update_respawn_cooldowns:
    cmp byte [btc_waiting], 1
    jne .eth
    dec word [btc_cooldown]
    jnz .eth
    mov byte [btc_waiting], 0
    call respawn_bitcoin
.eth:
    cmp byte [eth_waiting], 1
    jne .doge
    dec word [eth_cooldown]
    jnz .doge
    mov byte [eth_waiting], 0
    call respawn_ethereum
.doge:
    cmp byte [doge_waiting], 1
    jne .virus
    dec word [doge_cooldown]
    jnz .virus
    mov byte [doge_waiting], 0
    call respawn_dogecoin
.virus:
    cmp byte [virus_waiting], 1
    jne .done
    dec word [virus_cooldown]
    jnz .done
    mov byte [virus_waiting], 0
    call respawn_virus
.done:
    ret

; -------------------- COLLISION DETECTION --------------------
; Bounding-box overlap: coins are approximately 24x32; shield is 30x30.
; On collection, add the object's assigned value and respawn it.

check_bitcoin_collision:
    ; Ignore collisions after the sprite enters the floor at y=174.
    cmp word [bitcoin_y], 174
    jae .no
    cmp byte [btc_waiting], 1
    je .no
    mov ax, [bitcoin_y]
    add ax, 32
    cmp ax, [player_y]
    jb .no
    mov ax, [bitcoin_y]
    cmp ax, 175
    jae .no
    mov ax, [bitcoin_x]
    add ax, 24
    cmp ax, [player_x]
    jbe .no
    mov ax, [player_x]
    add ax, 30
    cmp ax, [bitcoin_x]
    jbe .no
    add word [game_score], 15
    call schedule_bitcoin
.no:
    ret

check_ethereum_collision:
    ; Ignore collisions after the sprite enters the floor at y=174.
    cmp word [ethereum_y], 174
    jae .no
    cmp byte [eth_waiting], 1
    je .no
    mov ax, [ethereum_y]
    add ax, 32
    cmp ax, [player_y]
    jb .no
    mov ax, [ethereum_y]
    cmp ax, 175
    jae .no
    mov ax, [ethereum_x]
    add ax, 24
    cmp ax, [player_x]
    jbe .no
    mov ax, [player_x]
    add ax, 30
    cmp ax, [ethereum_x]
    jbe .no
    add word [game_score], 10
    call schedule_ethereum
.no:
    ret

check_dogecoin_collision:
    ; Ignore collisions after the sprite enters the floor at y=174.
    cmp word [dogecoin_y], 174
    jae .no
    cmp byte [doge_waiting], 1
    je .no
    mov ax, [dogecoin_y]
    add ax, 32
    cmp ax, [player_y]
    jb .no
    mov ax, [dogecoin_y]
    cmp ax, 175
    jae .no
    mov ax, [dogecoin_x]
    add ax, 24
    cmp ax, [player_x]
    jbe .no
    mov ax, [player_x]
    add ax, 30
    cmp ax, [dogecoin_x]
    jbe .no
    add word [game_score], 5
    call schedule_dogecoin
.no:
    ret

; Virus bounding box is approximately 36x40. Collision ends the game.
check_virus_collision:
    cmp byte [virus_waiting], 1
    je near .no
    ; No virus collision after it begins disappearing into the floor.
    cmp word [virus_y], 174
    jae near .no

    ; Test the central visible body, then the four visible prongs.
    ; Hitboxes are in virus-relative coordinates and closely follow artwork.

    ; Central body core (x=6..30, y=14..26)
    mov word [hitbox_x], 6
    mov word [hitbox_y], 14
    mov word [hitbox_w], 24
    mov word [hitbox_h], 12
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Upper body step (x=9..27, y=10..14)
    mov word [hitbox_x], 9
    mov word [hitbox_y], 10
    mov word [hitbox_w], 18
    mov word [hitbox_h], 4
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Lower body step (x=9..27, y=26..30)
    mov word [hitbox_x], 9
    mov word [hitbox_y], 26
    mov word [hitbox_w], 18
    mov word [hitbox_h], 4
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Top body cap (x=15..21, y=6..10)
    mov word [hitbox_x], 15
    mov word [hitbox_y], 6
    mov word [hitbox_w], 6
    mov word [hitbox_h], 4
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Bottom body cap (x=15..21, y=30..34)
    mov word [hitbox_x], 15
    mov word [hitbox_y], 30
    mov word [hitbox_w], 6
    mov word [hitbox_h], 4
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Right prong (x=30..36, y=17..23)
    mov word [hitbox_x], 30
    mov word [hitbox_y], 17
    mov word [hitbox_w], 6
    mov word [hitbox_h], 6
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Left prong (x=0..6, y=17..23)
    mov word [hitbox_x], 0
    mov word [hitbox_y], 17
    mov word [hitbox_w], 6
    mov word [hitbox_h], 6
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Top prong (x=15..21, y=0..6)
    mov word [hitbox_x], 15
    mov word [hitbox_y], 0
    mov word [hitbox_w], 6
    mov word [hitbox_h], 6
    call test_virus_hitbox
    cmp ax, 1
    je near .hit

    ; Bottom prong (x=15..21, y=34..40)
    mov word [hitbox_x], 15
    mov word [hitbox_y], 34
    mov word [hitbox_w], 6
    mov word [hitbox_h], 6
    call test_virus_hitbox
    cmp ax, 1
    je near .hit
    jmp near .no

.hit:
    mov byte [game_finished], 1
.no:
    ret

; AX=1 when the current relative virus hitbox overlaps the shield.
test_virus_hitbox:
    ; Horizontal: virus right > player left.
    mov ax, [virus_x]
    add ax, [hitbox_x]
    add ax, [hitbox_w]
    cmp ax, [player_x]
    jbe near .miss

    ; Horizontal: player right > virus left.
    mov ax, [player_x]
    add ax, 30
    mov bx, [virus_x]
    add bx, [hitbox_x]
    cmp ax, bx
    jbe near .miss

    ; Vertical: virus bottom > player top.
    mov ax, [virus_y]
    add ax, [hitbox_y]
    add ax, [hitbox_h]
    cmp ax, [player_y]
    jbe near .miss

    ; Vertical: player bottom > virus top.
    mov ax, [player_y]
    add ax, 30
    mov bx, [virus_y]
    add bx, [hitbox_y]
    cmp ax, bx
    jbe near .miss

    mov ax, 1
    ret
.miss:
    xor ax, ax
    ret

; Wait for the VGA display to enter vertical retrace.
; Port 03DAh bit 3 is set during vertical retrace.
wait_vga_retrace:
    push ax
    push dx
    mov dx, 03DAh
.wait_previous_retrace_end:
    in al, dx
    test al, 08h
    jnz .wait_previous_retrace_end
.wait_retrace_start:
    in al, dx
    test al, 08h
    jz .wait_retrace_start
    pop dx
    pop ax
    ret

; -------------------- HUD --------------------
update_hud_strings:
    ; Convert score to four decimal digits.
    mov ax, [game_score]
    mov bx, 10
    mov di, score_text+10
    mov cx, 4
.score_digit:
    xor dx, dx
    div bx
    add dl, '0'
    mov [di], dl
    dec di
    loop .score_digit

    ; Display remaining seconds: 120 - floor(elapsed_ticks / 18).
    mov ax, [elapsed_ticks]
    xor dx, dx
    mov bx, 18
    div bx
    mov bx, 120
    cmp ax, 120
    jae .zero_time
    sub bx, ax
    jmp .write_time
.zero_time:
    ; Keep the display at 001 until the full 120-second tick limit is reached.
    mov bx, 1
    cmp word [elapsed_ticks], 2184
    jb .write_time
    xor bx, bx
.write_time:
    mov ax, bx
    mov di, timer_text+8
    mov cx, 3
.time_digit:
    xor dx, dx
    div word [ten_value]
    add dl, '0'
    mov [di], dl
    dec di
    loop .time_digit
    ret

ten_value dw 10

; -------------------- DRAW GAME FRAME --------------------
; Buffered renderer.  Every frame is built completely off-screen:
;   1. copy the stored background into the frame buffer
;   2. draw shield, coins and virus at their current positions
;   3. draw the floor strip over them (objects sink into the floor)
;   4. draw the HUD text into the buffer
;   5. wait for vertical retrace and copy the finished frame to A000h
; Nothing is erased or drawn on the visible screen, so nothing blinks.
draw_gameplay_screen:
    cmp word [offscreen_segment], 0
    jne .buffered
    jmp draw_gameplay_screen_direct     ; no buffer: original method

.buffered:
    call copy_background_to_frame

    ; ---- Player ----
    mov ax, [player_x]
    sub ax, 145
    mov [draw_offset_x], ax
    mov word [draw_offset_y], 0
    call draw_collecting_object

    ; ---- Bitcoin ----
    cmp byte [btc_waiting], 1
    je .btc_done
    mov ax, [bitcoin_x]
    sub ax, 148
    mov [draw_offset_x], ax
    mov ax, [bitcoin_y]
    sub ax, 48
    mov [draw_offset_y], ax
    call draw_scoring_object
.btc_done:

    ; ---- Ethereum ----
    cmp byte [eth_waiting], 1
    je .eth_done
    mov ax, [ethereum_x]
    sub ax, 238
    mov [draw_offset_x], ax
    mov ax, [ethereum_y]
    sub ax, 48
    mov [draw_offset_y], ax
    call draw_ethereum_object
.eth_done:

    ; ---- Dogecoin ----
    cmp byte [doge_waiting], 1
    je .doge_done
    mov ax, [dogecoin_x]
    sub ax, 88
    mov [draw_offset_x], ax
    mov ax, [dogecoin_y]
    sub ax, 48
    mov [draw_offset_y], ax
    call draw_dogecoin_object
.doge_done:

    ; ---- Virus ----
    cmp byte [virus_waiting], 1
    je .virus_done
    mov ax, [virus_x]
    sub ax, 37
    mov [draw_offset_x], ax
    mov ax, [virus_y]
    sub ax, 92
    mov [draw_offset_y], ax
    call draw_ending_object
.virus_done:

    ; ---- Floor strip in front of the objects (same rects as bg.inc) ----
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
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

    ; Keep the old_* positions current, exactly as the original renderer did.
    mov ax, [player_x]
    mov [old_player_x], ax
    mov ax, [bitcoin_x]
    mov [old_bitcoin_x], ax
    mov ax, [bitcoin_y]
    mov [old_bitcoin_y], ax
    mov ax, [ethereum_x]
    mov [old_ethereum_x], ax
    mov ax, [ethereum_y]
    mov [old_ethereum_y], ax
    mov ax, [dogecoin_x]
    mov [old_dogecoin_x], ax
    mov ax, [dogecoin_y]
    mov [old_dogecoin_y], ax
    mov ax, [virus_x]
    mov [old_virus_x], ax
    mov ax, [virus_y]
    mov [old_virus_y], ax

    ; ---- HUD, drawn into the buffer (same text, positions, colours) ----
    call update_hud_strings
    mov dh, 1
    mov dl, 0
    mov si, timer_text
    mov bl, 07h
    call print_string_buffered
    mov dh, 1
    mov dl, 25
    mov si, score_text
    mov bl, 0Ah
    call print_string_buffered

    ; ---- Present the finished frame in one copy ----
    call wait_vga_retrace
    push ds
    push es
    push si
    push di
    push cx
    mov ax, [offscreen_segment]
    mov ds, ax
    mov ax, 0A000h
    mov es, ax
    xor si, si
    xor di, di
    mov cx, 32000
    cld
    rep movsw
    pop cx
    pop di
    pop si
    pop es
    pop ds
    ret

; Frame buffer := stored background.
copy_background_to_frame:
    push ds
    push es
    push si
    push di
    push cx
    mov ax, [offscreen_segment]
    mov es, ax
    mov ax, [background_segment]
    mov ds, ax
    xor si, si
    xor di, di
    mov cx, 32000
    cld
    rep movsw
    pop cx
    pop di
    pop si
    pop es
    pop ds
    ret

; Sets background_segment and offscreen_segment (64 KB each) once.
; A .COM program owns all free memory, so INT 21h/48h fails unless the
; program block is resized first: grow/shrink the block to 192 KB
; (program + 2 buffers) and use the two 64 KB areas after the program.
; If that fails, try two separate DOS allocations; if those fail too,
; offscreen_segment = 0 (direct drawing fallback).
setup_frame_buffers:
    cmp word [offscreen_segment], 0
    jne .ready
    push bx
    push es
    push cs
    pop es
    mov bx, 3000h               ; 3 x 64 KB in paragraphs
    mov ah, 4Ah           ;Service 4Ah (resize memory block)
    int 21h
    jc .try_allocate
    mov ax, cs
    add ax, 1000h
    mov [background_segment], ax
    add ax, 1000h
    mov [offscreen_segment], ax
    jmp .done
.try_allocate:
    mov bx, 1000h
    mov ah, 48h                ;allocate memory block
    int 21h
    jc .failed
    mov [background_segment], ax
    mov bx, 1000h
    mov ah, 48h
    int 21h
    jc .failed
    mov [offscreen_segment], ax
    jmp .done
.failed:
    mov word [offscreen_segment], 0
.done:
    pop es
    pop bx
.ready:
    ret

; -------------------- ORIGINAL DIRECT RENDERER (fallback) --------------------
draw_gameplay_screen_direct:
    ; Draw objects incrementally. Each old sprite is erased immediately before
    ; its replacement is drawn, shortening the time any object is invisible.

    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0

    ; ---- Player ----
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
    mov ax, [old_player_x]
    mov [rect_x], ax
    mov word [rect_y], 145
    mov word [rect_w], 30
    mov word [rect_h], 30
    mov byte [rect_color], 09h
    call draw_rect
    call redraw_clouds
    mov ax, [player_x]
    sub ax, 145
    mov [draw_offset_x], ax
    mov word [draw_offset_y], 0
    call draw_collecting_object
    mov ax, [player_x]
    mov [old_player_x], ax

    ; ---- Bitcoin ----
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
    mov ax, [old_bitcoin_x]
    mov [rect_x], ax
    mov ax, [old_bitcoin_y]
    mov [rect_y], ax
    mov word [rect_w], 24
    mov word [rect_h], 32
    mov byte [rect_color], 09h
    call draw_rect
    call redraw_clouds
    cmp byte [btc_waiting], 1
    je .btc_saved
    mov ax, [bitcoin_x]
    sub ax, 148
    mov [draw_offset_x], ax
    mov ax, [bitcoin_y]
    sub ax, 48
    mov [draw_offset_y], ax
    call draw_scoring_object
.btc_saved:
    mov ax, [bitcoin_x]
    mov [old_bitcoin_x], ax
    mov ax, [bitcoin_y]
    mov [old_bitcoin_y], ax

    ; ---- Ethereum ----
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
    mov ax, [old_ethereum_x]
    mov [rect_x], ax
    mov ax, [old_ethereum_y]
    mov [rect_y], ax
    mov word [rect_w], 24
    mov word [rect_h], 32
    mov byte [rect_color], 09h
    call draw_rect
    call redraw_clouds
    cmp byte [eth_waiting], 1
    je .eth_saved
    mov ax, [ethereum_x]
    sub ax, 238
    mov [draw_offset_x], ax
    mov ax, [ethereum_y]
    sub ax, 48
    mov [draw_offset_y], ax
    call draw_ethereum_object
.eth_saved:
    mov ax, [ethereum_x]
    mov [old_ethereum_x], ax
    mov ax, [ethereum_y]
    mov [old_ethereum_y], ax

    ; ---- Dogecoin ----
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
    mov ax, [old_dogecoin_x]
    mov [rect_x], ax
    mov ax, [old_dogecoin_y]
    mov [rect_y], ax
    mov word [rect_w], 24
    mov word [rect_h], 32
    mov byte [rect_color], 09h
    call draw_rect
    call redraw_clouds
    cmp byte [doge_waiting], 1
    je .doge_saved
    mov ax, [dogecoin_x]
    sub ax, 88
    mov [draw_offset_x], ax
    mov ax, [dogecoin_y]
    sub ax, 48
    mov [draw_offset_y], ax
    call draw_dogecoin_object
.doge_saved:
    mov ax, [dogecoin_x]
    mov [old_dogecoin_x], ax
    mov ax, [dogecoin_y]
    mov [old_dogecoin_y], ax

    ; ---- Virus ----
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
    mov ax, [old_virus_x]
    mov [rect_x], ax
    mov ax, [old_virus_y]
    mov [rect_y], ax
    mov word [rect_w], 38
    mov word [rect_h], 42
    mov byte [rect_color], 09h
    call draw_rect
    call redraw_clouds
    cmp byte [virus_waiting], 1
    je .virus_saved
    mov ax, [virus_x]
    sub ax, 37
    mov [draw_offset_x], ax
    mov ax, [virus_y]
    sub ax, 92
    mov [draw_offset_y], ax
    call draw_ending_object
.virus_saved:
    mov ax, [virus_x]
    mov [old_virus_x], ax
    mov ax, [virus_y]
    mov [old_virus_y], ax

    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0

    ; Prepare HUD text before presenting the completed graphics frame.
    call update_hud_strings
    ; Copy the finished frame only at the start of VGA vertical retrace.
    ; This reduces visible tearing while the display is being scanned.
    cmp word [offscreen_segment], 0
    je .frame_done
    call wait_vga_retrace
    push ds
    push es
    push si
    push di
    push cx
    mov ax, [offscreen_segment]
    mov ds, ax
    mov ax, 0A000h
    mov es, ax
    xor si, si
    xor di, di
    mov cx, 32000
    cld
    rep movsw
    pop cx
    pop di
    pop si
    pop es
    pop ds
.frame_done:
    ; BIOS text output goes directly to the visible screen, after the blit.
    mov dh, 1
    mov dl, 0
    mov si, timer_text
    mov bl, 07h
    call print_string
    mov dh, 1
    mov dl, 25
    mov si, score_text
    mov bl, 0Ah
    call print_string
    ret

redraw_clouds:
    mov word [draw_offset_x], 0
    mov word [draw_offset_y], 0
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

    ; Restore the static platform strip if the shield erase touched it.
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
