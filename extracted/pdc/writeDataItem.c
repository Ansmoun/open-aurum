// writeDataItem @ 0007370c

void writeDataItem(short *param_1)

{
  int iVar1;
  int iVar2;
  
  writeDataShort((int)*param_1);
  writeDataShort((int)param_1[1]);
  writeDataByte((int)(char)param_1[2]);
  writeDataShort((int)param_1[3]);
  writeDataShort((int)param_1[4]);
  writeDataShort((int)param_1[5]);
  writeDataByte((int)(char)param_1[6]);
  writeDataShort((int)param_1[7]);
  writeDataShort((int)param_1[8]);
  writeDataByte((int)(char)param_1[9]);
  writeDataShort((int)param_1[10]);
  writeDataShort((int)param_1[0xb]);
  writeDataByte((int)(char)param_1[0xc]);
  writeDataByte((int)*(char *)((int)param_1 + 0x19));
  writeDataByte((int)(char)param_1[0xd]);
  writeDataByte((int)*(char *)((int)param_1 + 0x1b));
  writeDataByte((int)(char)param_1[0xe]);
  writeDataByte((int)*(char *)((int)param_1 + 0x1d));
  writeDataShort((int)param_1[0xf]);
  writeDataShort((int)param_1[0x10]);
  writeDataShort((int)param_1[0x11]);
  writeDataShort((int)param_1[0x12]);
  writeDataShort((int)param_1[0x13]);
  writeDataShort((int)param_1[0x14]);
  iVar2 = 0;
  do {
    iVar1 = iVar2 + 0x2a;
    iVar2 = iVar2 + 1;
    writeDataByte((int)*(char *)((int)param_1 + iVar1));
  } while (iVar2 != 0x20);
  return;
}

