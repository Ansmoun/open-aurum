// getCrystalSocketCount @ 0007436c

int getCrystalSocketCount(short *param_1)

{
  short *psVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  
  if ((param_1 == (short *)0x0) ||
     (iVar3 = checkEquipItem((int)*(char *)(*param_1 * 9 + *(int *)(DAT_000743b0 + 0x7437c))),
     iVar3 == 0)) {
    iVar3 = -1;
  }
  else {
    psVar1 = param_1 + 2;
    iVar3 = 0;
    for (iVar4 = 0; iVar4 < (char)*psVar1; iVar4 = iVar4 + 1) {
      psVar2 = param_1 + 3;
      param_1 = param_1 + 1;
      iVar3 = iVar3 - (~(int)*psVar2 >> 0x1f);
    }
  }
  return iVar3;
}

