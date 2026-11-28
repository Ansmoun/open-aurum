// removeUnitFromGroup @ 00057d78

undefined8 removeUnitFromGroup(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = DAT_00057dd4 + 0x57d84;
  if (param_3 != 0) {
    returnUnitToPool(*(undefined4 *)
                      ((param_1 * 0x28 + param_2) * 4 + *(int *)(iVar5 + DAT_00057dd8)));
  }
  iVar2 = *(int *)(iVar5 + DAT_00057ddc);
  iVar6 = param_2 + param_1 * 0x28;
  cVar1 = *(char *)(iVar2 + param_1);
  iVar4 = 0;
  while( true ) {
    param_2 = param_2 + 1;
    iVar4 = iVar4 + 4;
    if (cVar1 <= param_2) break;
    iVar3 = iVar6 * 4 + *(int *)(iVar5 + DAT_00057dd8);
    *(undefined4 *)(iVar3 + iVar4 + -4) = *(undefined4 *)(iVar3 + iVar4);
  }
  *(char *)(iVar2 + param_1) = cVar1 + -1;
  return CONCAT44((int)cVar1,param_1);
}

