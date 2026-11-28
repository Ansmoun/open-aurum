// drawCharEquip @ 00040f54

void drawCharEquip(void)

{
  char *param1;
  int iVar1;
  char *param3;
  int extraout_r1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char *__dest;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int local_40;
  
  iVar7 = DAT_0004114c + 0x40f60;
  drawUnit(**(undefined4 **)(iVar7 + DAT_00041150),0x78,0x91,0);
  iVar8 = 0;
  param1 = (char *)(DAT_00041154 + 0x40f74);
  do {
    if (iVar8 != 4) {
      iVar9 = 0;
      if (iVar8 - 3U < 3) {
        iVar9 = (int)*(char *)(iVar8 + DAT_00041158 + 0x40fc7);
      }
      __aeabi_idivmod(iVar8,3);
      iVar9 = extraout_r1 * 0x29 + 0x43 + iVar9;
      iVar1 = __divsi3(iVar8,3);
      iVar1 = iVar1 * 0x2c;
      iVar2 = iVar1 + 0x50;
      iVar4 = iVar9 + 0xc;
      local_40 = iVar8;
      if (4 < iVar8) {
        local_40 = iVar8 + -1;
      }
      pcVar5 = *(char **)(iVar7 + DAT_0004115c);
      iVar10 = *(int *)(iVar7 + DAT_00041160);
      if (local_40 == *pcVar5) {
        GRP_SetScale(3);
        GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar7 + DAT_00041164) + 0x90),iVar4,iVar2,4,0,0);
        GRP_SetScale(3);
        drawGameUIActiveBox(iVar4,iVar2,0x24,0x24,4,0xc);
        GRP_DrawImage(*(undefined4 *)(*(int *)(iVar7 + DAT_00041168) + 0x18),iVar9 + 0x18,
                      iVar1 + 0x5c,0,0);
        if ((-1 < *(short *)(iVar10 + local_40 * 0x6a)) && (**(int **)(iVar7 + DAT_0004116c) != 1))
        {
          __dest = *(char **)(iVar7 + DAT_00041170);
          iVar6 = (int)*(char *)(iVar10 + *pcVar5 * 0x6a + 0xc);
          iVar3 = iVar10 + *pcVar5 * 0x6a + 0x28;
          if (iVar6 < 1) {
            strcpy(__dest,(char *)(iVar3 + 2));
          }
          else {
            param3 = (char *)getLocalizedString(iVar3 + 2);
            sprintf(__dest,param1,iVar6,param3);
          }
          iVar6 = getImageStringLength(__dest);
          iVar6 = iVar6 + 4;
          iVar3 = -(iVar6 / 2);
          if (iVar9 + iVar3 < 0) {
            iVar9 = iVar6 / 2;
          }
          if (**(int **)(iVar7 + DAT_00041174) < iVar9 + iVar6 / 2) {
            iVar9 = **(int **)(iVar7 + DAT_00041174) + iVar3;
          }
          GRP_SetColor(0);
          GRP_SetAlpha(100);
          GRP_FillBox(iVar9,iVar1 + 0x33,iVar6,0x10,1,1);
          getItemStrColor((int)*(char *)(iVar10 + *pcVar5 * 0x6a + 0x12));
          GRP_SetColor();
          GL_DrawString(__dest,iVar9,iVar1 + 0x35,1);
        }
      }
      if (-1 < *(short *)(iVar10 + local_40 * 0x6a)) {
        GRP_SetScale(3);
        iVar9 = *(int *)(iVar7 + DAT_0004117c) + *(short *)(iVar10 + local_40 * 0x6a) * 9;
        GRP_DrawSubImageEX(iVar4,iVar2,0x12,0x12,
                           *(undefined4 *)
                            (*(char *)(iVar9 + 8) * 4 + *(int *)(iVar7 + DAT_00041178)),
                           *(char *)(iVar9 + 3) * 0x12,0,4,0,0);
      }
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 != 9);
  return;
}

