// vib @ 00070c40

void vib(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = DAT_00070c84 + 0x70c4a;
  if (((**(char **)(iVar2 + DAT_00070c88) != '\0') && ('\0' < **(char **)(iVar2 + DAT_00070c8c))) &&
     (**(char **)(iVar2 + DAT_00070c90) == '\0')) {
    uVar1 = 0;
    if (**(char **)(iVar2 + DAT_00070c8c) == '\x01') {
      uVar1 = 100;
    }
    **(undefined4 **)(iVar2 + DAT_00070c94) = uVar1;
    **(undefined4 **)(iVar2 + DAT_00070c98) = param_1;
    **(undefined1 **)(iVar2 + DAT_00070c9c) = 1;
  }
  return;
}

