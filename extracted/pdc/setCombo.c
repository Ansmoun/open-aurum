// setCombo @ 0005b76c

void setCombo(void)

{
  char *pcVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  int *piVar7;
  int iVar8;
  char cVar9;
  char *pcVar10;
  char *pcVar11;
  
  iVar8 = DAT_0005b858 + 0x5b778;
  pcVar11 = *(char **)(iVar8 + DAT_0005b85c);
  cVar6 = *pcVar11;
  if (-1 < cVar6) {
    cVar9 = '\0';
    piVar7 = *(int **)(iVar8 + DAT_0005b860);
    *(undefined2 *)(*piVar7 + 0xac) = 0;
    pcVar10 = *(char **)(iVar8 + DAT_0005b864);
    if ('\0' < *pcVar10) {
      iVar4 = 0;
      cVar3 = '\0';
      do {
        cVar3 = cVar3 + '\x01';
        pcVar1 = (char *)(*(int *)(iVar8 + DAT_0005b868) + (int)cVar6 + iVar4);
        iVar4 = iVar4 + 5;
        cVar9 = *pcVar1 + cVar9;
      } while (cVar3 != *pcVar10);
    }
    iVar4 = getNextComboType();
    **(undefined1 **)(iVar8 + DAT_0005b86c) = (char)iVar4;
    cVar6 = '\0';
    for (iVar5 = 0; iVar5 < iVar4 - cVar9; iVar5 = iVar5 + 1) {
      bVar2 = *(byte *)((*pcVar10 * 5 + (int)*pcVar11) * 10 + *(int *)(iVar8 + DAT_0005b870) + iVar5
                       );
      if (-1 < (int)((uint)bVar2 << 0x18)) {
        cVar6 = bVar2 + cVar6;
      }
    }
    cVar3 = '\0';
    for (iVar5 = 0; iVar5 <= iVar4 - cVar9; iVar5 = iVar5 + 1) {
      bVar2 = *(byte *)((*pcVar10 * 5 + (int)*pcVar11) * 10 + *(int *)(iVar8 + DAT_0005b870) + iVar5
                       );
      if (-1 < (int)((uint)bVar2 << 0x18)) {
        cVar3 = bVar2 + cVar3;
      }
    }
    **(char **)(iVar8 + DAT_0005b874) = cVar3;
    *(short *)(*piVar7 + 0xac) = (short)cVar6;
    **(short **)(iVar8 + DAT_0005b878) = (short)cVar6;
  }
  return;
}

