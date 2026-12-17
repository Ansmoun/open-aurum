/* zone.c — subsistema de Zonas (ver zone.h para el contrato y la evidencia
 * asm de cada bloque). Implementacion 1:1 de:
 *   zone_set_game_status = setGameStatusGamePlaying @0x4a8c4
 *   zone_step            = updateGamePlaying modo 0 (loader) @0x55718
 *   zone_teleport        = accion 11 de runResult @0x2639a
 *   zone_warp_gate       = case 7 (C==0x11) @0x26adc
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "zone.h"
#include "unitstatus.h"

/* cOtP @0x60d04: v*18+9 (ldr r1,=0x12; muls; adds #9). */
int zone_cotp(int v)
{
    return v * 18 + 9;
}

/* cPtO @0x60d10: v/18 (__aeabi_idiv, trunca a 0). */
int zone_cpto(int v)
{
    return v / 18;
}

/* Lectura s16 de MAP_DATA (map_data + id*0x24 + off). */
static int md_s16(const ZoneEnv *z, int map, int off)
{
    const unsigned char *p = (const unsigned char *)z->map_data +
                             (size_t)map * 0x24 + off;
    return (int)*(const short *)p;
}

/* setGameStatusGamePlaying @0x4a8c4. */
void zone_set_game_status(ZoneEnv *z, int p)
{
    unsigned char mode = *z->mode;
    unsigned char r3 = (mode != 0 && mode != 2) ? mode : *z->status_aux;

    if (p == 0xa && *z->p_10fdc8 == 3) {
        /* 0x4a96c: cmp r6,#3 beq 0x4a8e0 (movs r5,#1) -> switch(1). */
        p = 1;
    }
    switch (p) {
    case 0:
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a932 */
        *z->mode = 0;                     /* strb r0(0),[r1] @0x4a938 */
        *z->b_74b = 8;                    /* movs r2,#8 @0x4a93c */
        *z->paso = 0;                     /* strb r0(0) @0x4a944 */
        if (z->hooks.bgm_stop_music)      /* bl 0x6c124 @0x4a946 */
            z->hooks.bgm_stop_music(z);
        if (z->hooks.stop)                /* bl 0x68b48 @0x4a94a */
            z->hooks.stop(z);
        *z->w_11c3fc = -1;                /* rsbs r2,#0; str @0x4a94e..58 */
        if (z->hooks.get_random)          /* movs r0,#0x42; bl 0x6baf4 @0x4a956 */
            *z->b_10fb20 = (unsigned char)z->hooks.get_random(z, 0x42);
        else
            *z->b_10fb20 = 0;
        if (z->hooks.set_game_ready_status) /* movs r0,#2; bl 0x479e0 @0x4a964 */
            z->hooks.set_game_ready_status(z, 2);
        break;
    case 1:
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a90a */
        *z->mode = 1;                     /* movs r0,#1 @0x4a90e..10 */
        *z->b_11f05 = 8;                  /* movs r2,#8 @0x4a914 */
        *z->b_74a = 0;                    /* movs r3,#0 @0x4a91c */
        *z->w_11c41c = 1;                 /* str r0,[r2] @0x4a924 */
        *z->b_10fddc = 0;                 /* strb r3,[r2] @0x4a92a */
        if (z->hooks.gl_set_font_type)    /* bl 0x6c278 @0x4a92c */
            z->hooks.gl_set_font_type(z);
        break;
    case 2:
        *z->mode = 2;                     /* movs r0,#2 @0x4a9d8 */
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a9dc */
        if (z->hooks.fn_4a77c)            /* bl 0x4a77c @0x4a9de */
            z->hooks.fn_4a77c(z);
        break;
    case 5:
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a978 */
        *z->mode = 5;                     /* movs r0,#5 @0x4a97c..7e */
        *z->p_110a34 = 0x1e;              /* movs r2,#0x1e; str @0x4a982..86 */
        if (z->hooks.fn_58a20)            /* movs r0,#0xc; movs r1,#0 @0x4a984..9b6 */
            z->hooks.fn_58a20(z, 0xc, 0);
        break;
    case 0xa:
        *z->mode = 0xa;                   /* strb r0,[r1] @0x4a972 */
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a974 */
        break;
    case 0xb:
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a98c */
        *z->mode = 0xb;                   /* movs r0,#0xb @0x4a990..92 */
        *z->p_case_b = 0;                 /* movs r2,#0; str @0x4a996..9a */
        if (z->hooks.fn_70280) {          /* bl 0x60280 x2 @0x4a9a4/0x4a9ae */
            z->hooks.fn_70280(z, 0, 0x76fcc);
            z->hooks.fn_70280(z, 1, 0x76fe1);
        }
        if (z->hooks.fn_58a20)            /* movs r0,#9; movs r1,#1 @0x4a9b2..b6 */
            z->hooks.fn_58a20(z, 9, 1);
        break;
    case 0xc:
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a9bc */
        *z->mode = 0xc;                   /* movs r0,#0xc @0x4a9c0 */
        *z->b_10fdcc = 0;                 /* 0x10fdcc via slot 0x79b0c @0x4a9c8 */
        *z->p_case_c = 0;                 /* strb r3,[r2] @0x4a9ce */
        *z->p_case_b = 0;                 /* str r3,[r2] @0x4a9d4 */
        break;
    default:
        *z->mode = (unsigned char)p;      /* strb r5,[r1] @0x4a906 */
        *z->status_aux = r3;              /* strb r3,[r2] @0x4a974 */
        if (z->hooks.on_status_default)
            z->hooks.on_status_default(z, p);
        break;
    }
}

