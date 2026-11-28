// isThisPortalUnit @ 0006b804

undefined4 isThisPortalUnit(int param_1)

{
  int iVar1;
  
  iVar1 = (int)*(short *)(param_1 + 2);
  if (iVar1 < 0x10d) {
    if ((iVar1 < 0x104) && ((iVar1 < 0x53 || ((0x56 < iVar1 && (0x10 < iVar1 - 0x58U)))))) {
      return 0;
    }
  }
  else {
    if (iVar1 < 0x10e) {
      return 0;
    }
    if ((DAT_0006b848 < iVar1) && (6 < iVar1 - 0x113U)) {
      return 0;
    }
  }
  return 1;
}

