// writeDataUnit @ 0006a8f6

void writeDataUnit(int param_1)

{
  int iVar1;
  int iVar2;
  
  writeDataShort((int)*(short *)(param_1 + 2));
  writeDataShort((int)*(short *)(param_1 + 4));
  writeDataByte((int)*(char *)(param_1 + 6));
  writeDataByte((int)*(char *)(param_1 + 7));
  writeDataShort((int)*(short *)(param_1 + 8));
  writeDataByte((int)*(char *)(param_1 + 10));
  writeDataByte((int)*(char *)(param_1 + 0xb));
  writeDataByte((int)*(char *)(param_1 + 0xc));
  writeDataByte((int)*(char *)(param_1 + 0xd));
  writeDataByte((int)*(char *)(param_1 + 0xe));
  writeDataByte((int)*(char *)(param_1 + 0xf));
  writeDataByte((int)*(char *)(param_1 + 0x10));
  writeDataByte((int)*(char *)(param_1 + 0x11));
  writeDataInt(*(undefined4 *)(param_1 + 0x1c));
  writeDataInt(*(undefined4 *)(param_1 + 0x20));
  writeDataInt(*(undefined4 *)(param_1 + 0x24));
  writeDataInt(*(undefined4 *)(param_1 + 0x28));
  writeDataByte((int)*(char *)(param_1 + 0x2c));
  writeDataByte((int)*(char *)(param_1 + 0x2d));
  writeDataByte((int)*(char *)(param_1 + 0x2e));
  writeDataShort((int)*(short *)(param_1 + 0x30));
  writeDataShort((int)*(short *)(param_1 + 0x6e));
  writeDataShort((int)*(short *)(param_1 + 0x70));
  writeDataShort((int)*(short *)(param_1 + 0x72));
  writeDataShort((int)*(short *)(param_1 + 0x74));
  writeDataShort((int)*(short *)(param_1 + 0x76));
  writeDataShort((int)*(short *)(param_1 + 0x78));
  writeDataShort((int)*(short *)(param_1 + 0x7a));
  writeDataShort((int)*(short *)(param_1 + 0x7c));
  writeDataShort((int)*(short *)(param_1 + 0x7e));
  writeDataShort((int)*(short *)(param_1 + 0x80));
  writeDataByte((int)*(char *)(param_1 + 0x82));
  writeDataByte((int)*(char *)(param_1 + 0x83));
  writeDataByte((int)*(char *)(param_1 + 0x84));
  writeDataInt(*(undefined4 *)(param_1 + 0x88));
  writeDataInt(*(undefined4 *)(param_1 + 0x8c));
  writeDataShort((int)*(short *)(param_1 + 0x90));
  writeDataShort((int)*(short *)(param_1 + 0x92));
  writeDataShort((int)*(short *)(param_1 + 0x94));
  writeDataByte((int)*(char *)(param_1 + 0x96));
  writeDataByte((int)*(char *)(param_1 + 0x97));
  writeDataInt(*(undefined4 *)(param_1 + 0xc0));
  writeDataInt(*(undefined4 *)(param_1 + 0xc4));
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0xc;
    iVar2 = iVar2 + 1;
    writeDataBuff(param_1 + iVar1 + 0xdc);
  } while (iVar2 != 0xb);
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0xc;
    iVar2 = iVar2 + 1;
    writeDataBuff(param_1 + iVar1 + 0x160);
  } while (iVar2 != 6);
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0xc;
    iVar2 = iVar2 + 1;
    writeDataBuff(param_1 + iVar1 + 0x1a8);
  } while (iVar2 != 4);
  return;
}