/* updateGamePlaying @0x55718, camino modo 0 (loader). */
void zone_step(ZoneEnv *z)
{
    int mode = (int)(signed char)*z->mode;

    if (mode > 6)                         /* cmp #6; bhi -> 0x55df4 @0x5572a */
        return;
    if (mode != 0) {                      /* tabla @0x55734: solo modo 0 aqui */
        if (z->hooks.on_mode)
            z->hooks.on_mode(z, mode);
        return;
    }

    int paso = (int)(signed char)*z->paso;
    unsigned int idx = (unsigned int)(paso - 1);

    if (idx > 7) {                        /* cmp #7; bls @0x5574e -> 0x55b40 */
        *z->paso = (unsigned char)(*z->paso + 1);
        return;
    }

    switch (idx) {
    case 0:                               /* paso 1 @0x5576a */
        if (z->hooks.clear_all_ui_effects)
            z->hooks.clear_all_ui_effects(z);
        {
            int g = z->hooks.get_game_ready_status ? z->hooks.get_game_ready_status(z) : 0;
            if (g == 0) {                 /* bl 0x4d76c @0x5577c */
                if (z->hooks.set_new_unit_and_item)
                    z->hooks.set_new_unit_and_item(z);
            } else if (g == 1) {          /* bl 0x4d9b0 @0x5578a */
                int arg = z->load_data_arg ? (int)*z->load_data_arg : 0;
                if (z->hooks.load_data)
                    z->hooks.load_data(z, arg);
            }
        }
        if (z->hooks.free_object)         /* bl 0x47330 @0x5578e */
            z->hooks.free_object(z);
        if (z->hooks.clear_drop_item)     /* bl 0x4e038 @0x55792 */
            z->hooks.clear_drop_item(z);
        if (z->hooks.clear_field_all_unit) /* movs r0,#0; bl 0x47a54 @0x55796 */
            z->hooks.clear_field_all_unit(z, 0);
        if (z->hooks.clear_map_tile)      /* bl 0x23300(board) @0x557a0 */
            z->hooks.clear_map_tile(z, z->board);
        *z->tick = 0;                     /* str r3(0),[0x10670c] @0x557aa */
        break;
    case 1:                               /* paso 2 @0x557ae */
        *z->tick = 0;                     /* str r3(0) @0x557b2 */
        if (z->hooks.load_map)            /* bl 0x25b6c(board, next, 1) @0x557c2 */
            z->hooks.load_map(z, z->board, (int)*z->next, 1);
        break;
    case 2:                               /* paso 3 @0x557c8 */
        *z->tick = 0;
        if (z->hooks.load_tile)           /* bl 0x23358 @0x557d2 */
            z->hooks.load_tile(z, z->board);
        break;
    case 3:                               /* paso 4 @0x557d8 */
        *z->tick = 0;
        if (z->hooks.load_game_playing_imgs) /* bl 0x606a0 @0x557de */
            z->hooks.load_game_playing_imgs(z);
        break;
    case 4:                               /* paso 5 @0x557e4 */
        *z->tick = 0;
        if (z->hooks.load_object)         /* bl 0x472a4 @0x557f2 */
            z->hooks.load_object(z, z->board);
        if (z->hooks.event_gate_check)    /* bl 0x24658 @0x557f8 */
            z->hooks.event_gate_check(z, z->board);
        break;
    case 5:                               /* paso 6 @0x557fe */
        *z->tick = 0;
        if (z->hooks.load_field_enemy)    /* bl 0x47ab8 @0x55808 */
            z->hooks.load_field_enemy(z, z->board);
        break;
    case 6:                               /* paso 7 @0x5580e */
        if (z->hooks.set_all_unit_position) /* bl 0x474a0 @0x55814 */
            z->hooks.set_all_unit_position(z, z->board);
        {
            int side = z->cam_side ? (int)*z->cam_side : 0;
            if (z->hooks.set_camera)      /* (board, 2, -1, 3, side) @0x5582c */
                z->hooks.set_camera(z, z->board, 2, -1, 3, side);
            if (z->hooks.update_camera)   /* bl 0x24098 @0x55832 */
                z->hooks.update_camera(z, z->board);
        }
        *z->cur = *z->next;               /* ldrh/strh @0x5583a..40 */
        {
            int cur = (int)(short)*z->cur;
            zone_set_can_use_skill_map(z, cur); /* bl 0x4f3e0 @0x55846 */
            if (cur == 0 && z->hooks.on_cur_zero) /* cmp r3,#0; bl 0x65f80 @0x55852 */
                z->hooks.on_cur_zero(z);
            if (md_s16(z, cur, 0x16) == 5) { /* ldrsh +0x16; cmp #5 @0x5586a */
                int r = z->hooks.get_random ? z->hooks.get_random(z, 4) : 0;
                *z->tmp_element = (unsigned char)(r + 1); /* strb @0x5587a */
            }
        }
        if (z->hooks.put_event)           /* putEvent(ev,2,4,0,0) @0x55886 */
            z->hooks.put_event(z, 2, 4, 0, 0);
        {
            int have = z->hooks.check_have_event ? z->hooks.check_have_event(z) : 0;
            if (have != 0 && z->hooks.run_event) /* bl 0x276e0 @0x55896 */
                z->hooks.run_event(z);
            if (z->hooks.quest_emoticon_check) /* bl 0x24e74 @0x5589c */
                z->hooks.quest_emoticon_check(z, z->board);
        }
        if (z->hooks.create_detail_mini_map) { /* bl 0x394e0(1) y (0) @0x558a0..a8 */
            z->hooks.create_detail_mini_map(z, 1);
            z->hooks.create_detail_mini_map(z, 0);
        }
        {
            int cur = (int)(short)*z->cur;
            if (z->hooks.dialog_table_init) /* cur*0x31 + *(0xbad9f) @0x558b4..bc */
                z->hooks.dialog_table_init(z, cur * 0x31);
        }
        *z->s_10698c = -1;                /* strh -1 @0x558c8 */
        *z->b_10fee0 = 0xff;              /* strb r3(-1) @0x558ce */
        if (z->hooks.fn_6aeb4)            /* bl 0x5aeb4 @0x558d0 */
            z->hooks.fn_6aeb4(z);
        *z->b_106731 = 0xff;              /* strb 0xff @0x558da */
        *z->w_11c41c = 1;                 /* str r7(1) @0x558e2 */
        *z->b_10fddc = 0;                 /* strb r2(0) @0x558e8 */
        zone_reset_grenade(z);            /* bl 0x4b9d8 @0x558ea */
        if (z->hooks.check_more_field_spawn) /* bl 0x55204 @0x558ee */
            z->hooks.check_more_field_spawn(z);
        if (z->hooks.case7_party)         /* loop 0x558ea..0x55978 */
            z->hooks.case7_party(z);
        break;
    case 7:                               /* paso 8 @0x559cc */
        *z->paso = 8;                     /* movs r2,#8; strb @0x559ce..d2 */
        if (z->hooks.check_auto_loot_item) /* bl 0x4f070 @0x559d4 */
            z->hooks.check_auto_loot_item(z);
        zone_set_game_status(z, 1);       /* movs r0,#1; bl 0x4a8c4 @0x559d8..da */
        {
            int a = z->hooks.fn_49f5c ? z->hooks.fn_49f5c(z) : 0; /* bl @0x559de */
            if (a != 0 && z->hooks.put_new_alert) /* (1, 0x15) @0x559e6..ea */
                z->hooks.put_new_alert(z, 1, 0x15);
        }
        {
            unsigned char *p = z->hooks.fn_50d90 ? z->hooks.fn_50d90(z) : 0;
            int r4 = p ? (int)(signed char)*p : 0; /* ldrsb @0x559f4 */
            if (r4 == 1) {
                unsigned char *p2 = z->hooks.fn_50d90 ? z->hooks.fn_50d90(z) : p;
                if (p2)                   /* strb r3(2),[r0] @0x559fe..a00 */
                    *p2 = 2;
                if (z->hooks.set_game_play_status) /* movs r0,#2; bl 0x22850 @0x55a02..04 */
                    z->hooks.set_game_play_status(z, 2);
                zone_set_game_status(z, r4); /* adds r0,r4; bl 0x4a8c4 @0x55a08..0a */
                if (z->hooks.start_event_play_time) /* 0xe1<<3 = 0x708 @0x55a0e..12 */
                    z->hooks.start_event_play_time(z, 0x708);
                *z->frame_budget = 0xe1u << 6; /* 0x3840 @0x55a16..1e */
                if (*z->budget_alt != 0)  /* ldrb; cmp #0 @0x55a24..28 */
                    *z->frame_budget = 0x4650; /* str @0x55a2a..2c */
                if (z->hooks.put_event)   /* putEvent(ev,2,0x1a,0,0) @0x55a2e..3a */
                    z->hooks.put_event(z, 2, 0x1a, 0, 0);
            }
        }
        if (*z->p_110a16 == 1) {          /* ldrsh; cmp #1 @0x55a44..48 */
            *z->p_110a16 = 2;             /* movs r4,#2; strh @0x55a4a..50 */
            if (z->hooks.start_event_play_time) /* 0x96<<3 = 0x4b0 @0x55a4c..52 */
                z->hooks.start_event_play_time(z, 0x4b0);
            if (z->hooks.put_event)       /* putEvent(ev,2,0x1c,0,0) @0x55a56..62 */
                z->hooks.put_event(z, 2, 0x1c, 0, 0);
        }
        if (*z->p_110a16 == 2) {          /* ldrsh; cmp #2 @0x55a68..6c */
            int cur = (int)(short)*z->cur;
            if (md_s16(z, cur, 0x16) == 5) { /* cmp #5 @0x55a80 */
                if (*z->p_110a1c == cur) { /* ldrsh; cmp r0,r1 @0x55a8c */
                    if (*z->p_110a12 == 0) { /* ldrb; cmp #0 @0x55a94..98 */
                        int r4 = z->hooks.fn_46df8 ? z->hooks.fn_46df8(z, md_s16(z, cur, 6), 1) : 0; /* bl @0x55aa2 */
                        if (z->hooks.fn_1ad7c) /* blx @0x55ac0 (str 0x771d4, r1, r2, (s8)r4) */
                            z->hooks.fn_1ad7c(z, *z->p_110a1a, *z->p_110a18, (signed char)r4);
                        if (z->hooks.drop_unit) /* bl 0x238cc @0x55ad8 (sp=1) */
                            z->hooks.drop_unit(z, z->board, *z->p_110a1a, *z->p_110a18,
                                               (signed char)r4, 1);
                        if (z->hooks.fn_58df0) /* movs r1,#0xa @0x55ade..e0 */
                            z->hooks.fn_58df0(z, r4, 0xa);
                    }
                }
            }
        }
        if (*z->p_106739 != 0) {          /* ldrb; cmp #0 @0x55aec..f2 */
            if (*z->p_106738 == 0) {      /* ldrb; cmp #0 @0x55af4..f8 */
                if (z->hooks.fn_34614 && z->hooks.fn_34614(z) != 0) { /* bl @0x55afa */
                    int a = *z->p_110f03; /* ldr r2,[r4] @0x55b08 */
                    int b = *z->p_106734; /* ldr r3,[r6] @0x55b0c */
                    if (b - a > 0xc8) {   /* subs; cmp #0xc8; ble @0x55b0e..12 */
                        int arg = z->p_b875c ? (int)*z->p_b875c : 0;
                        if (z->hooks.fn_4cfb8) /* ldrsb; bl @0x55b1a..1c */
                            z->hooks.fn_4cfb8(z, arg);
                        if (z->hooks.fn_494b4) /* bl @0x55b20 */
                            z->hooks.fn_494b4(z);
                        if (z->hooks.fn_58a20) /* movs r0,#0x1b @0x55b24..28 */
                            z->hooks.fn_58a20(z, 0x1b, *z->p_106738);
                        if (z->hooks.fn_48ff8) /* bl @0x55b32 (str 0x7689b, 0xaaaaaa) */
                            z->hooks.fn_48ff8(z, 0, 0xaaaaaa);
                        *z->p_106734 = *z->p_110f03; /* str r3,[r6] @0x55b36..38 */
                    }
                }
            }
        }
        *z->p_106738 = 0;                 /* strb r3(0),[r4] @0x55b3e */
        break;
    }

    /* cola comun @0x55b40: ldrb/adds #1/strb (u8, un paso por frame). */
    *z->paso = (unsigned char)(*z->paso + 1);
}

