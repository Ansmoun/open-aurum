// drawNetInputPhoneNumberPopup @ 0004e830

void drawNetInputPhoneNumberPopup(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 local_78 [4];
  undefined4 local_68;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_50;
  undefined4 local_48;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  undefined4 local_28;
  undefined4 local_20;
  
  memset(local_78,0,0x60);
  local_78[0] = 0x31;
  local_78[2] = 0x32;
  local_68 = 0x33;
  local_60 = DAT_0004ea34;
  local_5c = DAT_0004ea38;
  local_58 = 0x34;
  local_50 = 0x35;
  local_48 = 0x36;
  local_40 = DAT_0004ea3c;
  local_3c = DAT_0004ea40;
  local_38 = 0x37;
  local_30 = 0x38;
  local_28 = 0x39;
  local_20 = 0x30;
  iVar1 = getSendGiftPhoneNumberIndex();
  iVar6 = **(int **)(DAT_0004ea44 + 0x4e884);
  iVar7 = **(int **)(DAT_0004ea48 + 0x4e88e);
  drawGameUIBox(iVar6 + -0x5a,iVar7 + -0x34,0xb4,0x69,0,6);
  drawSimpleText(DAT_0004ea4c + 0x4e8bc,iVar6,iVar7 + -0x23,0x8c,5,1,DAT_0004ea50);
  iVar3 = DAT_0004ea5c;
  GRP_FillBorderBox(iVar6 + -0x48,iVar7 + 5,0x91,0x15,DAT_0004ea54,DAT_0004ea58,0,1);
  puVar4 = *(uint **)(iVar3 + 0x4e8ea);
  if (iVar1 < 1) {
    if ((*puVar4 & 4) != 0) goto LAB_0004e946;
    GRP_SetColor(DAT_0004ea64);
    iVar1 = DAT_0004ea6c + 0x4e940;
    uVar2 = 4;
    iVar3 = iVar6;
  }
  else {
    GRP_SetColor(DAT_0004ea60);
    uVar2 = getSendGiftPhoneNumber();
    GL_DrawString(uVar2,iVar6,iVar7 + 0xf,4);
    if ((int)(*puVar4 << 0x1d) < 0) goto LAB_0004e946;
    GRP_SetColor(DAT_0004ea64);
    getSendGiftPhoneNumber();
    iVar3 = getImageStringLength();
    iVar1 = DAT_0004ea68 + 0x4e922;
    uVar2 = 3;
    iVar3 = iVar6 + (iVar3 >> 1);
  }
  GL_DrawString(iVar1,iVar3,iVar7 + 0xf,uVar2);
LAB_0004e946:
  iVar3 = isThisTouchPhone();
  if (iVar3 == 0) {
    drawKeyInfo(0x23,iVar6 + 0x2f,iVar7 + 0x23);
    GRP_SetColor(DAT_0004ea7c);
    GL_DrawString(DAT_0004ea80 + 0x4ea1e,iVar6 + 0x3e,iVar7 + 0x22,0);
  }
  else {
    GRP_SetAlpha(0xcc);
    GRP_SetColor(DAT_0004ea64);
    uVar5 = 0;
    GRP_FillBox(iVar6 + -0x48,iVar7 + 0x26,0x91,0x50,0,2);
    do {
      uVar2 = DAT_0004ea64;
      iVar3 = iVar6 + -0x43 + (uVar5 & 3) * 0x23;
      iVar1 = iVar7 + 0x2b + ((int)uVar5 >> 2) * 0x19;
      GRP_FillBorderBox(iVar3,iVar1,0x1e,0x14,DAT_0004ea74,DAT_0004ea70,0,2);
      GRP_SetColor(uVar2);
      GL_DrawString(local_78 + uVar5 * 2,iVar3 + 0xf,iVar1 + 10,4);
      if (**(uint **)(DAT_0004ea78 + 0x4e9d2) == uVar5) {
        GRP_SetAlpha(0xb4);
        GRP_FillBorderBox(iVar3,iVar1,0x1e,0x14,uVar2,DAT_0004ea70,0,2);
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 != 0xc);
  }
  setPressNumberButton(0xffffffff);
  return;
}

