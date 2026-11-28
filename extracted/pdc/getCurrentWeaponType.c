// getCurrentWeaponType @ 0006b338

undefined8 getCurrentWeaponType(undefined4 param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  
  cVar2 = -1;
  iVar5 = DAT_0006b438 + 0x6b344;
  iVar3 = (int)*(short *)(*(int *)(iVar5 + DAT_0006b43c) + 0x13e);
  if (-1 < iVar3) {
    cVar2 = *(char *)(iVar3 * 9 + *(int *)(iVar5 + DAT_0006b440));
  }
  iVar3 = (int)*(short *)(*(int *)(iVar5 + DAT_0006b43c) + 0x1a8);
  cVar7 = -1;
  if (-1 < iVar3) {
    cVar7 = *(char *)(iVar3 * 9 + *(int *)(iVar5 + DAT_0006b440));
  }
  iVar6 = (int)cVar2;
  iVar3 = getItemWeaponStyle(iVar6);
  pcVar4 = *(char **)(iVar5 + DAT_0006b444);
  if (iVar3 == -1) {
LAB_0006b3d0:
    cVar2 = -1;
    iVar3 = (int)*pcVar4;
    if (-1 < iVar3) {
      freeAttackEffectImages(**(char **)(iVar5 + DAT_0006b448) * 5 + iVar3);
    }
    goto LAB_0006b41e;
  }
  iVar3 = getItemWeaponStyle(iVar6);
  if (iVar3 != 2) {
    iVar8 = (int)cVar7;
    iVar3 = getItemWeaponStyle(iVar8);
    if (iVar3 == 3) {
      iVar3 = 0;
    }
    else {
      iVar1 = getItemWeaponStyle(iVar6);
      iVar3 = 0;
      if (iVar1 != 0) {
        iVar1 = getItemWeaponStyle(iVar6);
        iVar3 = 1;
        if (iVar1 != 1) goto LAB_0006b3d0;
      }
      if (iVar8 != -1) {
        iVar3 = getItemWeaponStyle(iVar6);
        if (iVar3 != 1) {
          iVar6 = getItemWeaponStyle(iVar8);
          iVar3 = 3;
          if (iVar6 != 1) goto LAB_0006b426;
        }
        iVar3 = 4;
      }
    }
  }
LAB_0006b426:
  cVar2 = (char)iVar3;
  iVar3 = (int)*pcVar4;
  if (cVar2 != iVar3) {
    pcVar4 = *(char **)(iVar5 + DAT_0006b448);
    if (-1 < iVar3) {
      freeAttackEffectImages(*pcVar4 * 5 + iVar3);
    }
    setWeaponEffectDataIndex(*pcVar4 * 5 + (int)cVar2);
    loadAttackEffectImages();
  }
LAB_0006b41e:
  return CONCAT44(param_1,(int)cVar2);
}

