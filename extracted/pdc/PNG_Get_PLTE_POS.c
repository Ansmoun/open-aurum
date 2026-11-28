// PNG_Get_PLTE_POS @ 0007bec0

int PNG_Get_PLTE_POS(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 8;
  while( true ) {
    iVar2 = param_1 + iVar3;
    iVar1 = (int)*(char *)(iVar2 + 4);
    if ((((iVar1 == 0x50) && (iVar1 = (int)*(char *)(iVar2 + 5), iVar1 == 0x4c)) &&
        (iVar1 = (int)*(char *)(iVar2 + 6), iVar1 == 0x54)) &&
       (iVar2 = (int)*(char *)(iVar2 + 7), iVar2 == 0x45)) break;
    iVar1 = PNG_ReadInt(param_1,iVar3,iVar1,iVar2,param_4);
    iVar3 = iVar3 + iVar1 + 0xc;
  }
  return iVar3;
}

