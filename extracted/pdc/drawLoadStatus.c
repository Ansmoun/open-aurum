// drawLoadStatus @ 00032a00

void drawLoadStatus(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  
  iVar5 = DAT_00032aec;
  GRP_SetColor(0);
  iVar5 = iVar5 + 0x32a12;
  piVar4 = *(int **)(iVar5 + DAT_00032af4);
  GRP_FillBox(0,0,**(undefined4 **)(iVar5 + DAT_00032af0),*piVar4,0,0);
  GRP_SetScale(10);
  GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar5 + DAT_00032af8) + 0x60),0xffffffc4,*piVar4 + -0x3c,
                  3,0,0);
  iVar3 = *piVar4;
  piVar6 = *(int **)(iVar5 + DAT_00032afc);
  iVar2 = *piVar6;
  GRP_SetColor(DAT_00032b00);
  GRP_DrawBox(iVar2 + -0x60,iVar3 + -0x18,0xb4,8,0,1);
  iVar2 = *piVar6;
  iVar3 = *piVar4;
  GRP_SetColor(DAT_00032b04);
  uVar1 = __divsi3(**(char **)(iVar5 + DAT_00032b08) * 0xb0,(int)**(char **)(iVar5 + DAT_00032b0c));
  GRP_FillBox(iVar2 + -0x5e,iVar3 + -0x16,uVar1,4,0,1);
  GL_SetFontType(3);
  drawSimpleText(**(char **)(iVar5 + DAT_00032b10) * 0x83 + *(int *)(iVar5 + DAT_00032b14),*piVar6,
                 **(int **)(iVar5 + DAT_00032b18) + -0x19,0xdc,5,1,DAT_00032b1c);
  GL_SetFontType(2);
  return;
}

