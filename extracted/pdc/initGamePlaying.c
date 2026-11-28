// initGamePlaying @ 000636c8

void initGamePlaying(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  void *__s;
  undefined2 *puVar8;
  undefined2 *puVar9;
  
  iVar7 = DAT_000639e4 + 0x636d4;
  iVar3 = 0;
  **(undefined1 **)(iVar7 + DAT_000639e8) = 0;
  **(undefined1 **)(iVar7 + DAT_000639ec) = 0xff;
  **(undefined1 **)(iVar7 + DAT_000639f0) = 0;
  **(undefined1 **)(iVar7 + DAT_000639f4) = 0;
  **(undefined2 **)(iVar7 + DAT_000639f8) = 0;
  **(undefined2 **)(iVar7 + DAT_000639fc) = 0;
  **(undefined2 **)(iVar7 + DAT_00063a00) = 0;
  **(undefined2 **)(iVar7 + DAT_00063a04) = 0;
  **(undefined2 **)(iVar7 + DAT_00063a08) = 0;
  iVar2 = *(int *)(iVar7 + DAT_00063a0c);
  do {
    *(undefined1 *)(iVar2 + iVar3) = 1;
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x11);
  iVar2 = 0;
  puVar4 = *(undefined1 **)(iVar7 + DAT_00063a10);
  *puVar4 = 0;
  puVar4[1] = 0;
  **(undefined4 **)(iVar7 + DAT_00063a14) = 0;
  iVar3 = *(int *)(iVar7 + DAT_00063a18);
  do {
    iVar1 = iVar2 * 0x1e0;
    iVar2 = iVar2 + 1;
    returnUnitToPool(iVar1 + iVar3);
  } while (iVar2 != 0x28);
  puVar4 = *(undefined1 **)(iVar7 + DAT_00063a1c);
  iVar3 = 0;
  *puVar4 = 0;
  puVar4[1] = 0;
  puVar4[2] = 0;
  **(undefined2 **)(iVar7 + DAT_00063a20) = 0;
  iVar1 = *(int *)(iVar7 + DAT_00063a24);
  iVar2 = *(int *)(iVar7 + DAT_00063a28);
  do {
    *(undefined2 *)(iVar3 + iVar1) = 0;
    *(undefined2 *)(iVar2 + iVar3) = 0xffff;
    iVar3 = iVar3 + 2;
  } while (iVar3 != 0x14e);
  iVar3 = 0;
  iVar2 = *(int *)(iVar7 + DAT_00063a2c);
  do {
    puVar8 = (undefined2 *)(iVar3 + iVar2);
    iVar3 = iVar3 + 2;
    *puVar8 = 0;
  } while (iVar3 != 0x140);
  iVar3 = 0;
  iVar2 = *(int *)(iVar7 + DAT_00063a30);
  do {
    puVar4 = (undefined1 *)(iVar3 + iVar2);
    iVar3 = iVar3 + 1;
    *puVar4 = 0;
  } while (iVar3 != 0x1e);
  **(undefined1 **)(iVar7 + DAT_00063a34) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a38) = 0x20;
  iVar2 = DAT_00063a40;
  iVar1 = 0;
  iVar3 = *(int *)(iVar7 + DAT_00063a3c);
  do {
    *(undefined2 *)(iVar3 + iVar1) = 0xffff;
    iVar1 = iVar1 + 0x6a;
  } while (iVar1 != iVar2);
  iVar3 = 0;
  **(undefined1 **)(iVar7 + DAT_00063a44) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a48) = 0x20;
  iVar2 = *(int *)(iVar7 + DAT_00063a4c);
  do {
    *(undefined2 *)(iVar2 + iVar3) = 0xffff;
    iVar3 = iVar3 + 0x6a;
  } while (iVar3 != 0xd40);
  iVar3 = 0;
  **(undefined1 **)(iVar7 + DAT_00063a50) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a54) = 0x30;
  iVar2 = *(int *)(iVar7 + DAT_00063a58);
  do {
    *(undefined2 *)(iVar2 + iVar3) = 0xffff;
    iVar3 = iVar3 + 0x6a;
  } while (iVar3 != 0x27c0);
  iVar2 = 0;
  **(undefined1 **)(iVar7 + DAT_00063a5c) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a60) = 0x10;
  iVar3 = *(int *)(iVar7 + DAT_00063a64);
  do {
    *(undefined2 *)(iVar3 + iVar2) = 0xffff;
    iVar2 = iVar2 + 0x6a;
  } while (iVar2 != 0x1a80);
  iVar3 = 0;
  **(undefined1 **)(iVar7 + DAT_00063a68) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a6c) = 8;
  puVar8 = *(undefined2 **)(iVar7 + DAT_00063a74);
  **(undefined1 **)(iVar7 + DAT_00063a70) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a78) = 3;
  puVar9 = *(undefined2 **)(iVar7 + DAT_00063a7c);
  *puVar9 = 0xffff;
  puVar9[0x6a] = 0xffff;
  puVar9[0x35] = 0xffff;
  **(undefined1 **)(iVar7 + DAT_00063a80) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a84) = 0x20;
  iVar2 = *(int *)(iVar7 + DAT_00063a88);
  do {
    *(undefined2 *)(iVar2 + iVar3) = 0xffff;
    iVar3 = iVar3 + 0x6a;
  } while (iVar3 != 0xd40);
  iVar2 = 0;
  **(undefined1 **)(iVar7 + DAT_00063a8c) = 0;
  **(undefined1 **)(iVar7 + DAT_00063a90) = 0x20;
  iVar3 = *(int *)(iVar7 + DAT_00063a94);
  do {
    *(undefined2 *)(iVar3 + iVar2) = 0xffff;
    iVar2 = iVar2 + 0x6a;
  } while (iVar2 != 0xd40);
  puVar9 = *(undefined2 **)(iVar7 + DAT_00063a98);
  *puVar8 = 0xffff;
  *puVar9 = 0x32;
  puVar8[0x35] = 0xffff;
  puVar8[0x6a] = 0xffff;
  puVar8[0x9f] = 0xffff;
  puVar8[0xd4] = 0xffff;
  *(undefined2 *)((int)puVar8 + DAT_00063a9c) = 0xffff;
  puVar8[0x13e] = 0xffff;
  *(undefined2 *)((int)puVar8 + DAT_00063aa0) = 0xffff;
  **(undefined1 **)(iVar7 + DAT_00063aa4) = 0xff;
  puVar5 = *(undefined1 **)(iVar7 + DAT_00063aa8);
  puVar4 = puVar5 + 0x50;
  do {
    *puVar5 = 0;
    *(undefined2 *)(puVar5 + 2) = 0xffff;
    *(undefined2 *)(puVar5 + 6) = 0;
    puVar5 = puVar5 + 10;
  } while (puVar5 != puVar4);
  setInvenCooltimeCounter(0);
  **(undefined1 **)(iVar7 + DAT_00063aac) = 0xff;
  iVar2 = 0;
  puVar4 = *(undefined1 **)(iVar7 + DAT_00063ab0);
  do {
    puVar5 = puVar4 + iVar2;
    iVar2 = iVar2 + 1;
    *puVar5 = 0;
    iVar3 = DAT_00063ab4;
  } while (iVar2 != 9);
  *puVar4 = 1;
  iVar3 = *(int *)(iVar7 + iVar3);
  iVar1 = 0;
  iVar2 = *(int *)(iVar7 + DAT_00063ab8);
  do {
    *(undefined1 *)(iVar1 + iVar2) = 0;
    puVar4 = (undefined1 *)(iVar1 + iVar3);
    iVar1 = iVar1 + 1;
    *puVar4 = 0;
  } while (iVar1 != 0x62);
  puVar4 = *(undefined1 **)(iVar7 + DAT_00063abc);
  *puVar4 = 0xff;
  puVar4[1] = 0xff;
  puVar4[2] = 0xff;
  puVar4[3] = 0xff;
  puVar4[4] = 0xff;
  puVar4[5] = 0xff;
  puVar5 = *(undefined1 **)(iVar7 + DAT_00063ac0);
  puVar4 = puVar5 + 0x12;
  do {
    puVar5[2] = 0;
    puVar5[1] = 0;
    *puVar5 = 0;
    puVar5 = puVar5 + 3;
  } while (puVar5 != puVar4);
  **(undefined1 **)(iVar7 + DAT_00063ac4) = 0xff;
  iVar3 = 0;
  iVar2 = *(int *)(iVar7 + DAT_00063ac8);
  do {
    puVar4 = (undefined1 *)(iVar3 + iVar2);
    iVar3 = iVar3 + 1;
    *puVar4 = 0;
  } while (iVar3 != 0x22);
  iVar3 = 0;
  iVar2 = *(int *)(iVar7 + DAT_00063acc);
  do {
    *(undefined2 *)(iVar2 + iVar3) = 0xffff;
    iVar3 = iVar3 + 2;
  } while (iVar3 != 0x62);
  puVar6 = *(undefined4 **)(iVar7 + DAT_00063ad0);
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6[4] = 0;
  endEvenPlayTime();
  puVar4 = (undefined1 *)getCashDungeonPlayStruct();
  iVar2 = DAT_00063ad4;
  *puVar4 = 0;
  **(undefined1 **)(iVar7 + iVar2) = 0;
  **(undefined1 **)(iVar7 + DAT_00063ad8) = 0xff;
  setHeroCharSetNumber();
  clearAllUiEffects();
  resetJoyPad4iPad();
  **(undefined4 **)(iVar7 + DAT_00063adc) = 0;
  **(undefined4 **)(iVar7 + DAT_00063ae0) = 0;
  **(undefined2 **)(iVar7 + DAT_00063ae4) = 0xffff;
  **(undefined4 **)(iVar7 + DAT_00063ae8) = 0;
  **(undefined2 **)(iVar7 + DAT_00063aec) = 0;
  **(undefined2 **)(iVar7 + DAT_00063af0) = 0;
  **(undefined2 **)(iVar7 + DAT_00063af4) = 0;
  **(undefined1 **)(iVar7 + DAT_00063af8) = 0;
  __s = *(void **)(iVar7 + DAT_00063afc);
  memset(__s,0,0x44);
  *(undefined4 *)((int)__s + 0x40) = 0xffffffff;
  return;
}

