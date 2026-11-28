// drawMyInventoryOnMenu @ 00041ca4

undefined8 drawMyInventoryOnMenu(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  char *pcVar7;
  
  iVar4 = DAT_00041de4;
  GRP_SetColor(DAT_00041de8);
  GRP_FillBox(0x76,0x1e,0x7a,0x1d,0,3,param_3);
  iVar4 = *(int *)(iVar4 + 0x41cbe);
  GRP_DrawImage(*(undefined4 *)(iVar4 + 0x70),0x85,0x2c,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar4 + 0xa0),0xb2,0x2c,4,1);
  GRP_DrawImage(*(undefined4 *)(iVar4 + 0xbc),0xdf,0x2c,4,1);
  GRP_SetColor(DAT_00041de8);
  GRP_FillBox(0x10,0x1e,0x1e,0x1d,0,3);
  GRP_DrawImage(*(undefined4 *)(iVar4 + 0x88),0x1f,0x2c,4,1);
  GRP_SetColor(DAT_00041dec);
  GRP_FillBox(6,0x3b,0x46,0x10,0,1);
  GRP_SetColor(DAT_00041df0);
  puVar6 = (undefined4 *)(DAT_00041df4 + 0x41d4e);
  GL_DrawString(DAT_00041df8 + 0x41d4a,0x29,0x43,4);
  pcVar7 = (char *)*puVar6;
  cVar1 = *pcVar7;
  if (cVar1 == '\x01') {
    uVar2 = *(undefined4 *)(iVar4 + 0xa4);
    uVar3 = 0xb2;
  }
  else if (cVar1 == '\x02') {
    uVar2 = *(undefined4 *)(iVar4 + 0xc0);
    uVar3 = 0xdf;
  }
  else {
    if (cVar1 != '\0') goto LAB_00041d86;
    uVar2 = *(undefined4 *)(iVar4 + 0x74);
    uVar3 = 0x85;
  }
  GRP_DrawImage(uVar2,uVar3,0x2c,4,1);
LAB_00041d86:
  iVar5 = *(int *)(DAT_00041dfc + 0x41d90);
  iVar4 = getImageStringLength(*pcVar7 * 0x10 + iVar5);
  GRP_SetColor(DAT_00041dec);
  uVar2 = 0;
  uVar3 = 1;
  GRP_FillBox((*pcVar7 * 0x2d + 0x85) - (iVar4 >> 1),0x3b,iVar4,0x10);
  GRP_SetColor(DAT_00041df0);
  GL_DrawString(*pcVar7 * 0x10 + iVar5,*pcVar7 * 0x2d + 0x85,0x43,4);
  drawMyInventory(0x1e,0x5f);
  return CONCAT44(uVar3,uVar2);
}

