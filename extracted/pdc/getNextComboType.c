// getNextComboType @ 0005b6f0

int getNextComboType(void)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  
  iVar5 = DAT_0005b750 + 0x5b6fc;
  iVar3 = (int)**(char **)(iVar5 + DAT_0005b754);
  bVar2 = *(byte *)(*(int *)(iVar5 + DAT_0005b758) + iVar3);
  pcVar4 = *(char **)(iVar5 + DAT_0005b75c);
  if ((int)((uint)bVar2 << 0x18) < 0) {
    iVar3 = **(char **)(iVar5 + DAT_0005b760) * 5 + iVar3;
    cVar1 = *pcVar4;
    bVar2 = *(byte *)(iVar3 * 0x14 + (int)cVar1 + *(int *)(iVar5 + DAT_0005b764));
    if ((int)cVar1 != *(char *)(*(int *)(iVar5 + DAT_0005b768) + iVar3) + -1) {
      *pcVar4 = cVar1 + '\x01';
      goto LAB_0005b74a;
    }
  }
  else {
    *(undefined1 *)(*(int *)(iVar5 + DAT_0005b758) + iVar3) = 0xff;
  }
  *pcVar4 = '\0';
LAB_0005b74a:
  return (int)(char)bVar2;
}

