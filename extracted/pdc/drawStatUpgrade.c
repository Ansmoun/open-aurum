// drawStatUpgrade @ 00040990

void drawStatUpgrade(void)

{
  undefined4 uVar1;
  int iVar2;
  char *__s;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int local_34;
  int local_2c;
  
  iVar4 = DAT_00040c30 + 0x4099c;
  iVar7 = **(int **)(iVar4 + DAT_00040c34);
  iVar6 = **(int **)(iVar4 + DAT_00040c38);
  drawGameUIBox(iVar7 + 10,iVar6 + -0x78,0xdc,0xf0,0,0);
  GRP_SetColor(DAT_00040c3c);
  GL_DrawString(DAT_00040c40 + 0x409d4,iVar7 + 0x42,iVar6 + -0x5d,3);
  GRP_SetColor(DAT_00040c44);
  __s = *(char **)(iVar4 + DAT_00040c48);
  piVar8 = *(int **)(iVar4 + DAT_00040c50);
  sprintf(__s,(char *)(DAT_00040c4c + 0x409e6),*(undefined4 *)(*piVar8 + 0xc0));
  GL_DrawString(__s,iVar7 + 0xc3,iVar6 + -0x5d,4);
  local_34 = iVar6 + -0x43;
  do {
    if (0 < *(int *)(*piVar8 + 0xc0)) {
      GRP_SetScale(3);
      GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar4 + DAT_00040c54) + 0x88),iVar7 + 0xaf,local_34,0
                      ,0,0);
    }
    local_34 = local_34 + 0x26;
  } while (local_34 != iVar6 + 0x55);
  local_2c = iVar6 + -0x45;
  local_34 = 0;
  do {
    GRP_SetScale(3);
    iVar3 = *(int *)(iVar4 + DAT_00040c54);
    GRP_DrawSubImageEX(iVar7 + 0x2b,local_2c,0x14,0x14,*(undefined4 *)(iVar3 + 0x84),local_34,0,0,0,
                       0);
    local_2c = local_2c + 0x26;
    local_34 = local_34 + 0x14;
  } while (local_34 != 0x50);
  GRP_SetColor(DAT_00040c58);
  iVar2 = iVar7 + 0x5a;
  GL_DrawString(DAT_00040c5c + 0x40aae,iVar2,iVar6 + -0x42,0);
  GL_DrawString(DAT_00040c60 + 0x40ac2,iVar2,iVar6 + -0x1c,0);
  GL_DrawString(DAT_00040c64 + 0x40ad8,iVar2,iVar6 + 10,0);
  GL_DrawString(DAT_00040c68 + 0x40ae8,iVar2,iVar6 + 0x30,0);
  if (**(short **)(iVar4 + DAT_00040c6c) < 1) {
    if (**(short **)(iVar4 + DAT_00040c6c) == 0) {
      uVar1 = DAT_00040c74;
      goto LAB_00040b06;
    }
  }
  else {
    uVar1 = DAT_00040c70;
LAB_00040b06:
    GRP_SetColor(uVar1);
  }
  iVar2 = iVar7 + 0xa0;
  sprintf(__s,(char *)(DAT_00040c7c + 0x40b16),(int)**(short **)(iVar4 + DAT_00040c78));
  GL_DrawString(__s,iVar2,iVar6 + -0x42,2);
  if (**(short **)(iVar4 + DAT_00040c80) < 1) {
    if (**(short **)(iVar4 + DAT_00040c80) == 0) {
      uVar1 = DAT_00040c74;
      goto LAB_00040b44;
    }
  }
  else {
    uVar1 = DAT_00040c70;
LAB_00040b44:
    GRP_SetColor(uVar1);
  }
  sprintf(__s,(char *)(DAT_00040c88 + 0x40b52),(int)**(short **)(iVar4 + DAT_00040c84));
  GL_DrawString(__s,iVar2,iVar6 + -0x1c,2);
  if (**(short **)(iVar4 + DAT_00040c8c) < 1) {
    if (**(short **)(iVar4 + DAT_00040c8c) == 0) {
      uVar1 = DAT_00040c74;
      goto LAB_00040b7e;
    }
  }
  else {
    uVar1 = DAT_00040c70;
LAB_00040b7e:
    GRP_SetColor(uVar1);
  }
  sprintf(__s,(char *)(DAT_00040c94 + 0x40b8c),(int)**(short **)(iVar4 + DAT_00040c90));
  GL_DrawString(__s,iVar2,iVar6 + 10,2);
  if (**(short **)(iVar4 + DAT_00040c98) < 1) {
    if (**(short **)(iVar4 + DAT_00040c98) != 0) goto LAB_00040bbc;
    uVar1 = DAT_00040c74;
  }
  else {
    uVar1 = DAT_00040c70;
  }
  GRP_SetColor(uVar1);
LAB_00040bbc:
  sprintf(__s,(char *)(DAT_00040ca0 + 0x40bc6),(int)**(short **)(iVar4 + DAT_00040c9c));
  GL_DrawString(__s,iVar2,iVar6 + 0x30,2);
  puVar5 = (undefined4 *)(iVar3 + 0xc0);
  GRP_DrawImage(*puVar5,iVar7 + 0x49,iVar6 + 0x55,1,0);
  GRP_SetColor(DAT_00040ca4);
  GL_DrawString(DAT_00040ca8 + 0x40c08,iVar7 + 0x49,iVar6 + 0x59,1);
  GRP_DrawImage(*puVar5,iVar7 + 0xa7,iVar6 + 0x55,1,0);
  GL_DrawString(DAT_00040cac + 0x40c28,iVar7 + 0xa7,iVar6 + 0x59,1);
  return;
}

