// checkEmptySocketItem @ 00074320

undefined4 checkEmptySocketItem(short *param_1)

{
  int iVar1;
  short *psVar2;
  
  if (((param_1 != (short *)0x0) && (-1 < *param_1)) &&
     (iVar1 = checkEquipItem((int)*(char *)(*param_1 * 9 + *(int *)(DAT_00074368 + 0x7433c))),
     iVar1 != 0)) {
    psVar2 = param_1;
    for (iVar1 = 0; iVar1 < (char)param_1[2]; iVar1 = iVar1 + 1) {
      if (psVar2[3] < 0) {
        return 1;
      }
      psVar2 = psVar2 + 1;
    }
  }
  return 0;
}

