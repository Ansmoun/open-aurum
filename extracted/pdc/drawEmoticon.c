// drawEmoticon @ 000699bc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000699dc) */
/* WARNING: Removing unreachable block (ram,0x000699dc) */

void drawEmoticon(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_r1;
  int extraout_r1_00;
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = DAT_00069a64 + 0x699ca;
  if (param_1 == -1) {
    return;
  }
  iVar1 = *(int *)(param_1 * 4 + *(int *)(iVar2 + DAT_00069a68));
  if (iVar1 == 0) {
    return;
  }
  switch(param_1) {
  case 0:
  case 1:
    GRP_DrawImage(iVar1,param_2,param_3,0,0);
    return;
  case 2:
  case 6:
  case 7:
    uVar3 = DAT_00069a70 & **(uint **)(iVar2 + DAT_00069a6c);
    if ((int)uVar3 < 0) {
      uVar3 = (uVar3 - 1 | 0xfffffffe) + 1;
    }
    iVar2 = uVar3 * 0x11;
    break;
  case 3:
  case 4:
  case 8:
    __aeabi_idivmod(**(undefined4 **)(iVar2 + DAT_00069a6c),3,DAT_00069a6c,
                    *(undefined4 **)(iVar2 + DAT_00069a6c),iVar1);
    iVar2 = extraout_r1_00 * 0x11;
    break;
  case 5:
    __aeabi_idivmod(**(undefined4 **)(iVar2 + DAT_00069a6c),0xf,DAT_00069a6c,
                    *(undefined4 **)(iVar2 + DAT_00069a6c),iVar1);
    iVar2 = __divsi3(extraout_r1,5);
    iVar2 = iVar2 * 0x11;
    break;
  default:
    goto switchD_000699dc_default;
  }
  GRP_DrawSubImage(param_2,param_3,0x11,0xf,iVar1,iVar2,0,0,0);
switchD_000699dc_default:
  return;
}

