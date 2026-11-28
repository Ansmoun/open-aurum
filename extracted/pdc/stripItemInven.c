// stripItemInven @ 0006f874

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006f8fa) */
/* WARNING: Removing unreachable block (ram,0x0006f8fa) */

undefined4 stripItemInven(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  void *__dest;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  undefined4 uVar7;
  char *pcVar8;
  void *__src;
  int iVar9;
  
  iVar9 = DAT_0006f99c + 0x6f880;
  iVar5 = *(int *)(iVar9 + DAT_0006f9a0);
  pcVar6 = *(char **)(iVar9 + DAT_0006f9a4);
  iVar2 = searchEmptyIdx(iVar5,(int)*pcVar6);
  uVar7 = 1;
  if (-1 < param_2) {
    iVar4 = *(int *)(iVar9 + DAT_0006f9a8);
    iVar3 = (int)*(short *)(iVar4 + param_2 * 0x6a);
    if (-1 < iVar3) {
      pcVar8 = *(char **)(iVar9 + DAT_0006f9ac);
      uVar7 = 0;
      if (*pcVar8 < *pcVar6) {
        __dest = (void *)(iVar2 * 0x6a + iVar5);
        __src = (void *)(iVar4 + param_2 * 0x6a);
        setItem(__dest,iVar3,(int)*(char *)((int)__src + 0x12));
        memcpy(__dest,__src,0x6a);
        *pcVar8 = *pcVar8 + '\x01';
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
          changeArmor(param_1,0);
          changeRighthand(param_1,0);
          changeLefthand(param_1,0);
          changeBoots(param_1,0);
          changeEtclayer(param_1,0);
        }
        *(undefined2 *)(iVar4 + param_2 * 0x6a) = 0xffff;
        iVar2 = getCharSetType();
        uVar7 = 0;
        if (-1 < iVar2) {
          iVar5 = *(int *)(iVar9 + DAT_0006f9b0);
          iVar3 = iVar5 + iVar2 * 8;
          changeHead(param_1,(int)*(char *)(iVar3 + 2));
          changeBody(param_1,(int)*(short *)(iVar3 + 4));
          changeSetAnim(param_1,(int)*(short *)(iVar2 * 8 + iVar5));
          uVar1 = getCurrentWeaponType();
          **(undefined1 **)(iVar9 + DAT_0006f9b4) = uVar1;
          resetMyStat(param_1);
          uVar7 = 1;
        }
      }
    }
  }
  return uVar7;
}

