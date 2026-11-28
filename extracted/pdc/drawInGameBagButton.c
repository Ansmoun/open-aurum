// drawInGameBagButton @ 0004ba68

void drawInGameBagButton(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int extraout_r1;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 uVar6;
  int iVar7;
  undefined1 *puVar8;
  int iVar9;
  
  iVar7 = DAT_0004bbcc + 0x4ba74;
  piVar2 = *(int **)(iVar7 + DAT_0004bbd0);
  iVar9 = *piVar2;
  pcVar4 = *(char **)(iVar7 + DAT_0004bbd4);
  iVar3 = (int)*pcVar4;
  if ((iVar3 < 0x70) && (pcVar5 = *(char **)(iVar7 + DAT_0004bbd8), iVar3 - *pcVar5 < 0xb)) {
    GRP_SetAlpha(0x96);
    GRP_SetColor(DAT_0004bbdc);
    GRP_FillBox(iVar9 + -0x8c,4,0x118,0x1a,0,2);
    GRP_SetColor(DAT_0004bbe0);
    __aeabi_idivmod(**(undefined4 **)(iVar7 + DAT_0004bbe4),0xc);
    if (extraout_r1 < 6) {
      iVar3 = extraout_r1 * 0x14;
    }
    else {
      iVar3 = extraout_r1 * -0x14 + 0xf0;
    }
    GRP_SetAlpha(iVar3);
    GRP_DrawBox(iVar9 + -0x8c,4,0x118,0x1a,0,2);
    GRP_DrawSubImage(iVar9 + -0x78,0x11,0x12,0x12,
                     *(undefined4 *)
                      (*(char *)(*(int *)(iVar7 + DAT_0004bbf0) + DAT_0004bbec) * 4 +
                      *(int *)(iVar7 + DAT_0004bbe8)),
                     *(char *)(*(int *)(iVar7 + DAT_0004bbf0) + DAT_0004bbf4) * 0x12,0,4,0);
    GRP_SetColor(DAT_0004bbf8);
    GL_DrawString(DAT_0004bbfc + 0x4bb40,iVar9 + 0x14,9,1);
    if (**(int **)(iVar7 + DAT_0004bc00) == 0) {
      puVar1 = (undefined4 *)getTouchEvent();
      iVar9 = *piVar2;
      iVar3 = readyTouchPress();
      if ((((iVar3 == 0) &&
           (iVar3 = closePointToRect(*puVar1,puVar1[1],iVar9 + -0x8c,4,0x118,0x1e), iVar3 != 0)) &&
          (iVar3 = (int)*pcVar4, iVar3 < 0x70)) && (iVar3 - *pcVar5 < 0xb)) {
        puVar8 = *(undefined1 **)(iVar7 + DAT_0004bc08);
        if (**(int **)(iVar7 + DAT_0004bc04) < 9) {
          uVar6 = 0x1c;
          iVar3 = DAT_0004bc10 + 0x4bbbc;
        }
        else {
          uVar6 = 0x1b;
          iVar3 = DAT_0004bc0c + 0x4bbb2;
        }
        setPopupInfo(0,0xffffffff,iVar3,DAT_0004bc14,0xffffffff,uVar6);
        *puVar8 = 0;
      }
    }
  }
  return;
}

