// resetMapBoard @ 0003366c

void resetMapBoard(int param_1,short param_2,short param_3)

{
  int iVar1;
  
  iVar1 = DAT_00033690;
  *(char *)(param_1 + DAT_0003368c) = (char)param_2;
  *(char *)(param_1 + DAT_00033694) = (char)param_3;
  *(short *)(param_1 + iVar1) = param_2 * 0x12;
  *(short *)(param_1 + DAT_00033698) = param_3 * 0x12;
  clearUnitPosition();
  return;
}

