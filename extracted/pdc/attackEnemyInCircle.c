// attackEnemyInCircle @ 000631bc

void attackEnemyInCircle(int param_1,undefined4 param_2,undefined4 param_3,int param_4,
                        undefined4 param_5,int param_6)

{
  int iVar1;
  char cVar2;
  byte *pbVar3;
  undefined4 *puVar4;
  int iVar5;
  int local_2c;
  
  puVar4 = *(undefined4 **)(DAT_000632d0 + 0x631dc);
  if (*(short *)(param_1 + 0xa6) == 1) {
    local_2c = (int)**(char **)(DAT_000632d4 + 0x631de);
    cVar2 = '\x01';
    if (-1 < param_6) {
LAB_00063218:
      for (iVar5 = 0; iVar5 < local_2c; iVar5 = iVar5 + 1) {
        pbVar3 = (byte *)*puVar4;
        if (((*pbVar3 < 0x80) && (pbVar3[0x96] != 4)) &&
           (iVar1 = withinRange((int)*(short *)(pbVar3 + 0x92),(int)*(short *)(pbVar3 + 0x94),
                                param_2,param_3), iVar1 <= param_4 * param_4)) {
          skillHitUnit(param_1,param_6,(int)cVar2,*puVar4);
          flyMeToTheMoon(param_1,*puVar4,param_5);
        }
        puVar4 = puVar4 + 1;
      }
      return;
    }
  }
  else {
    local_2c = (int)(*(char **)(DAT_000632d4 + 0x631de))[1];
    if (-1 < param_6) {
      puVar4 = puVar4 + 0x28;
      cVar2 = *(char *)(*(int *)(DAT_000632d8 + 0x6320a) + param_6) +
              *(char *)(*(int *)(DAT_000632dc + 0x6320c) + param_6);
      goto LAB_00063218;
    }
    puVar4 = puVar4 + 0x28;
  }
  for (iVar5 = 0; iVar5 < local_2c; iVar5 = iVar5 + 1) {
    pbVar3 = (byte *)*puVar4;
    if (((*pbVar3 < 0x80) && (pbVar3[0x96] != 4)) &&
       (iVar1 = withinRange((int)*(short *)(pbVar3 + 0x92),(int)*(short *)(pbVar3 + 0x94),param_2,
                            param_3), iVar1 <= param_4 * param_4)) {
      normalHitUnit(param_1,*puVar4);
      flyMeToTheMoon(param_1,*puVar4,param_5);
    }
    puVar4 = puVar4 + 1;
  }
  return;
}

