// checkUseStatInit @ 000735b4

bool checkUseStatInit(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_00073618 + 0x735c0;
  iVar2 = **(char **)(iVar3 + DAT_0007361c) * 0xc;
  bVar1 = true;
  if (((**(short **)(iVar3 + DAT_00073620) <= *(short *)(iVar2 + *(int *)(iVar3 + DAT_00073624))) &&
      (iVar2 = *(int *)(iVar3 + DAT_00073624) + iVar2,
      **(short **)(iVar3 + DAT_00073628) <= *(short *)(iVar2 + 2))) &&
     (**(short **)(iVar3 + DAT_0007362c) <= *(short *)(iVar2 + 4))) {
    bVar1 = *(short *)(iVar2 + 6) < **(short **)(iVar3 + DAT_00073630);
  }
  return bVar1;
}

