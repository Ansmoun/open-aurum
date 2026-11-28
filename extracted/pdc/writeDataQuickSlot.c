// writeDataQuickSlot @ 00059458

void writeDataQuickSlot(char *param_1)

{
  writeDataByte((int)*param_1);
  writeDataShort((int)*(short *)(param_1 + 2));
  return;
}

