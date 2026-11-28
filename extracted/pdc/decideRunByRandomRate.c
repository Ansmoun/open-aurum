// decideRunByRandomRate @ 0007bb80

bool decideRunByRandomRate(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  bool bVar3;
  
  uVar1 = getRandom(DAT_0007bbd0);
  bVar3 = false;
  if ((0 < param_1) && (bVar3 = true, param_1 < 0x65)) {
    __aeabi_idivmod(100,param_1);
    if (extraout_r1 == 0) {
      uVar2 = __divsi3(100,param_1);
      __aeabi_idivmod(uVar1,uVar2);
      bVar3 = extraout_r1_00 == 0;
    }
    else {
      __aeabi_idivmod(uVar1,100);
      bVar3 = extraout_r1_01 < param_1;
    }
  }
  return bVar3;
}

