// getColotInt @ 0007cb1c

uint getColotInt(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  __mulsf3(param_3,DAT_0007cb54);
  uVar1 = __fixsfsi();
  __mulsf3(param_2,DAT_0007cb54);
  iVar2 = __fixsfsi();
  __mulsf3(param_1,DAT_0007cb54);
  iVar3 = __fixsfsi();
  return iVar3 << 0x10 | iVar2 << 8 | uVar1;
}

