// soundSetting @ 00068948

void soundSetting(void)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  iVar2 = DAT_000689a4 + 0x68952;
  iVar4 = **(int **)(iVar2 + DAT_000689a8);
  piVar3 = *(int **)(iVar2 + DAT_000689b0);
  if (iVar4 < 1) {
    **(undefined1 **)(iVar2 + DAT_000689ac) = 0;
    **(undefined1 **)(iVar2 + DAT_000689c0) = 0;
    **(undefined4 **)(iVar2 + DAT_000689c4) = 0xffffffff;
    *piVar3 = 0;
  }
  else {
    **(undefined1 **)(iVar2 + DAT_000689ac) = 1;
    if (**(char **)(iVar2 + DAT_000689b4) == '\0') {
      iVar1 = DAT_000689bc;
    }
    else {
      iVar1 = DAT_000689b8;
    }
    iVar2 = __divsi3(100,**(undefined4 **)(iVar2 + iVar1),iVar1,*(undefined4 **)(iVar2 + iVar1),
                     in_r3);
    iVar2 = iVar2 * iVar4;
    *piVar3 = iVar2;
    if (100 < iVar2) {
      *piVar3 = 100;
    }
  }
  return;
}

