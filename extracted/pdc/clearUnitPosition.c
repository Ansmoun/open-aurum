// clearUnitPosition @ 00033624

void clearUnitPosition(int param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 2;
  cVar1 = *(char *)(param_1 + DAT_00033660);
  do {
    iVar6 = param_1;
    for (iVar3 = 0; iVar3 < cVar1; iVar3 = iVar3 + 1) {
      cVar2 = *(char *)(param_1 + DAT_00033668);
      for (iVar5 = 0; iVar5 < cVar2; iVar5 = iVar5 + 1) {
        *(undefined1 *)(iVar6 + iVar5 + DAT_00033664) = 0xff;
      }
      iVar6 = iVar6 + 0x33;
    }
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}

