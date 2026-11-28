// hitTargetByLauncher @ 00062560

void hitTargetByLauncher(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 *puVar4;
  char cVar5;
  undefined4 uVar6;
  
  cVar1 = *(char *)(*(int *)(DAT_000625e4 + 0x62570) + 1);
  uVar6 = **(undefined4 **)(DAT_000625e8 + 0x62576);
  puVar4 = *(undefined4 **)(DAT_000625e8 + 0x62576) + 0x28;
  for (cVar5 = '\0'; cVar5 < cVar1; cVar5 = cVar5 + '\x01') {
    pcVar3 = (char *)*puVar4;
    if ((*pcVar3 != -1) && (pcVar3[0x96] != '\x04')) {
      iVar2 = withinRange(param_1,param_2,(int)*(short *)(pcVar3 + 0x92),
                          (int)*(short *)(pcVar3 + 0x94));
      if (iVar2 <= param_3) {
        normalHitUnit(uVar6,*puVar4);
        flyMeToTheMoon(uVar6,*puVar4,param_4);
      }
    }
    puVar4 = puVar4 + 1;
  }
  return;
}