/* Accion 11 de runResult @0x2639a..0x26462. */
void zone_teleport(ZoneEnv *z, int map_id, int tile_x, int tile_y)
{
    void *leader = z->leader_ref ? *z->leader_ref : 0;
    int uid = 0, px = 0, py = 0;

    *z->next = (short)map_id;             /* ldrh [r6-8]; strh @0x263b2..b6 */
    if (leader && z->hooks.unit_id)
        uid = z->hooks.unit_id(leader);   /* ldrb [r3] @0x263e4 */
    if (leader && z->hooks.unit_get_pos)  /* ldrsh +0x92/+0x94 @0x263c0..d2 */
        z->hooks.unit_get_pos(leader, &px, &py);
    if (z->hooks.remove_unit_position)    /* bl 0x23598 @0x263ea */
        z->hooks.remove_unit_position(z, z->board, zone_cpto(px), zone_cpto(py), uid);
    if (leader && z->hooks.unit_set_pos) {
        z->hooks.unit_set_pos(leader, zone_cotp(tile_x), zone_cotp(tile_y)); /* bl 0x60d04 @0x263f8/0x2640c */
    }
    {
        int r0;
        int cur = (int)(short)*z->cur;    /* ldrsh @0x2641e */
        int nxt = (int)(short)*z->next;   /* ldrsh @0x26422 */
        if (cur == nxt) {                 /* cmp; bne @0x26426..28 */
            int dpx = 0, dpy = 0;
            if (leader && z->hooks.unit_get_pos)
                z->hooks.unit_get_pos(leader, &dpx, &dpy); /* @0x2642e..40 */
            if (z->hooks.drop_unit)       /* bl 0x238cc @0x26454 (sp=0) */
                z->hooks.drop_unit(z, z->board, zone_cpto(dpx), zone_cpto(dpy), uid, 0);
            r0 = 1;                       /* movs r0,#1 @0x26458 */
        } else {
            r0 = 0;                       /* r0 = C = 0 */
        }
        zone_set_game_status(z, r0);      /* bl 0x4a8c4 @0x2645a */
    }
    /* bl 0x27582 @0x2645e = cola del loop de runResult (continue). */
}

