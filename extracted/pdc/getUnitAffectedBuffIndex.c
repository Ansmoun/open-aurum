// getUnitAffectedBuffIndex @ 00066a84

int getUnitAffectedBuffIndex(int param_1)

{
  int iVar1;
  
  if (param_1 - 0x37U < 7) {
    iVar1 = (int)*(char *)(DAT_00066a98 + 0x66a90 + (param_1 - 0x37U));
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

