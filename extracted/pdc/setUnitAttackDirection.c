// setUnitAttackDirection @ 0005bd34

void setUnitAttackDirection(int param_1)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c [2];
  
  local_28 = 0x36;
  local_24 = 0x48;
  sVar1 = *(short *)(*(int *)(DAT_0005be08 + 0x5bd56) + *(short *)(param_1 + 2) * 0x1a + 4);
  if (**(char **)(DAT_0005be0c + 0x5bd68) != '\0') {
    iVar2 = *(char *)(param_1 + 0x97) * 2;
    local_20 = *(char *)(iVar2 + *(int *)(DAT_0005be10 + 0x5bd86)) * 0x24 +
               (int)*(short *)(param_1 + 0x92);
    local_1c[0] = *(char *)(*(int *)(DAT_0005be10 + 0x5bd86) + iVar2 + 1) * 0x24 +
                  (int)*(short *)(param_1 + 0x94);
    setHitNewPos(&local_20,local_1c,&local_28,&local_24,(int)*(char *)(param_1 + 0x97));
    iVar2 = searchCloseTargetInsideRange(param_1,local_20,local_1c[0],local_28,local_24,0);
    if (iVar2 == 0) {
      iVar2 = (int)sVar1;
      iVar2 = searchCloseTargetInsideRange
                        (param_1,(int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),
                         iVar2,iVar2,1);
      if (iVar2 != 0) {
        uVar3 = getTargetDirectionU(param_1,iVar2);
        setUnitDirection(param_1,uVar3);
      }
    }
  }
  return;
}

