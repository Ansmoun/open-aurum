// setBossDifficultiy @ 0006c078

void setBossDifficultiy(int param_1)

{
  int iVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = *(int *)(param_1 + 0x20);
  iVar5 = *(int *)(param_1 + 0x1c);
  iVar1 = __divsi3(iVar4 * 7,10);
  uVar2 = 0;
  puVar3 = *(undefined1 **)(DAT_0006c0b4 + 0x6c090);
  if (iVar5 <= iVar1) {
    iVar1 = __divsi3(iVar4 * 3,10);
    uVar2 = 1;
    if (iVar5 <= iVar1) {
      uVar2 = 2;
    }
  }
  *puVar3 = uVar2;
  **(undefined4 **)(DAT_0006c0b8 + 0x6c0b0) = 5;
  return;
}

