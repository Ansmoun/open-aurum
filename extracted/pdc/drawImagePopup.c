// drawImagePopup @ 0003797c

void drawImagePopup(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  piVar1 = (int *)getPopupInfo();
  puVar2 = (undefined4 *)getPopupArea();
  if (piVar1 + 0x22 != (int *)0x0) {
    drawSimpleBaseBGPopup(puVar2,DAT_00037a68 + 0x3799a);
    if (*piVar1 != -1) {
      GRP_SetColor();
      GL_DrawString(piVar1 + 1,*puVar2,puVar2[3] + 0xf,1);
    }
    iVar4 = puVar2[5];
    iVar3 = puVar2[1];
    uVar5 = *puVar2;
    GRP_SetColor(piVar1[0x21]);
    GL_DrawString(piVar1 + 0x22,uVar5,(iVar4 >> 4) + iVar3 + -0x23,1);
    if ((short)piVar1[0xa2] != -1) {
      uVar5 = *puVar2;
      iVar4 = ((int)puVar2[5] >> 4) + puVar2[1];
      iVar3 = *(int *)(DAT_00037a6c + 0x379f6);
      GRP_DrawImage(*(undefined4 *)(iVar3 + 0x8c),uVar5,iVar4,4,0);
      if ((short)piVar1[0xa2] == 2000) {
        GRP_DrawImage(*(undefined4 *)(iVar3 + 0xac),uVar5,iVar4,4,0);
      }
      else {
        iVar3 = *(int *)(DAT_00037a70 + 0x37a32) + (short)piVar1[0xa2] * 9;
        GRP_DrawSubImage(uVar5,iVar4,0x12,0x12,
                         *(undefined4 *)
                          (*(char *)(iVar3 + 8) * 4 + *(int *)(DAT_00037a74 + 0x37a38)),
                         *(char *)(iVar3 + 3) * 0x12,0,4,0);
      }
    }
  }
  return;
}

