// getPackageItemIndex @ 000766d0

int getPackageItemIndex(int param_1)

{
  int iVar1;
  
  iVar1 = checkPackageItem();
  if (iVar1 == 0) {
    param_1 = -1;
  }
  else {
    param_1 = param_1 + DAT_000766e8;
  }
  return param_1;
}

