// setScreenEffect @ 00077904

void setScreenEffect(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,
                    undefined4 param_5)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)(DAT_00077920 + 0x7790c);
  puVar1[3] = param_4;
  puVar1[4] = 0xffffffff;
  *puVar1 = param_1;
  *(undefined1 *)(puVar1 + 1) = param_2;
  puVar1[2] = param_3;
  puVar1[5] = param_5;
  return;
}

