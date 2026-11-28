// checkDropObjOk @ 0005e078

undefined8 checkDropObjOk(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  short *psVar3;
  int iVar4;
  
  if ((param_4 < 0) || (param_3 < 0)) {
LAB_0005e0e0:
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    if ((param_3 < *(char *)(param_1 + DAT_0005e0e8)) &&
       ((param_4 < *(char *)(param_1 + DAT_0005e0ec) &&
        (*(char *)(param_1 + param_3 * 0x33 + param_4 + 0xd) == '\0')))) {
      psVar3 = *(short **)(DAT_0005e0f0 + 0x5e0b2);
      iVar4 = 0;
      do {
        if ((((*psVar3 != -1) && (iVar4 != param_2)) &&
            (iVar1 = cPtO(*(undefined4 *)(psVar3 + 2)), iVar1 == param_3)) &&
           (iVar1 = cPtO(*(undefined4 *)(psVar3 + 4)), iVar1 == param_4)) goto LAB_0005e0e0;
        iVar4 = iVar4 + 1;
        psVar3 = psVar3 + 0x2a;
      } while (iVar4 != 0xf);
      uVar2 = 1;
    }
  }
  return CONCAT44(param_1,uVar2);
}

