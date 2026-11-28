// setRegistQuickSlotCooltime @ 0005f36c

undefined8 setRegistQuickSlotCooltime(int param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar2 = *(char **)(DAT_0005f3d8 + 0x5f378);
  iVar1 = 0;
  pcVar3 = pcVar2;
  while ((((*pcVar3 == '\x03' || (iVar1 == param_1)) ||
          (*(char *)(*(short *)(pcVar2 + param_1 * 10 + 2) * 9 + *(int *)(DAT_0005f3dc + 0x5f3a2))
           != *(char *)(*(short *)(pcVar3 + 2) * 9 + *(int *)(DAT_0005f3dc + 0x5f3a2)))) ||
         (*(short *)(pcVar3 + 6) < 1))) {
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 10;
    if (iVar1 == 8) {
LAB_0005f3d4:
      return CONCAT44(*(short *)(pcVar2 + param_1 * 10 + 2) * 8,param_1);
    }
  }
  *(undefined2 *)(pcVar2 + param_1 * 10 + 8) = *(undefined2 *)(pcVar2 + iVar1 * 10 + 8);
  *(undefined2 *)(pcVar2 + param_1 * 10 + 6) = *(undefined2 *)(pcVar2 + iVar1 * 10 + 6);
  goto LAB_0005f3d4;
}

