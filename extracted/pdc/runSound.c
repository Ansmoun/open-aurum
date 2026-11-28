// runSound @ 00068ad0

void runSound(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  char *pcVar4;
  
  iVar1 = DAT_00068b28 + 0x68ada;
  pcVar4 = *(char **)(iVar1 + DAT_00068b2c);
  if (*pcVar4 != '\0') {
    piVar2 = *(int **)(iVar1 + DAT_00068b30);
    if (-1 < *piVar2) {
      pcVar3 = *(char **)(iVar1 + DAT_00068b34);
      startSound(*piVar2,*pcVar3,param_3,DAT_00068b34,param_4);
      **(int **)(iVar1 + DAT_00068b38) = *piVar2;
      **(undefined1 **)(iVar1 + DAT_00068b40) = **(undefined1 **)(iVar1 + DAT_00068b3c);
      **(uint **)(iVar1 + DAT_00068b44) = -(uint)(*pcVar3 != '\0') | 1;
      *piVar2 = -1;
      *pcVar4 = '\0';
    }
  }
  return;
}

