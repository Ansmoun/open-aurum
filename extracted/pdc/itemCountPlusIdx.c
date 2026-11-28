// itemCountPlusIdx @ 00075144

int itemCountPlusIdx(short *param_1,int param_2,int param_3)

{
  char cVar1;
  
  for (cVar1 = '\0'; cVar1 < param_2; cVar1 = cVar1 + '\x01') {
    if ((*param_1 == param_3) && (param_1[1] < 0x32)) goto LAB_00075172;
    param_1 = param_1 + 0x35;
  }
  cVar1 = searchEmptyIdx();
LAB_00075172:
  return (int)cVar1;
}

