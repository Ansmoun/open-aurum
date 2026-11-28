// createSkillObject @ 0007b8b8

undefined8
createSkillObject(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = getSkillObject();
  if (iVar1 != 0) {
    iVar2 = **(int **)(DAT_0007b920 + 0x7b8d0);
    if (-1 < iVar2) {
      iVar3 = *(int *)(DAT_0007b924 + 0x7b8e0);
      **(int **)(DAT_0007b920 + 0x7b8d0) = iVar2 + 1;
      *(int *)(iVar2 * 4 + iVar3) = iVar1;
      if (iVar2 + 1 < 0x33) {
        *(undefined4 *)(iVar1 + 8) = param_5;
        iVar2 = 0;
        *(undefined4 *)(iVar1 + 4) = param_4;
        *(undefined4 *)(iVar1 + 0x10) = param_1;
        *(undefined4 *)(iVar1 + 0x14) = param_2;
        *(undefined4 *)(iVar1 + 0x20) = param_1;
        *(undefined4 *)(iVar1 + 0x24) = param_2;
        *(undefined1 *)(iVar1 + 0xc) = param_3;
        *(undefined1 *)(iVar1 + 0xd) = 0;
        *(undefined1 *)(iVar1 + 0x30) = 0;
        *(undefined4 *)(iVar1 + 0x28) = 0xffffffff;
        *(undefined4 *)(iVar1 + 0x2c) = param_6;
        do {
          iVar3 = iVar1 + iVar2;
          iVar2 = iVar2 + 4;
          *(undefined4 *)(iVar3 + 0x34) = 0xffffffff;
        } while (iVar2 != 0x28);
        goto LAB_0007b91c;
      }
    }
    iVar1 = 0;
  }
LAB_0007b91c:
  return CONCAT44(param_1,iVar1);
}

