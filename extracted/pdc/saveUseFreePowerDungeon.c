// saveUseFreePowerDungeon @ 00059fd8

void saveUseFreePowerDungeon(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  getCurrentTime();
  puVar1 = *(undefined4 **)(DAT_0005a000 + 0x59fe6);
  puVar3 = *(undefined4 **)(DAT_0005a004 + 0x59fea);
  *puVar3 = *puVar1;
  uVar2 = puVar1[2];
  puVar3[1] = puVar1[1];
  puVar3[2] = uVar2;
  puVar3[3] = 0;
  saveJoypad2File();
  return;
}

