// portalVisitCheck @ 00057a04

void portalVisitCheck(void)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = 0;
  pcVar2 = *(char **)(DAT_00057a48 + 0x57a14);
  do {
    if ((int)*pcVar2 == (int)**(short **)(DAT_00057a44 + 0x57a10)) {
      *(undefined1 *)(*(int *)(DAT_00057a4c + 0x57a2c) + iVar1) = 1;
      **(undefined1 **)(DAT_00057a50 + 0x57a34) = (char)iVar1;
      return;
    }
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 3;
  } while (iVar1 != 9);
  return;
}

