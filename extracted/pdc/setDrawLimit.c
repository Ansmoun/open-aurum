// setDrawLimit @ 00033e78

void setDrawLimit(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  short extraout_r1;
  short extraout_r1_00;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = DAT_00033fa8;
  iVar4 = DAT_00033fa4;
  iVar6 = (int)*(short *)(param_1 + DAT_00033fa0);
  if (iVar6 < 0) {
    *(int *)(param_1 + DAT_00033fa4) = -iVar6;
    *(undefined4 *)(param_1 + iVar5) = 0;
  }
  else {
    __aeabi_idivmod(iVar6,0x12,param_3,DAT_00033fa0,param_4);
    *(int *)(param_1 + iVar4) = -(int)extraout_r1;
    sVar1 = __divsi3(iVar6,0x12);
    *(int *)(param_1 + DAT_00033fa8) = (int)sVar1;
  }
  sVar1 = __divsi3((int)*(short *)(param_1 + DAT_00033fac),0x12);
  iVar6 = DAT_00033fb4;
  iVar5 = DAT_00033fb0;
  *(int *)(param_1 + DAT_00033fb0) = (int)sVar1;
  iVar2 = (int)*(char *)(param_1 + iVar6);
  if (iVar2 <= sVar1) {
    *(int *)(param_1 + iVar5) = iVar2 + -1;
  }
  iVar2 = DAT_00033fc0;
  iVar5 = DAT_00033fbc;
  iVar7 = (int)*(short *)(param_1 + DAT_00033fb8);
  if (iVar7 < 0) {
    *(int *)(param_1 + DAT_00033fbc) = -iVar7;
    *(undefined4 *)(param_1 + iVar2) = 0;
  }
  else {
    __aeabi_idivmod(iVar7,0x12,iVar6,DAT_00033fb8,param_4);
    *(int *)(param_1 + iVar5) = -(int)extraout_r1_00;
    sVar1 = __divsi3(iVar7,0x12);
    *(int *)(param_1 + DAT_00033fc0) = (int)sVar1;
  }
  sVar1 = __divsi3((int)*(short *)(param_1 + DAT_00033fc4),0x12);
  iVar2 = DAT_00033fcc;
  iVar6 = DAT_00033fc8;
  *(int *)(param_1 + DAT_00033fc8) = (int)sVar1;
  iVar7 = (int)*(char *)(param_1 + iVar2);
  if (iVar7 <= sVar1) {
    *(int *)(param_1 + iVar6) = iVar7 + -1;
  }
  iVar7 = DAT_00033fd0;
  iVar3 = *(int *)(param_1 + DAT_00033fa8);
  if (iVar3 < 5) {
    *(undefined4 *)(param_1 + DAT_00033fd4) = 0;
    iVar4 = *(int *)(param_1 + iVar4) + iVar3 * -0x12;
  }
  else {
    *(int *)(param_1 + DAT_00033fd4) = iVar3 + -5;
    iVar4 = *(int *)(param_1 + iVar4) + -0x5a;
  }
  *(int *)(param_1 + iVar7) = iVar4;
  iVar4 = DAT_00033fdc;
  iVar7 = *(int *)(param_1 + DAT_00033fc0);
  if (iVar7 < 1) {
    *(undefined4 *)(param_1 + DAT_00033fd8) = 0;
    iVar5 = *(int *)(param_1 + iVar5) + iVar7 * -0x12;
  }
  else {
    *(int *)(param_1 + DAT_00033fd8) = iVar7 + -1;
    iVar5 = *(int *)(param_1 + iVar5) + -0x12;
  }
  *(int *)(param_1 + iVar4) = iVar5;
  iVar4 = DAT_00033fb4;
  iVar5 = *(int *)(param_1 + DAT_00033fb0) + 0x12;
  *(int *)(param_1 + 0x5180) = iVar5;
  if (*(char *)(param_1 + iVar4) <= iVar5) {
    *(int *)(param_1 + 0x5180) = *(char *)(param_1 + iVar4) + -1;
  }
  iVar4 = DAT_00033fe0;
  iVar5 = *(int *)(param_1 + iVar6) + 0x12;
  *(int *)(param_1 + DAT_00033fe0) = iVar5;
  iVar6 = (int)*(char *)(param_1 + iVar2);
  if (iVar6 <= iVar5) {
    *(int *)(param_1 + iVar4) = iVar6 + -1;
  }
  return;
}