/* Case 7 (C==0x11) @0x26adc..0x26b1e. */
void zone_warp_gate(ZoneEnv *z)
{
    if (*z->warp_gate == 0)               /* ldrb; cmp #0 @0x26ae0..e4 */
        return;                           /* bl 0x27582 = continue */
    *z->next = *z->warp_map;              /* ldrh/strh @0x26af4..f6 */
    {
        void *leader = z->leader_ref ? *z->leader_ref : 0;
        if (leader && z->hooks.unit_set_pos)
            z->hooks.unit_set_pos(leader, *z->warp_px, *z->warp_py); /* strh +0x92/+0x94 @0x26b08/0x26b16 */
    }
    *z->warp_gate = 0;                    /* movs r4,#0; strb @0x26aee/0x26b12 */
    if (z->hooks.set_game_play_status)    /* movs r0,#2; bl 0x22850 @0x26b0e..18 */
        z->hooks.set_game_play_status(z, 2);
    zone_set_game_status(z, 0);           /* adds r0,r4(0); bl 0x4a8c4 @0x26b1c */
}

/* resetGrenade @0x4b9d8. */
void zone_reset_grenade(ZoneEnv *z)
{
    unsigned char *a = z->grenade_arr;    /* *(0x799ac) @0x4b9dc..e2 */
    if (a) {
        a[0] = 0;                         /* strb r4(0),[r3] @0x4b9e4 */
        a[0x24] = 0;                      /* adds r3,#5; strb [r3,#0x1f] @0x4b9e6..e8 */
    }
    if (z->leader_ref && *z->leader_ref)  /* ldr r3,[slot]; ldr r0,[r3] @0x4b9ee..f0 */
        unitstatus_set((unsigned char *)*z->leader_ref, 0, NULL); /* bl 0x58df0 @0x4b9f2 */
    if (z->grenade_flag)                  /* *(0x79364) @0x4b9f6..fa */
        *z->grenade_flag = 0;             /* strb r4(0),[r3] @0x4b9fc */
}

/* setCanUseSkillMap @0x4f3e0. */
void zone_set_can_use_skill_map(ZoneEnv *z, int map_id)
{
    unsigned char v = 1;                  /* movs r2,#1 @0x4f430 */
    if (map_id != 0x5c && map_id != 0x2b && map_id != 0x44 && /* 0x4f3e6..f8 */
        map_id != 0x18 && map_id != 0x6e &&
        (map_id < 0x6e || (unsigned int)(map_id - 0xdd) > 6)) { /* 0x4f3fa..06 */
        if (md_s16(z, map_id, 2) < 0 && md_s16(z, map_id, 4) < 0 && /* ldrsh @0x4f414..2c */
            md_s16(z, map_id, 6) < 0)
            v = 0;                        /* movs r2,#0 @0x4f42c */
    }
    if (z->can_use_skill)                 /* *(0x79afc) @0x4f3e0..e4 */
        *z->can_use_skill = v;            /* strb r2,[r3] @0x4f432 */
}

/* initDefenseMode @ELF 0x53b04..0x53b7e (Thumb, verificado con
 * capstone en u285; contract_loop §4, u252). Sin bl, todo pool. r0
 * arranca en 1 (waveLevel) y lo reaprovecha el scan (adds r0,r2,#0
 * @0x53b4c): sin match queda 0 y el cierre suma 1 -> total = 1. */
void zone_init_defense_mode(const unsigned char *wave_data,
                            ZoneDefenseGlobals *g)
{
    int off, r0 = 1, key, val;

    *g->wave_spawn_count = 0;           /* strh @0x53b14 */
    *g->wave_spawn_index = 0;           /* strh @0x53b1a */
    *g->wave_level = 1;                 /* strh @0x53b20 */
    *g->b4_map_number = (short)*g->current_field_map; /* ldrh/strh
                                                       * @0x53b2a-c */
    *g->b4_hero_x = (short)(g->hero[0x92] | (g->hero[0x93] << 8));
    *g->b4_hero_y = (short)(g->hero[0x94] | (g->hero[0x95] << 8));
    key = (signed char)g->crystal_dungeon_number[0] - 10; /* @0x53b50-4 */
    r0 = 0;                             /* adds r0, r2, #0 @0x53b4c */
    for (off = 0; off != 0x1324; off += 0xe) {  /* @0x53b58-74 */
        const unsigned char *rec = wave_data + off;
        int k = (short)(rec[0] | (rec[1] << 8));

        if (k != key)
            continue;
        val = (short)(rec[2] | (rec[3] << 8));  /* ldrh + sx16 */
        if (val + 1 == 0)
            continue;                   /* beq @0x53b6a: val == -1 */
        r0 = val;                       /* ULTIMO match valido */
    }
    *g->wave_spawn_total = (short)(r0 + 1);     /* @0x53b78-c */
}

/* freeGamePlayingImgs @ELF 0x606a0..0x606b8 (Thumb, verificado con
 * capstone + dynsym en u286): push {r3,lr} + 5 bl en orden fijo a los
 * LOAD (0x603cc playing, 0x6048c combatEffect, 0x60504 emoticon,
 * 0x6057c itemIcon, 0x605f4 skillIcon) + pop. El contrato u252
 * (contract_loop §3) decia 6 bl a los free*: INCORRECTO — binario
 * manda (ver contract_map §6.6: los loaders son lazy-load con
 * sprintf+createImage). */
void zone_free_game_playing_imgs(ZoneLoadImgsEnv *env)
{
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 1;
    if (env->load_playing_imgs)
        env->load_playing_imgs();           /* bl 0x603cc @0x606a2 */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 2;
    if (env->load_combat_effect_imgs)
        env->load_combat_effect_imgs();     /* bl 0x6048c @0x606a6 */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 3;
    if (env->load_emoticon_imgs)
        env->load_emoticon_imgs();          /* bl 0x60504 @0x606aa */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 4;
    if (env->load_item_icon_imgs)
        env->load_item_icon_imgs();         /* bl 0x6057c @0x606ae */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 5;
    if (env->load_skill_icon_imgs)
        env->load_skill_icon_imgs();        /* bl 0x605f4 @0x606b2 */
}

/* u306: loadGamePlayingImgs @ELF 0x606a0..0x606b6 — gemelo de
 * zone_free_game_playing_imgs (ver zone.h). */
