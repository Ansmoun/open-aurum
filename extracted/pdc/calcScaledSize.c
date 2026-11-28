// calcScaledSize @ 0005fa5c

void calcScaledSize(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = __floatsisf();
  uVar2 = __floatsisf(param_2);
  uVar2 = __mulsf3(uVar2,DAT_0005fa88);
  uVar2 = __addsf3(uVar2,0x3f800000);
  __mulsf3(uVar1,uVar2);
  __fixsfsi();
  return;
}

