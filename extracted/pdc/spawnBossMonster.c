// spawnBossMonster @ 0006ccb4

void spawnBossMonster(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  char *pcVar4;
  
  pcVar4 = (char *)(int)*(short *)(param_1 + 2);
  if (pcVar4 == (char *)0x70) {
    uVar3 = 3;
  }
  else if (pcVar4 == (char *)0x71) {
    pcVar4 = *(char **)(DAT_0006ccfc + 0x6ccd4);
    cVar1 = *pcVar4;
    if (((cVar1 != '\0') && (pcVar4 = (char *)(int)cVar1, cVar1 != '\x01')) &&
       (pcVar4 != (char *)0x2)) {
      return;
    }
    uVar3 = 4;
  }
  else {
    uVar3 = 5;
    if (pcVar4 == (char *)0x6f) {
      uVar3 = 3;
      uVar2 = 0x91;
      goto LAB_0006ccf0;
    }
  }
  uVar2 = 0xea;
LAB_0006ccf0:
  spawnMonster(param_1,uVar2,uVar3,pcVar4,param_4);
  return;
}

