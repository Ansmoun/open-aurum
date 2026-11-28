// drawQuickSlotPopup @ 0004e324

void drawQuickSlotPopup(void)

{
  int extraout_r1;
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  
  GRP_SetColor(0);
  iVar5 = DAT_0004e468;
  GRP_SetAlpha(200);
  iVar5 = iVar5 + 0x4e33c;
  piVar6 = *(int **)(iVar5 + DAT_0004e46c);
  piVar7 = *(int **)(iVar5 + DAT_0004e470);
  GRP_FillBox(0,0,*piVar6,*piVar7,0,0);
  drawQuickSlot(0,0);
  iVar2 = **(int **)(iVar5 + DAT_0004e474);
  iVar3 = **(int **)(iVar5 + DAT_0004e47c);
  GRP_SetColor(DAT_0004e478);
  GRP_DrawBox(iVar2 + -0x96,iVar3 + -0x28,200,100,0,2);
  drawSimpleText(DAT_0004e480 + 0x4e398,iVar2 + -0x8c,iVar3 + -0x1e,0xb4,2,0,DAT_0004e484);
  __aeabi_idivmod(**(undefined4 **)(iVar5 + DAT_0004e488),5);
  if (extraout_r1 < 3) {
    GRP_SetScale(3);
    if (**(char **)(iVar5 + DAT_0004e48c) == '\x03') {
      iVar1 = **(char **)(iVar5 + DAT_0004e490) * 0x1a;
      uVar4 = *(undefined4 *)
               (*(short *)(iVar1 + *(int *)(iVar5 + DAT_0004e498)) * 4 +
               *(int *)(iVar5 + DAT_0004e494));
      iVar5 = (int)*(short *)(*(int *)(iVar5 + DAT_0004e498) + iVar1 + 2);
    }
    else {
      iVar1 = *(int *)(iVar5 + DAT_0004e4a4) + *(short *)**(undefined4 **)(iVar5 + DAT_0004e49c) * 9
      ;
      uVar4 = *(undefined4 *)(*(char *)(iVar1 + 8) * 4 + *(int *)(iVar5 + DAT_0004e4a0));
      iVar5 = (int)*(char *)(iVar1 + 3);
    }
    GRP_DrawSubImageEX(iVar2 + -0x32,iVar3 + 0x23,0x12,0x12,uVar4,iVar5 * 0x12,0,4,0,0);
  }
  GRP_SetColor(DAT_0004e478);
  GL_DrawString(DAT_0004e4a8 + 0x4e45c,*piVar6 + -0xeb,*piVar7 + -0x24,2);
  drawCancelButton();
  return;
}

