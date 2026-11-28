// resetJoyPadTouchdata4iPad @ 0005fb5c

void resetJoyPadTouchdata4iPad(void)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  
  iVar5 = *(int *)(DAT_0005fc58 + 0x5fb68);
  piVar2 = (int *)(DAT_0005fc5c + 0x5fb6c);
  puVar4 = (undefined4 *)(DAT_0005fc60 + 0x5fb6e);
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x11c));
  iVar3 = *piVar2;
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 8));
  puVar4 = (undefined4 *)*puVar4;
  *puVar4 = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x11c));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 8));
  puVar4[1] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x78));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x14));
  puVar4[2] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x78));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x14));
  puVar4[3] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x50));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x20));
  puVar4[4] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x50));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x20));
  puVar4[5] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x2c));
  puVar4[6] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x2c));
  puVar4[7] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x38));
  puVar4[8] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x38));
  puVar4[9] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x44));
  puVar4[10] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x44));
  puVar4[0xb] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x50));
  puVar4[0xc] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x50));
  puVar4[0xd] = uVar1;
  uVar1 = GL_GetImageWidth(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x5c));
  puVar4[0xe] = uVar1;
  uVar1 = GL_GetImageHeight(*(undefined4 *)(iVar5 + 0x80));
  uVar1 = calcScaledSize(uVar1,*(undefined4 *)(iVar3 + 0x5c));
  puVar4[0xf] = uVar1;
  return;
}

