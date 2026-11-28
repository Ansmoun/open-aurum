// loadDialogBuffer @ 0005a77c

void loadDialogBuffer(void)

{
  char cVar1;
  short sVar2;
  int iVar3;
  void *pvVar4;
  char *pcVar5;
  short *psVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  undefined4 *puVar10;
  undefined4 local_40;
  char acStack_3c [32];
  int local_1c;
  
  iVar7 = DAT_0005a884 + 0x5a788;
  piVar8 = *(int **)(iVar7 + DAT_0005a888);
  local_1c = *piVar8;
  local_40 = 0;
  memset(acStack_3c,0,0x20);
  clearDialogVariable();
  clearDialogBuffer();
  if (**(char **)(iVar7 + DAT_0005a88c) == '\0') {
    pcVar5 = (char *)(DAT_0005a894 + 0x5a7b6);
  }
  else if (**(char **)(iVar7 + DAT_0005a88c) == '\x02') {
    pcVar5 = (char *)(DAT_0005a898 + 0x5a7c0);
  }
  else {
    pcVar5 = (char *)(DAT_0005a89c + 0x5a7c6);
  }
  sprintf(acStack_3c,pcVar5,**(undefined4 **)(iVar7 + DAT_0005a890));
  FILE_GetResourceData(acStack_3c,&local_40);
  puVar10 = *(undefined4 **)(iVar7 + DAT_0005a8a0);
  *puVar10 = local_40;
  **(undefined4 **)(iVar7 + DAT_0005a8a4) = 0;
  cVar1 = readDataByte();
  pcVar5 = *(char **)(iVar7 + DAT_0005a8a8);
  *pcVar5 = cVar1;
  psVar6 = *(short **)(iVar7 + DAT_0005a8ac);
  for (iVar9 = 0; iVar9 < *pcVar5; iVar9 = iVar9 + 1) {
    *puVar10 = local_40;
    sVar2 = readDataShort();
    psVar6[iVar9] = sVar2;
    iVar3 = readDataShort();
    pvVar4 = malloc(iVar3 + 1);
    *(void **)(*(int *)(iVar7 + DAT_0005a8b0) + iVar9 * 4) = pvVar4;
    **(undefined4 **)(iVar7 + DAT_0005a8b4) = pvVar4;
    readDataString(pvVar4,iVar3);
  }
  MC_knlFree();
  sVar2 = *psVar6;
  if ((ushort)(sVar2 - 0x6aU) < 2) {
    **(undefined1 **)(iVar7 + DAT_0005a8b8) = 1;
    if (sVar2 != 0x6b) goto LAB_0005a86e;
  }
  else {
    if (sVar2 != 0x6e) goto LAB_0005a86e;
    **(undefined1 **)(iVar7 + DAT_0005a8bc) = 1;
  }
  **(undefined1 **)(iVar7 + DAT_0005a8c0) = 0x28;
LAB_0005a86e:
  nextDialogSetting();
  if (local_1c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

