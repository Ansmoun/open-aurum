// drawGameUICashItemBox @ 0002fcf4

void drawGameUICashItemBox(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  char *__s;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  int local_2c;
  
  iVar6 = DAT_0002ff0c + 0x2fd06;
  iVar1 = getCashItemListTempStruct();
  if (iVar1 == 0) {
    return;
  }
  iVar1 = getCashItemListTempStruct();
  iVar1 = *(int *)(param_5 * 4 + iVar1);
  drawGameUIBox(param_1,param_2,param_3,param_4,0,0xb);
  GRP_SetColor(DAT_0002ff10);
  GRP_FillBox(param_1 + 3,param_2 + 3,0x12,0x12,0,2);
  local_2c = param_2 + 0xc;
  iVar1 = iVar1 * 9 + *(int *)(iVar6 + DAT_0002ff14);
  GRP_DrawSubImage(param_1 + 0xc,local_2c,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar1 + 8) * 4 + *(int *)(iVar6 + DAT_0002ff18)),
                   *(char *)(iVar1 + 3) * 0x12,0,4,0);
  iVar1 = getCashItemListTempStruct();
  iVar3 = (param_5 + 0x1e) * 4;
  __s = *(char **)(iVar6 + DAT_0002ff1c);
  if (1 < *(int *)(iVar3 + iVar1)) {
    iVar1 = getCashItemListTempStruct();
    uVar2 = *(undefined4 *)(iVar3 + iVar1);
    GRP_DrawSubImage(param_1 + 0x18,param_2 + 0xe,5,6,
                     *(undefined4 *)(*(int *)(iVar6 + DAT_0002ff20) + 0xf8),0x22,0x1c,3,0);
    GRP_SetColor(DAT_0002ff24);
    sprintf(__s,(char *)(DAT_0002ff28 + 0x2fde6),uVar2);
    GL_DrawString(__s,param_1 + 0x21,param_2 + 0xd,3);
  }
  iVar1 = getNetworkStruct();
  if (*(char *)(iVar1 + 2) == '\x03') {
    uVar2 = 0xd;
    uVar4 = *(undefined4 *)(*(int *)(iVar6 + DAT_0002ff20) + 0xf8);
    uVar7 = 0xf;
    uVar5 = 0xd;
  }
  else {
    if (*(char *)(iVar1 + 2) != '\x05') {
      local_2c = 0;
      goto LAB_0002fe60;
    }
    uVar2 = 0x10;
    uVar4 = *(undefined4 *)(*(int *)(iVar6 + DAT_0002ff20) + 0xf8);
    uVar7 = 0;
    uVar5 = 0xf;
  }
  GRP_DrawSubImage(param_1 + param_3 + -0x27,local_2c,uVar2,uVar5,uVar4,0x29,uVar7,4,1);
LAB_0002fe60:
  GRP_SetColor(DAT_0002ff2c);
  iVar1 = getCashItemListTempStruct();
  sprintf(__s,(char *)(DAT_0002ff30 + 0x2fe78),*(undefined4 *)((param_5 + 0x3c) * 4 + iVar1));
  GL_DrawString(__s,param_1 + param_3 + -0x12,local_2c,4);
  iVar1 = getCashItemListTempStruct();
  if (0 < *(int *)((param_5 + 0x5a) * 4 + iVar1)) {
    GRP_DrawSubImage(param_1 + 0x1d,param_2,0x22,0x12,
                     *(undefined4 *)(*(int *)(iVar6 + DAT_0002ff20) + 0xf8),0,0x16,4,1);
  }
  GRP_SetColor(DAT_0002ff34);
  GRP_FillBox(param_1 + 3,param_2 + param_4 + -0x13,param_3 + -6,0x10,0,2);
  GRP_SetColor(DAT_0002ff38);
  iVar1 = getCashItemListTempStruct();
  GL_DrawString(iVar1 + (param_5 + 0xf) * 0x20,param_1 + (param_3 >> 1),param_2 + param_4 + -0xb,4);
  return;
}

