// specialFont @ 00071ea0

int specialFont(int param_1)

{
  int iVar1;
  
  iVar1 = 0x20;
  if (param_1 - 0x21U < 0x5e) {
    iVar1 = (int)*(char *)(DAT_00071eb4 + 0x71eb0 + (param_1 - 0x21U));
  }
  return iVar1;
}

