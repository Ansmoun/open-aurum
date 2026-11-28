// getItemStrColor @ 00039b40

undefined4 getItemStrColor(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 & 0xff) < 5) {
    uVar1 = *(undefined4 *)(&UNK_00039b66 + DAT_00039b58 + (param_1 & 0xff) * 4);
  }
  return uVar1;
}

