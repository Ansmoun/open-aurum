// loadMyShield @ 000690c8

void loadMyShield(int param_1)

{
  if (-1 < *(char *)(param_1 + 0xb)) {
    checkAndCreateShield();
  }
  return;
}