void zone_load_game_playing_imgs(ZoneLoadImgsEnv *env)
{
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 1;
    if (env->load_playing_imgs)
        env->load_playing_imgs();           /* bl 0x603cc @0x606a2 */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 2;
    if (env->load_combat_effect_imgs)
        env->load_combat_effect_imgs();     /* bl 0x6048c @0x606a6 */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 3;
    if (env->load_emoticon_imgs)
        env->load_emoticon_imgs();          /* bl 0x60504 @0x606aa */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 4;
    if (env->load_item_icon_imgs)
        env->load_item_icon_imgs();         /* bl 0x6057c @0x606ae */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 5;
    if (env->load_skill_icon_imgs)
        env->load_skill_icon_imgs();        /* bl 0x605f4 @0x606b2 */
}

/* ---- u287: familia free*Imgs (asm verificado capstone u286-u287) ------ */

static void free_img_slots(unsigned int *slots, int n,
                           unsigned int *counter, ZoneFreeImgsEnv *env)
{
    int i;

    for (i = 0; i < n; i++) {
        unsigned int tex = slots[i];

        if (tex == 0)
            continue;               /* beq @0x60466/0x604e2/... */
        if (env->log_n < (int)(sizeof env->log / sizeof env->log[0]))
            env->log[env->log_n++] = tex;
        if (env->destroy_texture)
            env->destroy_texture(tex);      /* bl 0x6cc84 */
        slots[i] = 0;               /* str r7(0), [r4] */
    }
    *counter = 0;                   /* str r2, [r3] final */
}

void zone_free_playing_imgs(unsigned int *slots, unsigned int *counter,
                            ZoneFreeImgsEnv *env)
{
    free_img_slots(slots, 0x128 / 4, counter, env);   /* 74 @0x60460-76 */
}

void zone_free_combat_effect_imgs(unsigned int *slots,
                                  unsigned int *counter,
                                  ZoneFreeImgsEnv *env)
{
    free_img_slots(slots, 0x44 / 4, counter, env);    /* 17 @0x604dc-ee */
}

void zone_free_item_icon_imgs(unsigned int *slots, unsigned int *counter,
                              ZoneFreeImgsEnv *env)
{
    free_img_slots(slots, 0x1c / 4, counter, env);    /* 7 @0x605cc-de */
}

void zone_free_skill_icon_imgs(unsigned int *slots, unsigned int *counter,
                               ZoneFreeImgsEnv *env)
{
    free_img_slots(slots, 0xc / 4, counter, env);     /* 3 @0x60644-56 */
}

void zone_free_tmp_imgs(unsigned int *slots, unsigned int *counter,
                        ZoneFreeImgsEnv *env)
{
    free_img_slots(slots, 0x14 / 4, counter, env);    /* 5 @0x60678-8a */
}

/* u308: freeCutSceneImage @0x471d8 (capstone): bucle do-while r6=0..0x18
 * paso 4 (0x471e4..96) sobre cutSceneImage 0x110008 (GOT 0x79994,
 * addend verificado); beq salta el destroy si slot==0 (0x471e8);
 * GL_DestroyTexture @0x6cc84 (bl 0x471ec) + slot=0 (str 0x471f0);
 * al salir, *(GOT 0x79458) = 0 (lit @0x47208 + pc 0x47200, tick
 * 0x10670c compartido con la familia u287). */
void zone_free_cutscene_imgs(unsigned int *slots, unsigned int *counter,
                             ZoneFreeImgsEnv *env)
{
    free_img_slots(slots, 0x18 / 4, counter, env);    /* 6 @0x471e4-96 */
}

/* ---- u288: familia load*Imgs (asm verificado capstone u288) ----------- */

static void load_img_slots(unsigned int *slots, int n, const char *fmt,
                           ZoneLoadImgEnv *env)
{
    int i;

    for (i = 0; i < n; i++) {
        if (slots[i] != 0)
            continue;               /* bne @0x603de/0x6049e/... */
        sprintf(env->name_buf, fmt, i);
        if (env->log_n < (int)(sizeof env->names /
                               sizeof env->names[0])) {
            strncpy(env->names[env->log_n], env->name_buf,
                    sizeof env->names[0] - 1);
            env->names[env->log_n][sizeof env->names[0] - 1] = 0;
            env->log_n++;
        }
        if (env->create_image)
            env->create_image(&slots[i], env->name_buf); /* bl 0x60280 */
    }
}

void zone_load_playing_imgs(unsigned int *slots, ZoneLoadImgEnv *env)
{
    static const char *const FMT_GEN = "res/img/playing/playing_%d.png";
    static const char *const FMT_K = "res/img/playing/playing_%dK.png";
    static const char *const FMT_J = "res/img/playing/playing_%dJ.png";
    int i;

    for (i = 0; i < 0x4a; i++) {    /* cmp #0x4a @0x6042c */
        const char *fmt = FMT_GEN;
        int dev;

        if (slots[i] != 0)
            continue;
        if (i == 0x49 || i == 0x46) {   /* beq/bne @0x603ea-f0 */
            dev = env->device_byte ? *env->device_byte : 0;
            if (dev == 1)
                fmt = FMT_K;            /* @0x603fa-fe */
            else if (dev == 2)
                fmt = FMT_J;            /* @0x60404-0a */
        }
        sprintf(env->name_buf, fmt, i);
        if (env->log_n < (int)(sizeof env->names /
                               sizeof env->names[0])) {
            strncpy(env->names[env->log_n], env->name_buf,
                    sizeof env->names[0] - 1);
            env->names[env->log_n][sizeof env->names[0] - 1] = 0;
            env->log_n++;
        }
        if (env->create_image)
            env->create_image(&slots[i], env->name_buf);
    }
    if (env->reset_joy_pad)
        env->reset_joy_pad();       /* bl 0x4fb5c @0x60430 */
}

void zone_load_combat_effect_imgs(unsigned int *slots, ZoneLoadImgEnv *env)
{
    load_img_slots(slots, 0x11, "res/img/effects/effects_%d.png", env);
}

void zone_load_emoticon_imgs(unsigned int *slots, ZoneLoadImgEnv *env)
{
    load_img_slots(slots, 9, "res/img/emot/emot_%d.png", env);
}

void zone_load_item_icon_imgs(unsigned int *slots, ZoneLoadImgEnv *env)
{
    load_img_slots(slots, 7, "res/img/itemicon/itemicon_%d.png", env);
}

void zone_load_skill_icon_imgs(unsigned int *slots, ZoneLoadImgEnv *env)
{
    load_img_slots(slots, 3, "res/img/skillicon/skillicon_%d.png", env);
}

/* ---- u305: releaseAllEffectObjects 0x66b80 + clearAllUiEffects 0x4b4b4 */

