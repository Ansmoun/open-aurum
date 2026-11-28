// readDataShort @ 00059a50

int readDataShort(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  
  iVar3 = **(int **)(DAT_00059a78 + 0x59a5e);
  uVar1 = *(undefined1 *)(**(int **)(readDataShort + DAT_00059a74 + 6) + iVar3 + 1);
  uVar2 = *(undefined1 *)(**(int **)(readDataShort + DAT_00059a74 + 6) + iVar3);
  **(int **)(DAT_00059a78 + 0x59a5e) = iVar3 + 2;
  return (int)CONCAT11(uVar1,uVar2);
}

