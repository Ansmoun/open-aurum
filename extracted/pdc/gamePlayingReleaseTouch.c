// gamePlayingReleaseTouch @ 00060854

void gamePlayingReleaseTouch(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_000608fc;
  iVar1 = getViewType();
  iVar2 = iVar2 + 0x60866;
  if (((**(int **)(iVar2 + DAT_00060900) == 2) && (**(char **)(iVar2 + DAT_00060904) == '\x01')) &&
     (*(char *)(**(int **)(iVar2 + DAT_00060908) + 0x96) != '\v')) {
    **(undefined1 **)(iVar2 + DAT_0006090c) = 1;
    if (iVar1 == 2) {
      iVar1 = param_2;
    }
    else {
      iVar1 = **(int **)(iVar2 + DAT_00060910) - param_1;
      param_1 = param_2;
    }
    iVar1 = withinRange(**(int **)(iVar2 + DAT_00060914) + -0x29,
                        **(int **)(iVar2 + DAT_00060910) + -0x29,param_1,iVar1);
    if (iVar1 < 0x511) {
      **(undefined1 **)(iVar2 + DAT_00060918) = 1;
      **(undefined4 **)(iVar2 + DAT_0006091c) = 0xfffffffb;
    }
    else if (**(char **)(iVar2 + DAT_00060920) != '\b') {
      **(char **)(iVar2 + DAT_00060920) = '\b';
      **(undefined1 **)(iVar2 + DAT_00060924) = 8;
      if (**(char **)(iVar2 + DAT_00060928) == '\0') {
        **(char **)(iVar2 + DAT_00060928) = '\x01';
      }
    }
  }
  return;
}

