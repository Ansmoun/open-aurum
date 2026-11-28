// drawMapObject @ 00056094

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000565b4) */
/* WARNING: Removing unreachable block (ram,0x000565b4) */

void drawMapObject(int *param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  undefined4 extraout_r1_02;
  undefined4 extraout_r1_03;
  undefined4 extraout_r1_04;
  undefined4 extraout_r1_05;
  undefined4 extraout_r1_06;
  undefined4 extraout_r1_07;
  int extraout_r1_08;
  uint extraout_r1_09;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int local_20;
  
  iVar7 = DAT_00056370 + 0x560a2;
  if (param_1[1] == 0) {
    return;
  }
  param_3 = param_3 + param_1[3];
  iVar2 = *param_1;
  param_2 = param_2 + param_1[2];
  if (iVar2 < 0x31) {
    if ((iVar2 < 0x2e) && (iVar2 != 0x15)) {
      if (0x14 < iVar2) {
        uVar3 = iVar2 - 0x18;
        goto LAB_000560c4;
      }
      goto LAB_000560c8;
    }
  }
  else {
    uVar3 = iVar2 - 0x84;
LAB_000560c4:
    if (1 < uVar3) {
LAB_000560c8:
      if (**(byte **)(iVar7 + DAT_00056374) < 2) {
        drawObjectShadow(param_1[1],param_2,param_3 + -6);
      }
    }
  }
  iVar2 = *param_1;
  if (iVar2 == 0x2e) {
    __aeabi_idivmod(**(int **)(iVar7 + DAT_00056378) + **(int **)(iVar7 + DAT_0005637c),0x18);
    local_20 = __divsi3(extraout_r1,3);
    if (5 < local_20) {
      local_20 = 8 - local_20;
    }
    GRP_SetAlpha(local_20 * -0x1a + 0xff);
    iVar2 = param_1[1];
    param_3 = param_3 + local_20 + 1;
    uVar4 = 0;
LAB_000561e2:
    GRP_DrawImageEX(iVar2,param_2,param_3,uVar4,7,1);
    goto switchD_000565b4_default;
  }
  if (0x2e < iVar2) {
    if (iVar2 == 0x30) {
      if (**(char **)(iVar7 + DAT_00056388) == '\0') {
        return;
      }
      iVar1 = param_1[1];
      uVar8 = 0x4d;
      uVar9 = 0;
      uVar4 = 0x35;
    }
    else {
      iVar1 = param_1[1];
      if (0x2f < iVar2) {
        if (1 < iVar2 - 0x84U) goto LAB_0005628e;
        iVar2 = *(int *)(iVar7 + DAT_0005638c);
        piVar6 = *(int **)(iVar7 + DAT_00056378);
        __aeabi_idivmod(*piVar6,0xc);
        GRP_DrawImage(iVar1,param_2,param_3 + *(int *)((extraout_r1_00 >> 1) * 4 + iVar2),0,0);
        __aeabi_idivmod(*piVar6 + **(int **)(iVar7 + DAT_0005637c),0x28);
        iVar2 = extraout_r1_01;
        if (0x13 < extraout_r1_01) {
          iVar2 = 0x28 - extraout_r1_01;
        }
        GRP_SetAlpha(iVar2 * -5 + 200);
        GRP_SetScale(0xfffffffd);
        param_2 = param_2 + 9;
        param_3 = param_3 + 0xe;
        iVar2 = *(int *)(*(int *)(iVar7 + DAT_00056390) + 0x18);
        goto LAB_000563f2;
      }
      uVar8 = 0x2c;
      uVar9 = 7;
      uVar4 = 0xb;
    }
    goto LAB_00056192;
  }
  iVar1 = param_1[1];
  if (iVar2 == 0x18) {
    drawObjectAnimation(iVar1,param_2,param_3,0xd,0x17,3,0,1);
    uVar3 = **(int **)(iVar7 + DAT_00056378) + **(int **)(iVar7 + DAT_0005637c) & DAT_00056380;
    if ((int)uVar3 < 0) {
      uVar3 = (uVar3 - 1 | 0xfffffffc) + 1;
    }
    if (uVar3 == 3) {
      uVar3 = 1;
    }
    GRP_SetAlpha(uVar3 * -0x32 + 0xff);
    param_2 = param_2 + 6;
    param_3 = param_3 + 0xd;
    iVar2 = *(int *)(*(int *)(iVar7 + DAT_00056384) + 0xdc);
    goto LAB_000563f2;
  }
  if (iVar2 == 0x19) {
    uVar8 = 0x33;
    uVar9 = 7;
    uVar4 = 0x2e;
LAB_00056192:
    drawObjectAnimation(iVar1,param_2,param_3,uVar4,uVar8,3,uVar9,1);
    goto switchD_000565b4_default;
  }
  if (iVar2 == 0x15) {
    uVar8 = 0x3e;
    uVar9 = 0;
    uVar4 = 9;
    goto LAB_00056192;
  }
LAB_0005628e:
  GRP_DrawImage(param_1[1],param_2,param_3,0,0);
  iVar2 = *param_1;
  if (**(char **)(iVar7 + DAT_00056374) == '\x02') {
    if (iVar2 == 0x35) {
      return;
    }
    if (iVar2 < 0x36) {
      if (iVar2 == 5) {
        return;
      }
      if (iVar2 == 10) {
        return;
      }
    }
    else if (iVar2 - 0x4eU < 2) {
      return;
    }
  }
  if (iVar2 == 0x4f) {
    iVar1 = *(int *)(iVar7 + DAT_00056694);
    drawObjectAnimation(*(undefined4 *)(iVar1 + 0xd4),param_2 + 5,param_3 + -0x20,0x19,0x29,3,0,1);
    __aeabi_idivmod(**(int **)(iVar7 + DAT_00056698) + **(int **)(iVar7 + DAT_0005669c),0xc);
    iVar2 = __divsi3(extraout_r1_06,3);
    if (iVar2 == 3) {
      iVar2 = 1;
    }
    GRP_SetAlpha(iVar2 * -0x32 + 0xff);
    iVar2 = *(int *)(iVar1 + 0xdc);
    param_2 = param_2 + 0x12;
    param_3 = param_3 + -2;
LAB_000563f2:
    uVar4 = 4;
    goto LAB_000561e2;
  }
  if (iVar2 < 0x50) {
    piVar6 = *(int **)(iVar7 + DAT_0005637c);
    if (iVar2 == 10) {
      iVar1 = *(int *)(iVar7 + DAT_00056694);
      drawObjectAnimation(*(undefined4 *)(iVar1 + 0xd4),param_2 + 4,param_3 + -0x20,0x19,0x29,3,0,1)
      ;
      __aeabi_idivmod(**(int **)(iVar7 + DAT_00056698) + *piVar6,0xc);
      iVar2 = __divsi3(extraout_r1_03,3);
      if (iVar2 == 3) {
        iVar2 = 1;
      }
      GRP_SetAlpha(iVar2 * -0x32 + 0xff);
      iVar2 = *(int *)(iVar1 + 0xdc);
      param_2 = param_2 + 0x11;
      param_3 = param_3 + -0xc;
    }
    else if (iVar2 < 0xb) {
      if (iVar2 != 5) goto switchD_000565b4_default;
      iVar1 = *(int *)(iVar7 + DAT_00056384);
      drawObjectAnimation(*(undefined4 *)(iVar1 + 0xd8),param_2 + 3,param_3 + -0x1f,0x1a,0x29,3,0,1)
      ;
      __aeabi_idivmod(**(int **)(iVar7 + DAT_00056378) + *piVar6,0xc);
      iVar2 = __divsi3(extraout_r1_02,3);
      if (iVar2 == 3) {
        iVar2 = 1;
      }
      GRP_SetAlpha(iVar2 * -0x32 + 0xff);
      iVar2 = *(int *)(iVar1 + 0xdc);
      param_2 = param_2 + 0x10;
      param_3 = param_3 + -0xb;
    }
    else if (iVar2 == 0x35) {
      iVar1 = *(int *)(iVar7 + DAT_00056694);
      drawObjectAnimation(*(undefined4 *)(iVar1 + 0xd8),param_2 + 4,param_3 + -0x23,0x1a,0x29,3,0,1)
      ;
      __aeabi_idivmod(**(int **)(iVar7 + DAT_00056698) + *piVar6,0xc);
      iVar2 = __divsi3(extraout_r1_04,3);
      if (iVar2 == 3) {
        iVar2 = 1;
      }
      GRP_SetAlpha(iVar2 * -0x32 + 0xff);
      iVar2 = *(int *)(iVar1 + 0xdc);
      param_2 = param_2 + 0x11;
      param_3 = param_3 + -0xf;
    }
    else {
      if (iVar2 != 0x4e) goto switchD_000565b4_default;
      iVar1 = *(int *)(iVar7 + DAT_00056694);
      drawObjectAnimation(*(undefined4 *)(iVar1 + 0xd4),param_2 + 5,param_3 + -0x1d,0x19,0x29,3,0,1)
      ;
      __aeabi_idivmod(**(int **)(iVar7 + DAT_00056698) + *piVar6,0xc);
      iVar2 = __divsi3(extraout_r1_05,3);
      if (iVar2 == 3) {
        iVar2 = 1;
      }
      GRP_SetAlpha(iVar2 * -0x32 + 0xff);
      iVar2 = *(int *)(iVar1 + 0xdc);
      param_2 = param_2 + 0x12;
      param_3 = param_3 + -9;
    }
    goto LAB_000563f2;
  }
  if (iVar2 < 99) {
    if (iVar2 < 0x61) {
      if (iVar2 == 0x58) {
        __aeabi_idivmod(**(int **)(iVar7 + DAT_00056698) + **(int **)(iVar7 + DAT_0005669c),0xc);
        iVar2 = __divsi3(extraout_r1_07,3);
        if (iVar2 == 3) {
          iVar2 = 1;
        }
        GRP_SetAlpha();
        piVar6 = (int *)(*(int *)(iVar7 + DAT_00056694) + 0xe0);
        GRP_DrawImageEX(*piVar6,param_2 + 4,param_3 + 0x25,4,7,1);
        GRP_SetAlpha(iVar2 * -0x32 + 0xff);
        iVar2 = *piVar6;
        param_2 = param_2 + 0x24;
        param_3 = param_3 + 0x16;
        goto LAB_000563f2;
      }
      if (iVar2 != 0x5a) goto switchD_000565b4_default;
      param_2 = param_2 + 0x56;
    }
    else {
      param_2 = param_2 + 0x26;
    }
    drawSmokeAnimation(param_2,param_3);
    goto switchD_000565b4_default;
  }
  if (iVar2 != 99) goto switchD_000565b4_default;
  uVar4 = **(undefined4 **)(iVar7 + DAT_00056698);
  __aeabi_idivmod(uVar4,0x2a);
  if (5 < extraout_r1_08) {
    return;
  }
  __aeabi_idivmod(uVar4,6);
  if (5 < extraout_r1_09) goto switchD_000565b4_default;
  iVar2 = *(int *)(iVar7 + DAT_00056694);
  switch(extraout_r1_09) {
  case 0:
    uVar8 = *(undefined4 *)(iVar2 + 0xec);
    uVar9 = 0x2b;
    param_2 = param_2 + 8;
    param_3 = param_3 + 0x46;
    uVar4 = 6;
    goto LAB_00056680;
  case 1:
    uVar8 = *(undefined4 *)(iVar2 + 0xec);
    uVar9 = 0x31;
    param_2 = param_2 + 8;
    param_3 = param_3 + 0x48;
    uVar4 = 9;
    uVar5 = 8;
    break;
  case 2:
    uVar8 = *(undefined4 *)(iVar2 + 0xec);
    uVar9 = 0x3a;
    param_2 = param_2 + 8;
    param_3 = param_3 + 0x4a;
    uVar4 = 10;
    uVar5 = 6;
    break;
  case 3:
    uVar8 = *(undefined4 *)(iVar2 + 0xec);
    uVar9 = 0;
    param_2 = param_2 + 0x3e;
    param_3 = param_3 + 0x3d;
    uVar4 = 0xe;
    uVar5 = 10;
    break;
  case 4:
    uVar8 = *(undefined4 *)(iVar2 + 0xec);
    uVar5 = 0xe;
    param_2 = param_2 + 0x3e;
    param_3 = param_3 + 0x3e;
    uVar9 = 0xe;
    uVar4 = 0x11;
    break;
  case 5:
    uVar8 = *(undefined4 *)(iVar2 + 0xec);
    uVar9 = 0x1f;
    param_2 = param_2 + 0x45;
    param_3 = param_3 + 0x44;
    uVar4 = 0xc;
LAB_00056680:
    uVar5 = 0xb;
  }
  GRP_DrawSubImage(param_2,param_3,uVar4,uVar5,uVar8,uVar9,0,0,1);
switchD_000565b4_default:
  **(int **)(iVar7 + DAT_0005669c) = **(int **)(iVar7 + DAT_0005669c) + 1;
  return;
}

