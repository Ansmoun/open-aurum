// clearFieldAllUnit @ 00057a54

undefined8 clearFieldAllUnit(int param_1,undefined4 param_2)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_20;
  
  cVar1 = '\x01' - (param_1 == 0);
  iVar3 = *(int *)(DAT_00057aac + 0x57a62);
  iVar5 = 0;
  local_20 = CONCAT31((int3)((uint)param_1 >> 8),cVar1);
  do {
    if ((iVar5 != 0) || (cVar1 != '\0')) {
      iVar4 = *(int *)(DAT_00057ab0 + 0x57a8a);
      for (iVar6 = 0; pcVar2 = (char *)(iVar5 + iVar4), iVar6 < *pcVar2; iVar6 = iVar6 + 1) {
        returnUnitToPool(*(undefined4 *)(iVar3 + iVar6 * 4));
      }
      *pcVar2 = '\0';
    }
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 0xa0;
  } while (iVar5 != 3);
  **(undefined4 **)(DAT_00057ab4 + 0x57aa8) = 0;
  return CONCAT44(param_2,local_20);
}

