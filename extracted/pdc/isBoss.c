// isBoss @ 00057778

bool isBoss(int param_1)

{
  bool bVar1;
  
  bVar1 = false;
  if (param_1 != 0) {
    bVar1 = *(char *)(param_1 + 0x12) == '\x06';
  }
  return bVar1;
}

