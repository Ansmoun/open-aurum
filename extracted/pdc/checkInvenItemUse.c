// checkInvenItemUse @ 0005f224

undefined8 checkInvenItemUse(int param_1)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  
  iVar2 = DAT_0005f288 + 0x5f230;
  pcVar3 = *(char **)(iVar2 + DAT_0005f28c);
  pcVar4 = pcVar3 + 0x50;
  while (((*pcVar3 == '\x03' ||
          (*(char *)(param_1 * 9 + *(int *)(iVar2 + DAT_0005f290)) !=
           *(char *)(*(short *)(pcVar3 + 2) * 9 + *(int *)(iVar2 + DAT_0005f290)))) ||
         (*(short *)(pcVar3 + 6) < 1))) {
    pcVar3 = pcVar3 + 10;
    if (pcVar3 == pcVar4) {
      uVar1 = 1;
      if (*(char *)(param_1 * 9 + *(int *)(iVar2 + DAT_0005f290)) == '\x1a') {
        uVar1 = getInvenCooltimeCounter(1);
        uVar1 = (uVar1 | uVar1 - 1) >> 0x1f;
      }
LAB_0005f284:
      return CONCAT44(param_1,uVar1);
    }
  }
  uVar1 = 0;
  goto LAB_0005f284;
}

