// drawUnitEffect @ 0006b464

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006b6dc) */
/* WARNING: Removing unreachable block (ram,0x0006b6dc) */

void drawUnitEffect(char *param_1,int param_2,int param_3,uint param_4)

{
  char *pcVar1;
  char *pcVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 extraout_r1;
  int extraout_r1_00;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = DAT_0006b70c + 0x6b472;
  if ((param_4 & 0xff) < 2) {
    return;
  }
  if (((*(short *)(param_1 + 0xa6) == 1) && (param_1[0x12] != '\t')) && (param_1[0x12] != '\n')) {
    drawMonsterBuffIcon(param_1);
  }
  if ((*(short *)(param_1 + 0xa6) == 0) &&
     (*param_1 != *(char *)**(undefined4 **)(iVar9 + DAT_0006b710))) {
    GRP_SetColor(0xff0000);
    GRP_SetColor(0);
    GRP_FillBox(param_2 + -0x10,param_3,0x20,6,0,0);
    GRP_SetColor(DAT_0006b714);
    uVar3 = __divsi3(*(int *)(param_1 + 0x1c) * 0x1e,*(undefined4 *)(param_1 + 0x20));
    GRP_FillBox(param_2 + -0xf,param_3 + 1,uVar3,4,0,0);
    GRP_SetColor(DAT_0006b718);
    uVar3 = __divsi3((int)*(short *)(param_1 + 0x1da) << 5,(int)*(short *)(param_1 + 0x1d8));
    GRP_FillBox(param_2 + -0x10,param_3 + 8,uVar3,2,0,0);
  }
  if (*(short *)(param_1 + 2) == 0x47) {
    __aeabi_idivmod(**(undefined4 **)(iVar9 + DAT_0006b71c),0xc);
    iVar4 = __divsi3(extraout_r1,3);
    if (iVar4 == 3) {
      iVar4 = 1;
    }
    GRP_SetAlpha(iVar4 * -0x32 + 0xff);
    GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar9 + DAT_0006b720) + 0xf4),param_2,param_3 + 5,7,7,1
                   );
  }
  if (param_4 != 0xffffffff) {
    return;
  }
  if (param_1[0x96] != '\x04') {
    if ((param_1[0x96] == '-') && (param_1[0xd4] == '\"')) {
      __aeabi_idivmod((int)param_1[0xd5],3);
      iVar4 = (2 - extraout_r1_00) * 0x1000000 >> 0x18;
      GRP_SetAlpha(iVar4 * -100 + 0xff);
      iVar8 = 0;
      iVar5 = *(int *)(iVar9 + DAT_0006b724);
      GRP_DrawImage(*(undefined4 *)(iVar5 + 0x3c),param_2,param_3 + -0x2d,4,1);
      iVar6 = *(int *)(iVar9 + DAT_0006b728);
      do {
        GRP_SetAlpha(*(undefined4 *)(iVar4 * 0x10 + iVar6 + iVar8 * 4));
        pcVar1 = (char *)(iVar4 * 4 + *(int *)(iVar9 + DAT_0006b72c) + iVar8);
        pcVar2 = (char *)(iVar4 * 4 + *(int *)(iVar9 + DAT_0006b730) + iVar8);
        iVar8 = iVar8 + 1;
        GRP_DrawImage(*(undefined4 *)(iVar5 + 0x40),param_2 + *pcVar1,param_3 + -0x2d + (int)*pcVar2
                      ,4,1);
      } while (iVar8 != 4);
    }
    goto LAB_0006b7b8;
  }
  if (*(short *)(param_1 + 0xa6) == 0) {
    if (((**(short **)(iVar9 + DAT_0006b734) == 1) && (**(short **)(iVar9 + DAT_0006b738) != 3)) &&
       (5 < *(short *)(param_1 + 0xac))) {
      *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(param_1 + 0x20);
      setUnitStatus(param_1);
      **(undefined1 **)(iVar9 + DAT_0006b73c) = 0x12;
    }
    goto LAB_0006b7b8;
  }
  if ((param_1[0x12] == '\n') && (*(int *)(param_1 + 0x14) < 1)) {
    if ((*(int *)(DAT_0006b740 + 0x6b690) == 0) && (*(short *)(param_1 + 0xac) == 2)) {
      *(int *)(DAT_0006b740 + 0x6b690) = 1;
      play(0x1a);
    }
    if (*(short *)(param_1 + 0xac) == 3) {
      *(undefined4 *)(DAT_0006b744 + 0x6b6be) = 0;
      return;
    }
    return;
  }
  iVar4 = getEnemyType(param_1);
  if (iVar4 == 3) {
    if ((int)*(short *)(param_1 + 0xac) - 2U < 4) {
      iVar4 = *(int *)(iVar9 + DAT_0006b724);
      switch(*(short *)(param_1 + 0xac)) {
      case 2:
        GRP_DrawImage(*(undefined4 *)(iVar4 + 0x2c),param_2,param_3 + -0x12,4,1);
        goto switchD_0006b6dc_default;
      case 3:
        GRP_SetScale(10);
        uVar3 = *(undefined4 *)(iVar4 + 0x2c);
        break;
      case 4:
        GRP_SetScale(10);
        uVar3 = *(undefined4 *)(iVar4 + 0x30);
        break;
      case 5:
        GRP_SetScale(10);
        uVar3 = *(undefined4 *)(iVar4 + 0x34);
      }
      GRP_DrawImageEX(uVar3,param_2,param_3 + -0x12,4,0,1);
    }
switchD_0006b6dc_default:
    if ((*(int *)(DAT_0006b7f0 + 0x6b76a) == 0) && (*(short *)(param_1 + 0xac) == 2)) {
      *(int *)(DAT_0006b7f0 + 0x6b76a) = 1;
      play(0x19);
    }
  }
  if ((*(int *)(DAT_0006b7f4 + 0x6b78a) == 0) && (*(short *)(param_1 + 0xac) == 2)) {
    *(int *)(DAT_0006b7f4 + 0x6b78a) = 1;
    play(0x19);
  }
  if (*(short *)(param_1 + 0xac) == 3) {
    *(undefined4 *)(DAT_0006b7f8 + 0x6b7b8) = 0;
  }
LAB_0006b7b8:
  if (param_1[200] != -1) {
    uVar7 = DAT_0006b800 & **(uint **)(iVar9 + DAT_0006b7fc);
    if ((int)uVar7 < 0) {
      uVar7 = (uVar7 - 1 | 0xfffffffc) + 1;
    }
    drawEmoticon((int)param_1[200],param_2 + -9,param_3 + -0x41 + ((int)uVar7 >> 1));
  }
  return;
}

