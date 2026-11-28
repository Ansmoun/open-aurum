// shootGrenade @ 0005ba0c

undefined4 shootGrenade(int param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  undefined2 uVar2;
  char cVar3;
  bool bVar4;
  short sVar5;
  undefined4 uVar6;
  int iVar7;
  short sVar8;
  char *pcVar9;
  char *pcVar10;
  char *local_30;
  int local_2c;
  
  pcVar9 = *(char **)(DAT_0005bb30 + 0x5ba18);
  local_30 = pcVar9 + 0xe;
  local_2c = 0;
  bVar4 = false;
  pcVar10 = pcVar9;
  do {
    if (*pcVar10 == '\0') {
      if (bVar4) {
        return 1;
      }
      iVar7 = **(int **)(DAT_0005bb34 + 0x5ba40);
      *(int *)(pcVar9 + local_2c + 0x20) = iVar7;
      pcVar10[3] = *(char *)(iVar7 + 0x97);
      *(short *)(pcVar10 + 6) = *(short *)(*(int *)(pcVar9 + local_2c + 0x20) + 0x92) + -0x14;
      *(short *)(local_30 + -6) = *(short *)(*(int *)(pcVar9 + local_2c + 0x20) + 0x94) + -0x14;
      iVar7 = DAT_0005bb38;
      if (param_1 == 0) {
        pcVar1 = pcVar9 + local_2c + 0x1c;
        pcVar1[0] = '\0';
        pcVar1[1] = '\0';
        pcVar1[2] = '\0';
        pcVar1[3] = '\0';
        iVar7 = *(int *)(iVar7 + 0x5ba9e);
        cVar3 = *(char *)(pcVar10[3] * 2 + iVar7);
        sVar8 = *(short *)(*(int *)(pcVar9 + local_2c + 0x20) + 0x92);
        sVar5 = getfluctuantNumber(0x12);
        *(short *)(local_30 + -4) = cVar3 * 0x90 + sVar8 + sVar5;
        uVar6 = 0x12;
        sVar8 = *(char *)(iVar7 + pcVar10[3] * 2 + 1) * 0x90 +
                *(short *)(*(int *)(pcVar9 + local_2c + 0x20) + 0x94);
      }
      else {
        *(int *)(pcVar9 + local_2c + 0x1c) = param_1;
        sVar8 = *(short *)(param_1 + 0x92);
        sVar5 = getfluctuantNumber(0x19);
        uVar6 = 0x19;
        *(short *)(local_30 + -4) = sVar8 + sVar5;
        sVar8 = *(short *)(*(int *)(pcVar9 + local_2c + 0x1c) + 0x94);
      }
      sVar5 = getfluctuantNumber(uVar6);
      *(short *)(local_30 + -2) = sVar8 + sVar5;
      *pcVar10 = '\x01';
      pcVar10[2] = '\x03';
      pcVar10[4] = '\n';
      pcVar10[5] = '\n';
      pcVar10[1] = '\0';
      pcVar10[0x16] = '\x01';
      *(undefined4 *)(pcVar9 + local_2c + 0x18) = param_3;
      uVar2 = *(undefined2 *)(pcVar10 + 6);
      *(undefined2 *)local_30 = uVar2;
      *(undefined2 *)(pcVar9 + local_2c + 0x12) = uVar2;
      sVar8 = *(short *)(local_30 + -6);
      *(short *)(pcVar9 + local_2c + 0x10) = sVar8;
      *(short *)(pcVar9 + local_2c + 0x14) = sVar8;
      bVar4 = true;
    }
    pcVar10 = pcVar10 + 0x24;
    local_2c = local_2c + 0x24;
    local_30 = local_30 + 0x24;
  } while (local_2c != 0x48);
  return 1;
}

