// getDecimalNumber @ 0007bcae

void getDecimalNumber(int param_1,undefined4 *param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 extraout_r1;
  
  uVar1 = __divsi3(param_1,param_3,param_3,param_4,param_4);
  *param_2 = uVar1;
  uVar1 = __divsi3(param_1 * param_4 * 10,param_3);
  __aeabi_idivmod(uVar1,param_4 * 10);
  param_2[1] = extraout_r1;
  return;
}

