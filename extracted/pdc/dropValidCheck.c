// dropValidCheck @ 0005e0f4

undefined4 dropValidCheck(undefined4 param_1,int param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  
  iVar11 = *(int *)(DAT_0005e27c + 0x5e100);
  iVar13 = iVar11 + param_2 * 0x54;
  iVar3 = cPtO(*(undefined4 *)(iVar13 + 4));
  iVar13 = cPtO(*(undefined4 *)(iVar13 + 8));
  sVar2 = *(short *)(param_2 * 0x54 + iVar11);
  iVar4 = checkDropObjOk(param_1,param_2,iVar3,iVar13);
  if (iVar4 == 0) {
    iVar4 = 1;
LAB_0005e132:
    iVar7 = iVar4 + iVar3;
    iVar8 = iVar13 - iVar4;
    iVar9 = iVar4 + iVar13;
    iVar12 = iVar3 - iVar4;
    for (iVar6 = iVar12; iVar6 <= iVar7; iVar6 = iVar6 + 1) {
      iVar5 = checkDropObjOk(param_1,param_2,iVar6,iVar8);
      if (iVar5 != 0) {
        uVar14 = cOtP(iVar6);
        iVar3 = iVar11 + param_2 * 0x54;
        *(undefined4 *)(iVar3 + 4) = uVar14;
        goto LAB_0005e1ca;
      }
    }
    for (iVar6 = iVar8; iVar6 <= iVar9; iVar6 = iVar6 + 1) {
      iVar5 = checkDropObjOk(param_1,param_2,iVar12,iVar6);
      if (iVar5 != 0) {
        uVar14 = cOtP(iVar12);
        iVar3 = iVar11 + param_2 * 0x54;
        *(undefined4 *)(iVar3 + 4) = uVar14;
        iVar8 = iVar6;
        goto LAB_0005e1ca;
      }
    }
LAB_0005e1d4:
    if (iVar12 <= iVar7) {
      iVar6 = checkDropObjOk(param_1,param_2,iVar12,iVar9);
      if (iVar6 == 0) goto LAB_0005e1d2;
      uVar14 = cOtP(iVar12);
      iVar3 = iVar11 + param_2 * 0x54;
      *(undefined4 *)(iVar3 + 4) = uVar14;
      iVar8 = iVar9;
LAB_0005e1ca:
      uVar14 = cOtP(iVar8);
      *(undefined4 *)(iVar3 + 8) = uVar14;
      goto LAB_0005e270;
    }
    goto LAB_0005e20a;
  }
LAB_0005e270:
  uVar14 = 1;
  iVar3 = (int)sVar2;
  if (-1 < iVar3) {
    iVar3 = iVar3 * 9;
    iVar4 = *(int *)(DAT_0005e280 + 0x5e21c);
    uVar14 = 1;
    iVar13 = checkEquipItem((int)*(char *)(iVar3 + iVar4));
    if (iVar13 != 0) {
      cVar1 = *(char *)(iVar4 + iVar3 + 1);
      iVar11 = iVar11 + param_2 * 0x54;
      if (cVar1 == '\x03') {
        uVar10 = 2;
      }
      else {
        if (cVar1 != '\x04') {
          return 1;
        }
        uVar10 = 1;
      }
      sVar2 = createParticleObject
                        (*(undefined4 *)(iVar11 + 4),*(int *)(iVar11 + 8) + -0x12,1,uVar10,1);
      *(int *)(iVar11 + 0x1c) = (int)sVar2;
    }
  }
LAB_0005e25e:
  return uVar14;
LAB_0005e1d2:
  iVar12 = iVar12 + 1;
  goto LAB_0005e1d4;
LAB_0005e20a:
  if (iVar9 < iVar8) goto LAB_0005e264;
  iVar6 = checkDropObjOk(param_1,param_2,iVar7,iVar8);
  if (iVar6 != 0) {
    uVar14 = cOtP(iVar7);
    iVar3 = iVar11 + param_2 * 0x54;
    *(undefined4 *)(iVar3 + 4) = uVar14;
    uVar14 = cOtP(iVar8);
    *(undefined4 *)(iVar3 + 8) = uVar14;
    goto LAB_0005e270;
  }
  iVar8 = iVar8 + 1;
  goto LAB_0005e20a;
LAB_0005e264:
  iVar4 = iVar4 + 1;
  if (iVar4 == 5) goto LAB_0005e26c;
  goto LAB_0005e132;
LAB_0005e26c:
  uVar14 = 0;
  goto LAB_0005e25e;
}

