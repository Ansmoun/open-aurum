// checkReturnKey @ 00070b88

bool checkReturnKey(void)

{
  int iVar1;
  int *piVar2;
  bool bVar3;
  
  bVar3 = true;
  piVar2 = *(int **)(DAT_00070bd0 + 0x70b92);
  if ((((*piVar2 != 3) && (iVar1 = getPopupType(), iVar1 != 0x14)) && (bVar3 = false, *piVar2 == 2))
     && (**(char **)(DAT_00070bd4 + 0x70bae) == '\x01')) {
    bVar3 = *(char *)(**(int **)(DAT_00070bd8 + 0x70bc0) + 0x96) == '\v';
  }
  return bVar3;
}

