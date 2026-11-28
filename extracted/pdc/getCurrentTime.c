// getCurrentTime @ 00057d28

undefined8 getCurrentTime(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  tm *ptVar1;
  int *piVar2;
  undefined8 uVar3;
  time_t local_c;
  undefined4 uStack_8;
  
  local_c = 0;
  uStack_8 = param_3;
  uVar3 = getCurrentMilliseconds();
  local_c = __aeabi_ldivmod((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),DAT_00057d68,DAT_00057d6c);
  ptVar1 = localtime(&local_c);
  piVar2 = *(int **)(DAT_00057d70 + 0x57d4c);
  *piVar2 = ptVar1->tm_year + DAT_00057d74;
  piVar2[1] = ptVar1->tm_mon + 1;
  piVar2[2] = ptVar1->tm_mday;
  piVar2[3] = ptVar1->tm_hour;
  piVar2[4] = ptVar1->tm_min;
  return CONCAT44(local_c,param_1);
}

