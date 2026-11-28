// setHeroStartPos @ 00068db4

void setHeroStartPos(void)

{
  int iVar1;
  
  iVar1 = **(int **)(DAT_00068de0 + 0x68dbe);
  *(undefined2 *)(iVar1 + 0x92) = 0x120;
  *(undefined2 *)(iVar1 + 0x94) = 0x1c2;
  *(undefined1 *)(iVar1 + 0x97) = 4;
  **(undefined2 **)(DAT_00068de4 + 0x68dda) = 1;
  return;
}

