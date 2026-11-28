// drawItemSimpleInfoUsingItemId @ 0003f318

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003f49c) */
/* WARNING: Removing unreachable block (ram,0x0003f49c) */

void drawItemSimpleInfoUsingItemId(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *__dest;
  int iVar7;
  int iVar8;
  
  iVar5 = DAT_0003f564 + 0x3f324;
  iVar4 = *(int *)(iVar5 + DAT_0003f568);
  iVar2 = param_1 * 9;
  iVar6 = iVar4 + iVar2;
  uVar1 = getItemStrColor((int)*(char *)(iVar6 + 1));
  drawButtonInfoWindow2(param_2,param_3,1);
  GRP_DrawSubImage(param_2 + 0x19,param_3 + 0x14,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar6 + 8) * 4 + *(int *)(iVar5 + DAT_0003f56c)),
                   *(char *)(iVar6 + 3) * 0x12,0,0,0);
  GRP_SetColor(uVar1);
  __dest = *(char **)(iVar5 + DAT_0003f570);
  strcpy(__dest,(char *)(param_1 * 0x2d + *(int *)(iVar5 + DAT_0003f574)));
  GL_DrawString(__dest,param_2 + 0x32,param_3 + 0x19,0);
  GRP_SetColor(DAT_0003f578);
  iVar7 = param_2 + 0xf;
  GL_DrawString(*(char *)(iVar2 + iVar4) * 0x1d + *(int *)(iVar5 + DAT_0003f57c),param_2 + 0xcd,
                param_3 + 0x2b,2);
  GRP_SetColor(DAT_0003f578);
  strcpy(__dest,(char *)(*(char *)(iVar6 + 1) * 0x10 + *(int *)(iVar5 + DAT_0003f580)));
  GL_DrawString(__dest,iVar7,param_3 + 0x2b,0);
  iVar2 = checkEquipItem((int)*(char *)(iVar2 + iVar4));
  if (iVar2 == 0) {
    iVar2 = 0;
    if (DAT_0003f5b0 < param_1) {
      iVar2 = param_1 + DAT_0003f5b4;
    }
    drawSimpleText(iVar2 * 0x99 + *(int *)(iVar5 + DAT_0003f5b8),iVar7,param_3 + 0x3d,0xb4,5,0,uVar1
                  );
  }
  else {
    iVar6 = *(int *)(iVar5 + DAT_0003f584);
    iVar8 = iVar6 + param_1 * 0x1a;
    iVar4 = *(int *)(iVar5 + DAT_0003f588);
    iVar2 = *(short *)(iVar8 + 8) * 0x29;
    if (*(short *)(iVar8 + 0xc) == 3) {
      pcVar3 = (char *)getLocalizedString(iVar4 + iVar2);
      sprintf(__dest,(char *)(DAT_0003f590 + 0x3f458),pcVar3,(int)*(short *)(iVar8 + 10),
              (int)*(short *)(iVar8 + 0xe));
    }
    else {
      pcVar3 = (char *)getLocalizedString(iVar4 + iVar2);
      sprintf(__dest,(char *)(DAT_0003f58c + 0x3f43a),pcVar3,(int)*(short *)(iVar8 + 10));
    }
    iVar2 = param_1 * 0x1a;
    GL_DrawString(__dest,iVar7,param_3 + 0x3d,0);
    if (-1 < *(short *)(iVar6 + iVar2)) {
      pcVar3 = (char *)getLocalizedString(iVar4 + *(short *)(iVar6 + iVar2) * 0x29);
      sprintf(__dest,(char *)(DAT_0003f594 + 0x3f48c),pcVar3,(int)*(short *)(iVar6 + iVar2 + 2));
      switch(*(undefined2 *)(iVar6 + iVar2)) {
      case 0x19:
        if (**(short **)(iVar5 + DAT_0003f598) < *(short *)(iVar6 + param_1 * 0x1a + 2)) {
          uVar1 = DAT_0003f5a0;
        }
        else {
          uVar1 = DAT_0003f59c;
        }
        GRP_SetColor(uVar1);
      case 0x1a:
        if (**(short **)(iVar5 + DAT_0003f5a4) < *(short *)(iVar6 + param_1 * 0x1a + 2)) {
          uVar1 = DAT_0003f5a0;
        }
        else {
          uVar1 = DAT_0003f59c;
        }
        GRP_SetColor(uVar1);
      case 0x1b:
        if (**(short **)(iVar5 + DAT_0003f5a8) < *(short *)(iVar6 + param_1 * 0x1a + 2)) {
          uVar1 = DAT_0003f5a0;
        }
        else {
          uVar1 = DAT_0003f59c;
        }
        GRP_SetColor(uVar1);
      case 0x1c:
        if (**(short **)(iVar5 + DAT_0003f5ac) < *(short *)(iVar6 + param_1 * 0x1a + 2)) {
          uVar1 = DAT_0003f5a0;
        }
        else {
          uVar1 = DAT_0003f59c;
        }
        GRP_SetColor(uVar1);
      default:
        GL_DrawString(__dest,iVar7,param_3 + 0x4f,0);
      }
    }
  }
  return;
}

