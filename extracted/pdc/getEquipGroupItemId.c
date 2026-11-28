// getEquipGroupItemId @ 00074cec

undefined8 getEquipGroupItemId(int param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  short sVar3;
  char *pcVar4;
  short sVar5;
  char *local_20;
  
  pcVar2 = *(char **)(DAT_00074d90 + 0x74cf8);
  sVar3 = 0;
  local_20 = pcVar2 + DAT_00074d94;
  pcVar4 = pcVar2;
  do {
    iVar1 = checkEquipItem((int)*pcVar4);
    if (((iVar1 != 0) && (pcVar4[1] == param_1)) && (pcVar4[2] == param_2)) {
      sVar3 = sVar3 + 1;
    }
    pcVar4 = pcVar4 + 9;
  } while (pcVar4 != local_20);
  if (sVar3 != 0) {
    iVar1 = getRandom((int)sVar3);
    sVar5 = 0;
    local_20 = (char *)(iVar1 + 1);
    sVar3 = 0;
    do {
      iVar1 = checkEquipItem((int)*pcVar2);
      if ((iVar1 != 0) && ((param_1 < 0 || (pcVar2[1] == param_1)))) {
        if (pcVar2[2] == param_2) {
          sVar5 = sVar5 + 1;
        }
        if (local_20 == (char *)(int)sVar5) goto LAB_00074d8a;
      }
      sVar3 = sVar3 + 1;
      pcVar2 = pcVar2 + 9;
    } while (sVar3 != 0x364);
  }
  sVar3 = (short)DAT_00074d98;
LAB_00074d8a:
  return CONCAT44(local_20,(int)sVar3);
}

