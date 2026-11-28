// spawnMonster @ 0005926c

void spawnMonster(int param_1,undefined4 param_2,int param_3)

{
  int *piVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  char cVar6;
  char cVar7;
  
  cVar6 = '\0';
  piVar1 = (int *)(*(int *)(DAT_0005932c + 0x59286) + 0xa0);
  for (cVar7 = '\0'; cVar7 < *(char *)(*(int *)(DAT_00059328 + 0x59278) + 1); cVar7 = cVar7 + '\x01'
      ) {
    iVar5 = *piVar1;
    piVar1 = piVar1 + 1;
    if (*(char *)(iVar5 + 0xd9) != '\0') {
      cVar6 = cVar6 + '\x01';
    }
  }
  cVar7 = '\0';
  while( true ) {
    if (param_3 <= cVar7) {
      return;
    }
    if (**(char **)(DAT_00059330 + 0x592ca) <= cVar6) break;
    pcVar2 = (char *)addNewUnit(param_2,1);
    uVar3 = cPtO((int)*(short *)(param_1 + 0x92));
    uVar4 = cPtO((int)*(short *)(param_1 + 0x94));
    cVar7 = cVar7 + '\x01';
    dropUnit(*(undefined4 *)(DAT_00059334 + 0x59304),uVar3,uVar4,(int)*pcVar2,1);
    setUnitStatus(pcVar2,10);
    pcVar2[0xd9] = '\x01';
  }
  return;
}

