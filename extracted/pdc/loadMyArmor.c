// loadMyArmor @ 00069130

void loadMyArmor(int param_1)

{
  if (-1 < *(char *)(param_1 + 0xc)) {
    checkAndCreateArmor();
  }
  return;
}

