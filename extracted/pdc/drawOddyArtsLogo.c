// drawOddyArtsLogo @ 00038e3c

void drawOddyArtsLogo(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  
  iVar3 = DAT_00038ec4;
  GRP_SetColor(DAT_00038ec0);
  iVar3 = iVar3 + 0x38e4e;
  GRP_FillBox(0,0,**(undefined4 **)(iVar3 + DAT_00038ec8),**(undefined4 **)(iVar3 + DAT_00038ecc),0,
              0);
  GRP_SetAlpha((int)**(short **)(iVar3 + DAT_00038ed0));
  uVar5 = **(undefined4 **)(iVar3 + DAT_00038ed4);
  uVar2 = **(undefined4 **)(iVar3 + DAT_00038ed8);
  puVar4 = *(undefined4 **)(iVar3 + DAT_00038edc);
  iVar3 = GL_GetImageWidth(*puVar4);
  iVar1 = GL_GetImageHeight(*puVar4);
  GRP_DrawSubImage(uVar5,uVar2,iVar3 + -1,iVar1 + -1,*puVar4,0,0,4,0);
  iVar3 = handleLogo(2000);
  if (iVar3 != 0) {
    setLoadType(0);
  }
  return;
}

