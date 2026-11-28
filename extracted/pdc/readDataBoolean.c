// readDataBoolean @ 00059c38

bool readDataBoolean(void)

{
  int iVar1;
  
  iVar1 = **(int **)(readDataBoolean + DAT_00059c58 + 6);
  **(int **)(readDataBoolean + DAT_00059c58 + 6) = iVar1 + 1;
  return *(char *)(**(int **)(DAT_00059c5c + 0x59c4a) + iVar1) == '\x01';
}

