// wearItemWithData @ 000765e0

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00076606) */
/* WARNING: Removing unreachable block (ram,0x00076606) */

void wearItemWithData(undefined4 param_1,short *param_2,int param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  if ((param_2 != (short *)0x0) && (-1 < param_3)) {
    stripItem(param_1,param_3,param_3,param_4,param_4);
    uVar2 = getCostumeImgNo((int)*param_2);
    switch(param_3) {
    case 1:
      changeHelmet(param_1,uVar2);
      break;
    case 3:
      changeSword(param_1,uVar2);
      break;
    case 4:
      changeShield(param_1,uVar2);
      break;
    case 6:
      changeArmor(param_1,uVar2);
      uVar3 = getRighthandCostumeImgNo(uVar2);
      changeRighthand(param_1,uVar3);
      uVar3 = getLefthandCostumeImgNo(uVar2);
      changeLefthand(param_1,uVar3);
      uVar3 = getBootsCostumeImgNo(uVar2);
      changeBoots(param_1,uVar3);
      uVar2 = getEtclayerCostumeImgNo(uVar2);
      changeEtclayer(param_1,uVar2);
    }
    iVar4 = getCharSetType();
    iVar5 = DAT_000766b4;
    if (-1 < iVar4) {
      setHeroCharSetNumber();
      iVar6 = *(int *)(iVar5 + 0x76680);
      iVar5 = iVar6 + iVar4 * 8;
      changeHead(param_1,(int)*(char *)(iVar5 + 2));
      changeBody(param_1,(int)*(short *)(iVar5 + 4));
      changeSetAnim(param_1,(int)*(short *)(iVar4 * 8 + iVar6));
      uVar1 = getCurrentWeaponType();
      **(undefined1 **)(DAT_000766b8 + 0x766aa) = uVar1;
      resetMyStat(param_1);
    }
  }
  return;
}

