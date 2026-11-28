// gamePlayingReleaseTouch4iPad @ 00060c84

void gamePlayingReleaseTouch4iPad(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_00060d34;
  iVar1 = getViewType();
  iVar2 = iVar2 + 0x60c96;
  if (((**(int **)(iVar2 + DAT_00060d38) == 2) && (**(char **)(iVar2 + DAT_00060d3c) == '\x01')) &&
     (*(char *)(**(int **)(iVar2 + DAT_00060d40) + 0x96) != '\v')) {
    **(undefined1 **)(iVar2 + DAT_00060d44) = 1;
    if (iVar1 == 2) {
      iVar1 = param_2;
    }
    else {
      iVar1 = **(int **)(iVar2 + DAT_00060d64) - param_1;
      param_1 = param_2;
    }
    iVar3 = *(int *)(*(int *)(iVar2 + DAT_00060d48) + 8) / 2 + 5;
    iVar1 = withinRange(*(undefined4 *)(*(int *)(iVar2 + DAT_00060d4c) + 0xc),
                        *(undefined4 *)(*(int *)(iVar2 + DAT_00060d4c) + 0x10),param_1,iVar1);
    if (iVar3 * iVar3 < iVar1) {
      if (**(char **)(iVar2 + DAT_00060d58) != '\b') {
        **(char **)(iVar2 + DAT_00060d58) = '\b';
        **(undefined1 **)(iVar2 + DAT_00060d5c) = 8;
        if (**(char **)(iVar2 + DAT_00060d60) == '\0') {
          **(char **)(iVar2 + DAT_00060d60) = '\x01';
        }
      }
    }
    else {
      **(undefined1 **)(iVar2 + DAT_00060d50) = 1;
      **(undefined4 **)(iVar2 + DAT_00060d54) = 0xfffffffb;
    }
  }
  return;
}