/* releaseAllEffectObjects @ELF 0x66b80..0x66bb8 (ver zone.h): reset del
 * pool de efectos, espejo de skill_release_all_objects (u168). */
void zone_release_all_effect_objects(const ZoneEffectPoolEnv *env)
{
    unsigned char *recs = (unsigned char *)env->effect_recs;
    unsigned int *tab = env->effect_ptr_tab;
    unsigned int off;

    for (off = 0; off != 0xb0u * 8u; off += 0x2c) {
                                                /* @0x66b92-a6 */
        *(int *)(recs + off + 8) = -1;          /* str r6,[r0,#8] @0x66b9e */
        *tab++ = 0;                             /* stm r3!,{r5} @0x66ba0 */
    }
    *env->effect_count = 0;                     /* str r0,[r3] @0x66bae */
    *env->effect_sort_flag = 0;                 /* strb r0,[r3] @0x66bb6 */
}

/* clearAllUiEffects @ELF 0x4b4b4..0x4b4ce (ver zone.h). */
void zone_clear_all_ui_effects(ZoneClearUiEnv *env)
{
#define ZCUI_LOG(n)                                \
    do {                                           \
        if (env->log_n < (int)sizeof env->log)     \
            env->log[env->log_n++] = (n);          \
    } while (0)

    ZCUI_LOG(1);
    if (env->init_damage_print)
        env->init_damage_print();               /* bl 0x46b80 @0x4b4b6 */
    ZCUI_LOG(2);
    if (env->clear_missile)
        env->clear_missile();                   /* bl 0x4b494 @0x4b4ba */
    ZCUI_LOG(3);
    if (env->set_shake)
        env->set_shake(env->shake_ud, 0, 0);    /* (0,0) @0x4b4be-c2 */
    ZCUI_LOG(4);
    zone_release_all_effect_objects(&env->pool);
                                                /* bl 0x66b80 @0x4b4c6 */
    ZCUI_LOG(5);
    if (env->release_all_skill_objects)
        env->release_all_skill_objects();       /* bl 0x6b928 @0x4b4ca */
#undef ZCUI_LOG
}

/* ---- u-BM5.67: checkNewFreePowerDungeon @0x49f5c ---------------------- */

static void zft_log(ZoneFreeTicketEnv *env, char c)
{
    if (env->log_n < (int)sizeof(env->log))
        env->log[env->log_n++] = (unsigned char)c;
}

int zone_check_new_free_power_dungeon(ZoneFreeTicketEnv *env)
{
    int t0, t1, t2;
    int *ft = env->free_ticket;

    if (env->get_current_time) {
        env->get_current_time(env);          /* bl 0x47d28 @0x49f5e */
        zft_log(env, 't');
    }
    t0 = env->current_time[0];               /* ldm {r4,r5,r6} @0x49f68 */
    t1 = env->current_time[1];
    t2 = env->current_time[2];
    if (env->load_joypad_from_file) {
        env->load_joypad_from_file(env);     /* bl 0x49e30 @0x49f6a */
        zft_log(env, 'l');
    }
    if (ft[3] > 0)                           /* flag > 0 @0x49f76-7a */
        return 0;
    if (ft[0] != t0) {                       /* @0x49f7c-80 */
        if (t0 > ft[0])                      /* bgt @0x49f90-92 */
            goto update;
        return 0;                            /* @0x49f94 */
    }
    if (ft[1] != t1) {                       /* @0x49f82-86 */
        if (t1 > ft[1])                      /* bgt @0x49f96-98 */
            goto update;
        return 0;                            /* @0x49f9a */
    }
    if (ft[2] != t2) {                       /* @0x49f88-8c */
        if (t2 <= ft[2])                     /* ble @0x49f9c-9e */
            return 0;
        goto update;
    }
    return 0;                                /* 3 iguales @0x49f8e */
update:
    ft[0] = t0;                              /* str @0x49fa0 */
    ft[1] = t1;                              /* str @0x49fa4 */
    ft[2] = t2;                              /* str @0x49fa6 */
    ft[3] = 1;                               /* movs r4,#1; str @0x49fa2/a8 */
    if (env->save_joypad_2_file) {
        env->save_joypad_2_file(env);        /* bl 0x49d3c @0x49faa */
        zft_log(env, 's');
    }
    return 1;                                /* adds r0,r4,#0 @0x49fae */
}

/* ---- u-BM5.78: DUNGEONS ESPECIALES (ver zone.h para contrato, slots
 * GOT y las 3 erratas de §7.16 corregidas con trazado fresco) ---- */

static void zdm_log(ZoneDungeonMenu *d, const char *fmt, ...)
{
    va_list ap;
    int n;

    if (d->log_n >= (int)sizeof d->log - 1)
        return;
    va_start(ap, fmt);
    n = vsnprintf(d->log + d->log_n, sizeof d->log - d->log_n, fmt,
                  ap);
    va_end(ap);
    if (n > 0)
        d->log_n += n;
    if (d->log_n > (int)sizeof d->log - 1)
        d->log_n = (int)sizeof d->log - 1;
}

/* esqueleto común de drawPowerDungeonMenu @0x403c4 (w_pie = 0xc8) y
 * drawSetDungeonMenu @0x40254 (w_pie = 0xf0); solo difieren literales
 * y el ancho del widthbox. */
