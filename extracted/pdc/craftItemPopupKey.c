// craftItemPopupKey @ 0003b274

bool craftItemPopupKey(void)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = questionPopupKey();
  bVar2 = false;
  if (iVar1 != 0) {
    bVar2 = **(char **)(DAT_0003b290 + 0x3b286) == '\0';
  }
  return bVar2;
}

