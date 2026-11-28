// removeCopyItem @ 00072d60

void removeCopyItem(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  short sVar9;
  int local_30;
  char local_28;
  void *local_24;
  
  iVar3 = getItemInvenType();
  iVar8 = DAT_00072f60 + 0x72d74;
  if (iVar3 == 1) {
    local_28 = **(char **)(iVar8 + DAT_00072f6c);
    iVar5 = DAT_00072f70;
  }
  else if (iVar3 == 2) {
    local_28 = **(char **)(iVar8 + DAT_00072f74);
    iVar5 = DAT_00072f78;
  }
  else {
    if (iVar3 != 0) {
      return;
    }
    local_28 = **(char **)(iVar8 + DAT_00072f64);
    iVar5 = DAT_00072f68;
  }
  iVar5 = *(int *)(iVar8 + iVar5);
  if (param_1 == DAT_00072f7c) {
    setAutoLootState(0);
  }
  if (iVar3 == 0) {
    pcVar6 = *(char **)(iVar8 + DAT_00072f80);
    pcVar4 = pcVar6 + 0x50;
    do {
      if (((*pcVar6 == '\0') && (-1 < *(short *)(pcVar6 + 2))) &&
         (*(short *)(pcVar6 + 2) == param_2)) {
        pcVar6[2] = -1;
        pcVar6[3] = -1;
      }
      pcVar6 = pcVar6 + 10;
    } while (pcVar6 != pcVar4);
  }
  else if (iVar3 == 1) {
    pcVar6 = *(char **)(iVar8 + DAT_00072f80);
    pcVar4 = pcVar6 + 0x50;
    do {
      if (((*pcVar6 == '\x01') && (-1 < *(short *)(pcVar6 + 2))) &&
         (*(short *)(pcVar6 + 2) == param_2)) {
        pcVar6[2] = -1;
        pcVar6[3] = -1;
      }
      pcVar6 = pcVar6 + 10;
    } while (pcVar6 != pcVar4);
  }
  else if (iVar3 == 2) {
    pcVar6 = *(char **)(iVar8 + DAT_00072f80);
    pcVar4 = pcVar6 + 0x50;
    do {
      if (((*pcVar6 == '\x02') && (-1 < *(short *)(pcVar6 + 2))) &&
         (*(short *)(pcVar6 + 2) == param_2)) {
        pcVar6[2] = -1;
        pcVar6[3] = -1;
      }
      pcVar6 = pcVar6 + 10;
    } while (pcVar6 != pcVar4);
  }
  iVar7 = local_28 + -1;
  sVar9 = 0;
  local_24 = (void *)(iVar5 + param_2 * 0x6a);
  iVar2 = param_2;
  while (local_30 = iVar2 + 1, iVar2 < iVar7) {
    sVar1 = (short)param_2;
    if (iVar3 == 0) {
      pcVar6 = *(char **)(iVar8 + DAT_00072f80);
      pcVar4 = pcVar6 + 0x50;
      do {
        if (((*pcVar6 == '\0') && (-1 < *(short *)(pcVar6 + 2))) &&
           (*(short *)(pcVar6 + 2) == local_30)) {
          *(short *)(pcVar6 + 2) = sVar9 + sVar1;
        }
        pcVar6 = pcVar6 + 10;
      } while (pcVar6 != pcVar4);
    }
    else if (iVar3 == 1) {
      pcVar6 = *(char **)(iVar8 + DAT_00072f80);
      pcVar4 = pcVar6 + 0x50;
      do {
        if (((*pcVar6 == '\x01') && (-1 < *(short *)(pcVar6 + 2))) &&
           (*(short *)(pcVar6 + 2) == local_30)) {
          *(short *)(pcVar6 + 2) = sVar9 + sVar1;
        }
        pcVar6 = pcVar6 + 10;
      } while (pcVar6 != pcVar4);
    }
    else if (iVar3 == 2) {
      pcVar6 = *(char **)(iVar8 + DAT_00072f80);
      pcVar4 = pcVar6 + 0x50;
      do {
        if (((*pcVar6 == '\x02') && (-1 < *(short *)(pcVar6 + 2))) &&
           (*(short *)(pcVar6 + 2) == local_30)) {
          *(short *)(pcVar6 + 2) = sVar9 + sVar1;
        }
        pcVar6 = pcVar6 + 10;
      } while (pcVar6 != pcVar4);
    }
    sVar9 = sVar9 + 1;
    memcpy(local_24,(void *)((int)local_24 + 0x6a),0x6a);
    local_24 = (void *)((int)local_24 + 0x6a);
    iVar2 = local_30;
  }
  if (0 < local_28) {
    *(undefined2 *)(iVar7 * 0x6a + iVar5) = 0xffff;
  }
  if (iVar3 == 1) {
    iVar5 = DAT_00072f6c;
  }
  else if (iVar3 == 2) {
    iVar5 = DAT_00072f74;
  }
  else {
    if (iVar3 != 0) goto LAB_00072f46;
    iVar5 = DAT_00072f64;
  }
  **(char **)(iVar8 + iVar5) = local_28 + -1;
LAB_00072f46:
  if ((iVar3 == 0) && (**(char **)(iVar8 + DAT_00072f84) != '\0')) {
    sortInventory(0);
  }
  return;
}