static void zdm_draw_common(ZoneDungeonMenu *d, const char *titulo,
                            const char *cuerpo, const char *pie,
                            int w_pie)
{
    int cx = d->screen_a;
    int cy = d->screen_b;
    const char *loc_fmt;
    char *tmp = d->tmp_10675c;

    if (d->draw_dark_background) {           /* bl 0x401b4 @0x403ca */
        d->draw_dark_background(d);
        zdm_log(d, "D");
    }
    if (d->draw_game_ui_box) {               /* bl 0x61670 @0x403f2:
                                              * [sp]=[sp,4]=0 */
        d->draw_game_ui_box(d, cx - 0x8c, cy - 0x78, 0x118, 0xf0, 0, 0);
        zdm_log(d, "U%d,%d,%d,%d,0,0", cx - 0x8c, cy - 0x78, 0x118,
                0xf0);
    }
    if (d->grp_set_color) {                  /* pool @0x40500
                                              * (=0xded7de) @0x403f6 */
        d->grp_set_color(d, 0xded7de);
        zdm_log(d, "c%d", 0xded7de);
    }
    if (d->gl_set_font_type) {               /* movs r0,#3 @0x403fc */
        d->gl_set_font_type(d, 3);
        zdm_log(d, "F3");
    }
    if (d->gl_draw_string) {                 /* bl 0x6c414 @0x4040e:
                                              * r1=cx, r2=cy-0x6e, r3=1 */
        d->gl_draw_string(d, titulo, cx, cy - 0x6e, 1);
        zdm_log(d, "d[%s]%d,%d,1", titulo, cx, cy - 0x6e);
    }
    if (d->gl_set_font_type) {               /* movs r0,#1 @0x40412 */
        d->gl_set_font_type(d, 1);
        zdm_log(d, "F1");
    }
    if (d->draw_simple_text) {               /* bl 0x622ac @0x40434:
                                              * r0=cx-0x6e, r1=cy-0x50,
                                              * r3=0xdc, [sp]=2,
                                              * [sp,4]=0, [sp,8]=0xc9ab76
                                              * (pool @0x4050c) */
        d->draw_simple_text(d, cuerpo, cx - 0x6e, cy - 0x50, 0xdc, 2,
                            0, 0xc9ab76);
        zdm_log(d, "T[%s]%d,%d,%d,2,0,%d", cuerpo, cx - 0x6e, cy - 0x50,
                0xdc, 0xc9ab76);
    }
    if (d->gl_set_font_type) {               /* movs r0,#2 @0x40438 */
        d->gl_set_font_type(d, 2);
        zdm_log(d, "F2");
    }
    if (d->grp_set_color) {                  /* pool @0x40510
                                              * (=0xaaaaaa) @0x4043e */
        d->grp_set_color(d, 0xaaaaaa);
        zdm_log(d, "c%d", 0xaaaaaa);
    }
    if (d->grp_draw_box) {                   /* bl 0x69468 @0x40454:
                                              * r0=cx-0x6e, r1=cy+0xf,
                                              * r2=0xdc, r3=0x32,
                                              * [sp]=0, [sp,4]=2 */
        d->grp_draw_box(d, cx - 0x6e, cy + 0xf, 0xdc, 0x32, 0, 2);
        zdm_log(d, "B%d,%d,%d,%d,0,2", cx - 0x6e, cy + 0xf, 0xdc,
                0x32);
    }
    if (d->grp_set_color) {                  /* pool @0x4050c
                                              * (=0xc9ab76) @0x40458 */
        d->grp_set_color(d, 0xc9ab76);
        zdm_log(d, "c%d", 0xc9ab76);
    }
    if (d->get_localized_string)             /* bl 0x1cc74 @0x40462:
                                              * "KEY_STR_60" @0x766da;
                                              * r1 = resultado = fmt de
                                              * la línea 1 @0x40476 */
        loc_fmt = d->get_localized_string(d, d->key_str_60);
    else
        loc_fmt = d->key_str_60;
    if (tmp)                                 /* sprintf blx 0x1ad34
                                              * @0x40476: r2=(s8)
                                              * *0x10ea3d (ldrsb
                                              * @0x40474) */
        sprintf(tmp, loc_fmt ? loc_fmt : "",
                d->g_10ea3d ? *d->g_10ea3d : 0);
    if (d->gl_draw_string) {                 /* bl 0x6c414 @0x40484:
                                              * r1=cx, r2=cy+0x14, r3=1 */
        d->gl_draw_string(d, tmp ? tmp : "", cx, cy + 0x14, 1);
        zdm_log(d, "d[%s]%d,%d,1", tmp ? tmp : "", cx, cy + 0x14);
    }
    if (tmp)                                 /* sprintf blx 0x1ad34
                                              * @0x404a6: "%s: %d"
                                              * @0x75e46 (pool+pc
                                              * @0x404a2), r2 = loc
                                              * ("KEY_STR_1540"
                                              * @0xff404), r3=(s8)
                                              * *0x10ea3c @0x404a0 */
        sprintf(tmp, d->fmt_s_d ? d->fmt_s_d : "%s: %d",
                d->get_localized_string ?
                d->get_localized_string(d, d->key_str_1540) :
                d->key_str_1540,
                d->g_10ea3c ? *d->g_10ea3c : 0);
    if (d->gl_draw_string) {                 /* bl 0x6c414 @0x404b4:
                                              * r1=cx, r2=cy+0x28, r3=1 */
        d->gl_draw_string(d, tmp ? tmp : "", cx, cy + 0x28, 1);
        zdm_log(d, "d[%s]%d,%d,1", tmp ? tmp : "", cx, cy + 0x28);
    }
    if (d->draw_game_ui_width_box) {         /* bl 0x61964 @0x404c6:
                                              * r0=cx, r1=cy+0x4b,
                                              * r2=w_pie, r3=1,
                                              * [sp]=0xf */
        d->draw_game_ui_width_box(d, cx, cy + 0x4b, w_pie, 1, 0xf);
        zdm_log(d, "W%d,%d,%d,1,15", cx, cy + 0x4b, w_pie);
    }
    if (d->grp_set_color) {                  /* pool @0x40500 otra vez
                                              * (=0xded7de) @0x404ca */
        d->grp_set_color(d, 0xded7de);
        zdm_log(d, "c%d", 0xded7de);
    }
    if (d->gl_set_font_type) {               /* movs r0,#3 @0x404d0 */
        d->gl_set_font_type(d, 3);
        zdm_log(d, "F3");
    }
    if (d->gl_draw_string) {                 /* bl 0x6c414 @0x404e2:
                                              * r1=cx, r2=cy+0x50, r3=1 */
        d->gl_draw_string(d, pie, cx, cy + 0x50, 1);
        zdm_log(d, "d[%s]%d,%d,1", pie, cx, cy + 0x50);
    }
    if (d->gl_set_font_type) {               /* movs r0,#2 @0x404e6 */
        d->gl_set_font_type(d, 2);
        zdm_log(d, "F2");
    }
    if (d->draw_cancel_button) {             /* bl 0x60bdc @0x404ec */
        d->draw_cancel_button(d);
        zdm_log(d, "X");
    }
}

void zone_dungeon_menu_draw_power(ZoneDungeonMenu *d)
{
    zdm_draw_common(d, d->key_str_242, d->key_str_58, d->key_str_59,
                    0xc8);
}

void zone_dungeon_menu_draw_set(ZoneDungeonMenu *d)
{
    zdm_draw_common(d, d->key_str_2046, d->key_str_2047,
                    d->key_str_2048, 0xf0);
}

/* esqueleto común de powerDungeonMenuTouch @0x4000c y
 * setDungeonMenuTouch @0x400e0 (gemelas byte a byte; solo cambia la
 * base del pool GOT). */
