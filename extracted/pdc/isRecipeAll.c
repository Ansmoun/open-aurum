// isRecipeAll @ 00074fc0

undefined1 isRecipeAll(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(char *)(*(int *)(DAT_00074fd8 + 0x74fc8) + iVar1) == '\0') {
      return 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x1e);
  return 1;
}

