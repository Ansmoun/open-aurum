// initSound @ 0006888c

void initSound(void)

{
  char *pcVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 in_r3;
  int *piVar5;
  int *piVar6;
  int iVar7;
  
  iVar4 = DAT_00068914 + 0x68898;
  **(undefined4 **)(iVar4 + DAT_00068918) = 0;
  **(undefined1 **)(iVar4 + DAT_0006891c) = 1;
  iVar3 = DAT_00068928;
  piVar6 = *(int **)(iVar4 + DAT_00068920);
  pcVar1 = *(char **)(iVar4 + DAT_00068924);
  *pcVar1 = '\0';
  **(undefined4 **)(iVar4 + iVar3) = 0xffffffff;
  **(undefined4 **)(iVar4 + DAT_0006892c) = 0xffffffff;
  **(undefined1 **)(iVar4 + DAT_00068930) = 0;
  **(undefined1 **)(iVar4 + DAT_00068934) = 0;
  **(undefined1 **)(iVar4 + DAT_00068938) = 0;
  iVar3 = DAT_00068940;
  piVar5 = *(int **)(iVar4 + DAT_0006893c);
  *piVar5 = 100;
  piVar2 = *(int **)(iVar4 + iVar3);
  if (*piVar2 < 0x65) {
    *piVar2 = 5;
  }
  else {
    *piVar2 = 100;
    *pcVar1 = '\x01';
  }
  iVar3 = *piVar2;
  iVar7 = (iVar3 >> 1) + 1;
  **(int **)(iVar4 + DAT_00068944) = iVar7;
  if (*pcVar1 != '\0') {
    iVar3 = *piVar5;
  }
  iVar3 = __divsi3(100,iVar3,*pcVar1,piVar5,in_r3);
  iVar3 = iVar3 * iVar7;
  *piVar6 = iVar3;
  if (100 < iVar3) {
    *piVar6 = 100;
  }
  AV_Init();
  return;
}