static void zdm_touch_common(ZoneDungeonMenu *d)
{
    const int *t;
    int r6;
    int t0, t4;
    int v;
    const char *str;

    if (d->get_touch_event) {                /* bl 0x22e24 @0x4000e */
        t = d->get_touch_event(d);
        zdm_log(d, "E");
    } else {
        t = 0;
    }
    r6 = d->ready_touch_press ? d->ready_touch_press(d) : 0;
                                            /* bl 0x22d60 @0x40014 */
    zdm_log(d, "R%d", r6);
    if (r6 != 0)                             /* bne epilogo @0x4001e */
        return;
    t0 = t ? t[0] : 0;                       /* ldr [r5] @0x40026 */
    t4 = t ? t[1] : 0;                       /* ldr [r5,#4] @0x4002a (offset en BYTES) */
    if (d->is_touch_in_box &&
        d->is_touch_in_box(d, t0, t4, d->screen_a - 0x64,
                           d->screen_b + 0x4b, 0xc8, 0x23)) {
                                            /* bl 0x22fac @0x4003e:
                                             * rect OK (CX-0x64, CY+0x4b,
                                             * 0xc8, 0x23) */
        v = d->g_10ea3d ? *d->g_10ea3d : 0;  /* ldrb+sxtb @0x4004e */
        if (v > 0)
            str = d->key_str_61;             /* 0x7669f @0x40058-e */
        else {
            v = d->g_10ea3c ? *d->g_10ea3c : 0;
                                            /* ldrb+sxtb @0x40060-6 */
            if (v > 0)
                str = d->key_str_62;         /* 0x766aa @0x4006c-e */
            else
                str = d->key_str_63;         /* 0x766b5 @0x40080-4 */
        }
        if (d->set_popup_info) {             /* bl 0x2b334 @0x4007a:
                                             * r0=r6(0), r1=-1,
                                             * r3=0xfff9d7, [sp]=-1,
                                             * [sp,4]=4 */
            d->set_popup_info(d, 0, -1, str, 0xfff9d7, -1, 4);
            zdm_log(d, "P0,-1,[%s],%d,-1,4", str, 0xfff9d7);
        }
        return;
    }
    if (d->is_touch_in_box &&
        d->is_touch_in_box(d, t0, t4, d->scrwidth - 0x1f, 0x23, 0x1f,
                           0x1f)) {
                                            /* @0x40098: rect cierre
                                             * (SCRW-0x1f, 0x23, 0x1f,
                                             * 0x1f; ERRATA §7.16.1:
                                             * y = 0x23 heredado de r7) */
        if (d->set_game_play_status) {       /* movs r0,#2 @0x400a0 */
            d->set_game_play_status(d, 2);
            zdm_log(d, "S2");
        }
        if (d->set_game_status_game_playing) {/* movs r0,#1 @0x400a6 */
            d->set_game_status_game_playing(d, 1);
            zdm_log(d, "G1");
        }
        if (d->play) {                       /* bl 0x58a20 @0x400b0:
                                             * r0=0x1b, r1=r7=0x23
                                             * (ERRATA §7.16.1: no
                                             * flag 0) */
            d->play(d, 0x1b, 0x23);
            zdm_log(d, "L27,35");
        }
    }
}

void zone_dungeon_menu_touch_power(ZoneDungeonMenu *d)
{
    zdm_touch_common(d);
}

void zone_dungeon_menu_touch_set(ZoneDungeonMenu *d)
{
    zdm_touch_common(d);
}

/* saveUseFreePowerDungeon @0x49fd8: getCurrentTime 0x47d28 resultado NO
 * usado (quirk u117); copia 12 B de *(0x794a0)=0x10fff0 (ERRATA
 * §7.16.5: no questData 0x110dae) a *(0x799e4)=0x11bbb0 + flag [3]=0;
 * saveJoypad2File 0x49d3c. */
void zone_dungeon_menu_save_use_free(ZoneDungeonMenu *d)
{
    if (d->get_current_time) {               /* bl 0x47d28 @0x49fda */
        d->get_current_time(d);
        zdm_log(d, "t");
    }
    if (d->free_ticket && d->current_time) {
        d->free_ticket[0] = d->current_time[0];
                                            /* ldr/str @0x49fea-ec */
        d->free_ticket[1] = d->current_time[1];
                                            /* @0x49fee-f0 */
        d->free_ticket[2] = d->current_time[2];
                                            /* @0x49ff0-f4 */
        d->free_ticket[3] = 0;               /* movs r2,#0 @0x49ff6-f8 */
    }
    if (d->save_joypad_2_file) {             /* bl 0x49d3c @0x49ffa */
        d->save_joypad_2_file(d);
        zdm_log(d, "s");
    }
}

/* freePigDungeonInfo @0x261dc. */
void zone_dungeon_menu_free_pig(ZoneDungeonMenu *d)
{
    unsigned char *hero = d->hero;
    unsigned short map_id;

    map_id = d->map_id_src ? *d->map_id_src : 0;
                                            /* ldrh @0x261ec */
    if (d->map_id_dst)
        *d->map_id_dst = map_id;             /* strh @0x261f0 */
    if (hero) {
        if (d->pos_x_src)                    /* ldrh/strh @0x26200-202 */
            *(unsigned short *)(hero + 0x92) = *d->pos_x_src;
        if (d->pos_y_src)                    /* @0x2620c-0e */
            *(unsigned short *)(hero + 0x94) = *d->pos_y_src;
    }
    if (d->set_unit_status) {                /* bl 0x58df0 @0x26210:
                                              * r0=hero, r1=0 */
        d->set_unit_status(d, hero, 0);
        zdm_log(d, "u");
    }
    if (d->pig_map_status)
        *d->pig_map_status = 0;              /* strh r5(0) @0x2621a */
    if (d->quest_data)
        *(unsigned short *)((unsigned char *)d->quest_data + 0x14a) = 0;
                                            /* strh [r2,0x14a]
                                             * @0x26224 */
    if (d->last_asked_quest)
        *d->last_asked_quest = 0xa5;         /* movs r0,#0xa5 +
                                              * strh @0x2622a */
    if (d->remove_quest_receive_data) {      /* bl 0x46ca4 @0x2622c:
                                              * r0 = 0xa5 (ERRATA
                                              * §7.16: no 0) */
        d->remove_quest_receive_data(d, 0xa5);
        zdm_log(d, "q165");
    }
    if (d->end_even_play_time) {             /* bl 0x261c8 @0x26230 */
        d->end_even_play_time(d);
        zdm_log(d, "e");
    }
    if (d->set_game_status_game_menu) {      /* adds r0,r5(0) @0x26234 */
        d->set_game_status_game_menu(d, 0);
        zdm_log(d, "m0");
    }
    if (d->set_game_play_status) {           /* movs r0,#2 @0x2623a */
        d->set_game_play_status(d, 2);
        zdm_log(d, "p2");
    }
    if (d->set_game_status_game_playing) {   /* adds r0,r5(0) @0x26240 */
        d->set_game_status_game_playing(d, 0);
        zdm_log(d, "g0");
    }
}
