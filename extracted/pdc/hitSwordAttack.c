// hitSwordAttack @ 00063f04

void hitSwordAttack(int param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  int *piVar5;
  
  iVar3 = DAT_00064050 + 0x63f18;
  piVar5 = *(int **)(iVar3 + DAT_00064054);
  pcVar2 = *(char **)(iVar3 + DAT_00064058);
  if (*(short *)(param_1 + 0xa6) == 0) {
    piVar5 = piVar5 + 0x28;
    for (iVar3 = 0; iVar3 < pcVar2[1]; iVar3 = iVar3 + 1) {
      if ((*(char *)(*piVar5 + 0x96) != '\x04') &&
         (iVar1 = closeUnitBetween(param_1), iVar1 <= *(int *)(param_1 + 0x14))) {
        normalHitUnit(param_1,*piVar5);
      }
      piVar5 = piVar5 + 1;
    }
  }
  else {
    if ((*(short *)(**(short **)(iVar3 + DAT_0006405c) * 0x24 + *(int *)(iVar3 + DAT_00064060)) == 6
        ) && (pcVar4 = (char *)(*(short *)(param_1 + 0xa2) * 0x1e0 + *(int *)(iVar3 + DAT_00064064))
             , pcVar4[0x96] != '\x04')) {
      setDamagePrint(1,(int)*(short *)(pcVar4 + 0x92),(int)*(short *)(pcVar4 + 0x94),1);
      iVar3 = *(int *)(pcVar4 + 0x1c);
      *(int *)(pcVar4 + 0x1c) = iVar3 + -1;
      if (iVar3 + -1 < 1) {
        setUnitStatus(pcVar4,4);
        deleteUnit(2,(int)*pcVar4);
        setGameStatusGamePlaying(0x11);
        setPopupInfo(0,0xffffffff,DAT_00064068 + 0x63fd8,DAT_0006406c,0xffffffff,1);
        play(0xc,0);
        checkDefenseMode();
      }
      iVar3 = decideRunByRandomRate(0x28);
      if (iVar3 != 0) {
        createParticleObject((int)*(short *)(pcVar4 + 0x92),*(short *)(pcVar4 + 0x94) + -0xf,1,7,0);
      }
    }
    for (iVar3 = 0; iVar3 < *pcVar2; iVar3 = iVar3 + 1) {
      if ((*(char *)(*piVar5 + 0x96) != '\x04') &&
         (iVar1 = closeUnitBetween(param_1), iVar1 <= *(int *)(param_1 + 0x14))) {
        normalHitUnit(param_1,*piVar5);
      }
      piVar5 = piVar5 + 1;
    }
  }
  return;
}

