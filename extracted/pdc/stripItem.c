// stripItem @ 0006f9b8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006f9d6) */
/* WARNING: Removing unreachable block (ram,0x0006f9d6) */

void stripItem(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (-1 < param_2) {
    iVar2 = (int)*(short *)(param_2 * 0x6a + *(int *)(DAT_0006fa64 + 0x6f9ca));
    if (-1 < iVar2) {
      switch(param_2) {
      case 1:
        freeMyHelmet(param_1);
        break;
      case 3:
        freeMySword(param_1);
        break;
      case 4:
        freeMyShield(param_1);
        break;
      case 6:
        changeArmor(param_1,0,param_2 * 0x6a,iVar2,param_4);
        changeRighthand(param_1,0);
        changeLefthand(param_1,0);
        changeBoots(param_1,0);
        changeEtclayer(param_1,0);
      }
      iVar2 = getCharSetType();
      if (-1 < iVar2) {
        iVar4 = *(int *)(DAT_0006fa68 + 0x6fa32);
        iVar3 = iVar4 + iVar2 * 8;
        changeHead(param_1,(int)*(char *)(iVar3 + 2));
        changeBody(param_1,(int)*(short *)(iVar3 + 4));
        changeSetAnim(param_1,(int)*(short *)(iVar2 * 8 + iVar4));
        uVar1 = getCurrentWeaponType();
        **(undefined1 **)(DAT_0006fa6c + 0x6fa58) = uVar1;
        resetMyStat(param_1);
      }
    }
  }
  return;
}

