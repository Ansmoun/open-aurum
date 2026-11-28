// handleLogo @ 00038db4

undefined4 handleLogo(uint param_1)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  undefined8 uVar4;
  
  iVar2 = getLogoStatus();
  if (iVar2 == 1) {
    uVar4 = getProcessTime();
    iVar2 = (int)((ulonglong)uVar4 >> 0x20);
    if (((int)param_1 >> 0x1f < iVar2) ||
       ((iVar2 == (int)param_1 >> 0x1f && (param_1 < (uint)uVar4)))) {
      setLogoStatus(2);
    }
  }
  else {
    if (iVar2 == 2) {
      psVar3 = *(short **)(DAT_00038e38 + 0x38e12);
      sVar1 = *psVar3;
      *psVar3 = sVar1 + -0xf;
      if ((short)(sVar1 + -0xf) < 1) {
        *psVar3 = 0;
        freeTmpImgs();
        return 1;
      }
      return 0;
    }
    if (iVar2 == 0) {
      psVar3 = *(short **)(DAT_00038e34 + 0x38dd0);
      sVar1 = *psVar3;
      *psVar3 = sVar1 + 0xf;
      if ((short)(sVar1 + 0xf) < 0xff) {
        return 0;
      }
      *psVar3 = 0xff;
      setLogoStatus(1);
      setProcessTime();
      return 0;
    }
  }
  return 0;
}

