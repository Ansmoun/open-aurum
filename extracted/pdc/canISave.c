// canISave @ 00044614

undefined4 canISave(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(short *)(*(int *)(DAT_00044644 + 0x44624) + iVar1) == **(short **)(DAT_00044640 + 0x44620)
       ) {
      return 0;
    }
    iVar1 = iVar1 + 2;
  } while (iVar1 != 0x102);
  return 1;
}

