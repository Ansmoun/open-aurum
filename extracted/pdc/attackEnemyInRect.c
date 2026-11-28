// attackEnemyInRect @ 000632e0

void attackEnemyInRect(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 param_5,undefined4 param_6,int param_7)

{
  int iVar1;
  char cVar2;
  byte *pbVar3;
  undefined4 *puVar4;
  int iVar5;
  int local_2c;
  
  puVar4 = *(undefined4 **)(DAT_00063400 + 0x632fc);
  if (*(short *)(param_1 + 0xa6) == 1) {
    local_2c = (int)**(char **)(DAT_000633fc + 0x632fa);
    cVar2 = '\x01';
    if (-1 < param_7) {
LAB_00063338:
      for (iVar5 = 0; iVar5 < local_2c; iVar5 = iVar5 + 1) {
        pbVar3 = (byte *)*puVar4;
        if (((*pbVar3 < 0x80) && (pbVar3[0x96] != 4)) &&
           (iVar1 = closeUnitBetweenPoint
                              (param_2,param_3,param_4,param_5,(int)*(short *)(pbVar3 + 0x92),
                               (int)*(short *)(pbVar3 + 0x94)), iVar1 != 0)) {
          skillHitUnit(param_1,param_7,(int)cVar2,*puVar4);
          flyMeToTheMoon(param_1,*puVar4,param_6);
        }
        puVar4 = puVar4 + 1;
      }
      return;
    }
  }
  else {
    local_2c = (int)(*(char **)(DAT_000633fc + 0x632fa))[1];
    if (-1 < param_7) {
      puVar4 = puVar4 + 0x28;
      cVar2 = *(char *)(*(int *)(DAT_00063404 + 0x6332a) + param_7) +
              *(char *)(*(int *)(DAT_00063408 + 0x6332c) + param_7);
      goto LAB_00063338;
    }
    puVar4 = puVar4 + 0x28;
  }
  for (iVar5 = 0; iVar5 < local_2c; iVar5 = iVar5 + 1) {
    pbVar3 = (byte *)*puVar4;
    if (((*pbVar3 < 0x80) && (pbVar3[0x96] != 4)) &&
       (iVar1 = closeUnitBetweenPoint
                          (param_2,param_3,param_4,param_5,(int)*(short *)(pbVar3 + 0x92),
                           (int)*(short *)(pbVar3 + 0x94)), iVar1 != 0)) {
      normalHitUnit(param_1,*puVar4);
      flyMeToTheMoon(param_1,*puVar4,param_6);
    }
    puVar4 = puVar4 + 1;
  }
  return;
}

