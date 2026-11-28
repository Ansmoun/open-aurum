// drawGameUIBox @ 00071670

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000716c2) */
/* WARNING: Removing unreachable block (ram,0x000716c2) */

void drawGameUIBox(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                  undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 local_20;
  undefined4 local_1c [2];
  
  puVar4 = (undefined4 *)(DAT_00071770 + 0x7168a);
  local_20 = param_2;
  local_1c[0] = param_1;
  GRP_SetAlign(local_1c,&local_20,param_3,param_4,param_5);
  puVar4 = (undefined4 *)*puVar4;
  puVar4[4] = 10;
  puVar4[5] = 10;
  puVar4[6] = 10;
  puVar4[7] = 10;
  *(undefined1 *)(puVar4 + 8) = 0;
  puVar4[2] = 0x1e;
  puVar4[3] = 0x1e;
  iVar1 = GRP_GetAlpha();
  puVar4[9] = (int)(((uint)(iVar1 * 0xff >> 0x1f) >> 0x1b) + iVar1 * 0xff) >> 5;
  puVar4[10] = 0;
  uVar3 = DAT_0007179c;
  uVar2 = DAT_00071774;
  switch(param_6) {
  case 0:
    *puVar4 = 0;
    puVar4[1] = 0;
    puVar4[10] = uVar2;
    uVar2 = 0xcc;
    goto LAB_00071702;
  case 1:
    *puVar4 = 0x1e;
    puVar4[1] = 0;
    uVar3 = DAT_00071778;
    break;
  case 2:
    *puVar4 = 0x3c;
    puVar4[1] = 0;
    uVar3 = DAT_0007177c;
    break;
  case 3:
    *puVar4 = 0x5a;
    puVar4[1] = 0;
    uVar3 = DAT_00071780;
    break;
  case 4:
    *puVar4 = 0x78;
    puVar4[1] = 0;
    uVar2 = 0x7d;
LAB_00071702:
    puVar4[9] = uVar2;
    goto switchD_000716c2_default;
  case 5:
    *puVar4 = 0x96;
    puVar4[1] = 0;
    uVar3 = DAT_00071784;
    break;
  case 6:
    *puVar4 = 0xb4;
    puVar4[1] = 0;
    uVar3 = DAT_00071788;
    break;
  case 7:
    *puVar4 = 0xd2;
    puVar4[1] = 0;
    uVar3 = DAT_0007178c;
    break;
  case 8:
    *puVar4 = 0xf0;
    puVar4[1] = 0;
    uVar3 = DAT_00071790;
    break;
  case 9:
    *puVar4 = 0x10e;
    puVar4[1] = 0;
    uVar3 = DAT_00071794;
    break;
  case 10:
    *puVar4 = 300;
    puVar4[1] = 0;
    uVar3 = DAT_00071798;
    break;
  case 0xb:
    *puVar4 = 0x14a;
    puVar4[1] = 0;
    break;
  default:
    goto switchD_000716c2_default;
  }
  puVar4[10] = uVar3;
switchD_000716c2_default:
  drawGameUIBase4EdgeBox
            (local_1c[0],local_20,param_3,param_4,
             *(undefined4 *)(*(int *)(DAT_000717a0 + 0x7175c) + 4),puVar4);
  return;
}

