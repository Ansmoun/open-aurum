// putMissile @ 0005b4f8

undefined8 putMissile(undefined4 param_1,short param_2,char *param_3,char *param_4,byte param_5)

{
  undefined2 uVar1;
  short sVar2;
  uint uVar3;
  int *piVar4;
  undefined2 *puVar5;
  undefined2 uVar6;
  undefined2 uStack_1e;
  char *pcVar7;
  
  uVar3 = (uint)param_5;
  uVar6 = (undefined2)param_1;
  uStack_1e = (undefined2)((uint)param_1 >> 0x10);
  piVar4 = (int *)(DAT_0005b5a4 + 0x5b50e);
  pcVar7 = param_3;
  searchMissileSlot();
  puVar5 = (undefined2 *)*piVar4;
  *puVar5 = uVar6;
  if (uVar3 != 0) {
    param_2 = param_2 << 1;
  }
  puVar5[3] = param_2;
  puVar5[1] = *(undefined2 *)(param_4 + 0x92);
  puVar5[2] = *(undefined2 *)(param_4 + 0x94);
  if (param_3 == (char *)0x0) {
    sVar2 = -1;
  }
  else {
    sVar2 = (short)*param_3;
  }
  puVar5[4] = sVar2;
  puVar5[5] = (short)*param_4;
  if (CONCAT22(uStack_1e,uVar6) == -1) {
    uVar1 = 0xb4;
    if (uVar3 == 0) {
      uVar1 = (undefined2)*(undefined4 *)(param_4 + 0x18);
    }
  }
  else {
    uVar1 = 1000;
  }
  puVar5[6] = uVar1;
  puVar5[7] = 0xe;
  if (puVar5[4] == -1) {
    puVar5[8] = (short)param_4[0x97];
  }
  else {
    uVar1 = getTargetDirection((int)*(short *)(param_4 + 0x92),(int)*(short *)(param_4 + 0x94),
                               (int)*(short *)(param_3 + 0x92),(int)*(short *)(param_3 + 0x94),uVar6
                               ,uVar3,pcVar7);
    puVar5[8] = uVar1;
  }
  puVar5[9] = 0;
  return CONCAT44(uVar3,CONCAT22(uStack_1e,uVar6));
}

