// drawGameUIWidthBox @ 00071964

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000719aa) */
/* WARNING: Removing unreachable block (ram,0x000719aa) */

void drawGameUIWidthBox(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       int param_5)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_18;
  undefined4 local_14 [2];
  
  iVar2 = 0;
  if (param_5 - 0xfU < 6) {
    iVar2 = (int)*(char *)(DAT_00071a84 + 0x71987 + (param_5 - 0xfU));
  }
  local_18 = param_2;
  local_14[0] = param_1;
  GRP_SetAlign(local_14,&local_18,param_3,iVar2,param_4);
  puVar1 = *(undefined4 **)(DAT_00071a88 + 0x7199a);
  *(undefined1 *)(puVar1 + 8) = 0;
  puVar1[9] = 0xff;
  puVar1[10] = 0;
  switch(param_5) {
  case 0xf:
    puVar1[2] = 0x3c;
    puVar1[3] = 0x20;
    puVar1[5] = 0x20;
    puVar1[6] = 7;
    uVar3 = 0;
    puVar1[4] = 0x1b;
    puVar1[7] = 0;
    *puVar1 = 0;
    goto LAB_00071a6a;
  case 0x10:
    puVar1[2] = 0x1e;
    puVar1[3] = 0x16;
    puVar1[5] = 0x16;
    puVar1[6] = 6;
    uVar3 = 0;
    puVar1[4] = 0xe;
    puVar1[7] = 0;
    break;
  case 0x11:
    puVar1[2] = 0x14;
    puVar1[3] = 0x14;
    puVar1[5] = 0x14;
    puVar1[6] = 8;
    puVar1[4] = 6;
    puVar1[7] = 0;
    puVar1[1] = 0;
    puVar1[9] = 0xb2;
    *puVar1 = 0x3c;
    uVar3 = DAT_00071a8c;
    goto LAB_00071a28;
  case 0x12:
    puVar1[2] = 0x14;
    puVar1[3] = 0x14;
    puVar1[5] = 0x14;
    puVar1[6] = 8;
    puVar1[7] = 0;
    puVar1[1] = 0;
    puVar1[9] = 0xb2;
    uVar3 = DAT_00071a90;
    puVar1[4] = 6;
    *puVar1 = 0x3c;
LAB_00071a28:
    puVar1[10] = uVar3;
    goto switchD_000719aa_default;
  case 0x13:
    puVar1[2] = 0x1e;
    puVar1[3] = 0x18;
    puVar1[5] = 0x18;
    puVar1[6] = 2;
    puVar1[7] = 0;
    *puVar1 = 0x32;
    puVar1[1] = 0x20;
    puVar1[4] = 0xe;
    puVar1[9] = 100;
    goto switchD_000719aa_default;
  case 0x14:
    puVar1[2] = 0x14;
    puVar1[3] = 0x14;
    puVar1[5] = 0x14;
    puVar1[6] = 3;
    puVar1[7] = 0;
    puVar1[4] = 10;
    uVar3 = 0x1e;
    break;
  default:
    goto switchD_000719aa_default;
  }
  *puVar1 = uVar3;
  uVar3 = 0x20;
LAB_00071a6a:
  puVar1[1] = uVar3;
switchD_000719aa_default:
  drawGameUIBaseWidthBox
            (local_14[0],local_18,param_3,**(undefined4 **)(DAT_00071a94 + 0x71a76),puVar1);
  return;
}

