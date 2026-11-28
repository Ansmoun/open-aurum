// readDataUnit @ 0006aace

void readDataUnit(int param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 2) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 4) = uVar2;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 6) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 7) = uVar1;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 8) = uVar2;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 10) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0xb) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0xc) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0xd) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0xe) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0xf) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x10) = uVar1;
  if (*(short *)(param_1 + 4) != -1) {
    loadMyAnim(param_1);
  }
  if (*(short *)(param_1 + 8) != -1) {
    loadMyBody(param_1);
  }
  if (*(char *)(param_1 + 7) != -1) {
    loadMyHead(param_1);
  }
  if (*(char *)(param_1 + 6) != -1) {
    loadMyHelmet(param_1);
  }
  if (*(char *)(param_1 + 10) != -1) {
    loadMySword(param_1);
  }
  if (*(char *)(param_1 + 0xb) != -1) {
    loadMyShield(param_1);
  }
  if (*(char *)(param_1 + 0xc) != -1) {
    loadMyArmor(param_1);
  }
  if (*(char *)(param_1 + 0xd) != -1) {
    loadMyRighthand(param_1);
  }
  if (*(char *)(param_1 + 0xe) != -1) {
    loadMyLefthand(param_1);
  }
  if (*(char *)(param_1 + 0xf) != -1) {
    loadMyBoots(param_1);
  }
  if (*(char *)(param_1 + 0x10) != -1) {
    loadMyEtclayer(param_1);
  }
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x11) = uVar1;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0x1c) = uVar3;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0x20) = uVar3;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0x24) = uVar3;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0x28) = uVar3;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x2c) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x2d) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x2e) = uVar1;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x30) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x6e) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x70) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x72) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x74) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x76) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x78) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x7a) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x7c) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x7e) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x80) = uVar2;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x82) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x83) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x84) = uVar1;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0x88) = uVar3;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0x8c) = uVar3;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x90) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x92) = uVar2;
  uVar2 = readDataShort();
  *(undefined2 *)(param_1 + 0x94) = uVar2;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x96) = uVar1;
  uVar1 = readDataByte();
  *(undefined1 *)(param_1 + 0x97) = uVar1;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0xc0) = uVar3;
  uVar3 = readDataInt();
  *(undefined4 *)(param_1 + 0xc4) = uVar3;
  iVar5 = 0;
  do {
    iVar4 = iVar5 * 0xc;
    iVar5 = iVar5 + 1;
    readDataBuff(param_1 + iVar4 + 0xdc);
  } while (iVar5 != 0xb);
  iVar5 = 0;
  do {
    iVar4 = iVar5 * 0xc;
    iVar5 = iVar5 + 1;
    readDataBuff(param_1 + iVar4 + 0x160);
  } while (iVar5 != 6);
  iVar5 = 0;
  do {
    iVar4 = iVar5 * 0xc;
    iVar5 = iVar5 + 1;
    readDataBuff(param_1 + iVar4 + 0x1a8);
  } while (iVar5 != 4);
  return;
}

