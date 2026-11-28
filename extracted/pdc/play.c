// play @ 00068a20

void play(int param_1,undefined1 param_2)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  
  iVar2 = DAT_00068a78 + 0x68a2a;
  if (((**(char **)(iVar2 + DAT_00068a7c) != '\0') ||
      (*(char *)(*(int *)(iVar2 + DAT_00068a80) + param_1) != '\x01')) &&
     ((**(char **)(iVar2 + DAT_00068a84) != '\0' ||
      (*(char *)(*(int *)(iVar2 + DAT_00068a80) + param_1) != '\0')))) {
    piVar1 = *(int **)(iVar2 + DAT_00068a88);
    pcVar3 = *(char **)(iVar2 + DAT_00068a8c);
    if (*piVar1 < 0) {
      *piVar1 = param_1;
      **(undefined1 **)(iVar2 + DAT_00068a90) = param_2;
    }
    else if (*pcVar3 != '\n') {
      *piVar1 = param_1;
    }
    *pcVar3 = '\n';
  }
  return;
}

