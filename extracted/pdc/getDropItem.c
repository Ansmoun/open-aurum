// getDropItem @ 0005e7f8

undefined8 getDropItem(short *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int extraout_r1;
  int extraout_r1_00;
  short *psVar2;
  int iVar3;
  char *param0;
  int *piVar4;
  undefined4 uVar5;
  char *pcVar6;
  short *__src;
  
  iVar3 = DAT_0005e968 + 0x5e804;
  psVar2 = param_1;
  if (param_1 == (short *)0x0) {
    uVar5 = 0;
    goto LAB_0005e964;
  }
  iVar1 = (int)*param_1;
  uVar5 = 0;
  if (iVar1 == -1) goto LAB_0005e964;
  if (iVar1 == -2) {
    iVar1 = *(int *)(param_1 + 6);
    if (*(short *)(**(short **)(iVar3 + DAT_0005e970) * 0x24 + *(int *)(iVar3 + DAT_0005e974)) == 1)
    {
      **(int **)(iVar3 + DAT_0005e978) = **(int **)(iVar3 + DAT_0005e978) + (int)(short)iVar1;
    }
    else {
      **(int **)(iVar3 + DAT_0005e97c) = **(int **)(iVar3 + DAT_0005e97c) + iVar1;
      pcVar6 = (char *)getLocalizedString(*(undefined4 *)(iVar3 + DAT_0005e980));
      param0 = *(char **)(iVar3 + DAT_0005e984);
      sprintf(param0,(char *)(DAT_0005e988 + 0x5e866),iVar1,pcVar6);
      settingDisplayTxt(param0,DAT_0005e98c);
    }
  }
  else {
    if (iVar1 != DAT_0005e96c) {
      iVar1 = putItemToInven(iVar1,1,(int)(char)param_1[8],DAT_0005e96c,param_1,param_2,param_3);
      if (iVar1 == 3) {
        if ((param_2 != 0) &&
           (__aeabi_idivmod(*(undefined4 *)(param_1 + 0xc),0xdc), extraout_r1 != 0))
        goto LAB_0005e964;
        iVar1 = DAT_0005e99c;
      }
      else {
        if (iVar1 != 4) {
          iVar1 = getItemStrColor((int)(char)param_1[8]);
          if (iVar1 == DAT_0005e9a4) {
            iVar1 = DAT_0005e98c;
          }
          __src = param_1 + 0x11;
          settingDisplayTxt(__src,iVar1);
          iVar1 = getWeaponItemType((int)*param_1);
          if (iVar1 != -1) {
            pcVar6 = *(char **)(iVar3 + DAT_0005e9a8);
            iVar3 = *(int *)(iVar3 + DAT_0005e9ac);
            psVar2 = (short *)(int)(char)param_1[8];
            setItemLevel((*pcVar6 + -1) * 0x6a + iVar3,(int)*param_1,psVar2,(int)param_1[0x10]);
            iVar1 = (*pcVar6 + -1) * 0x6a;
            strncpy((char *)(iVar3 + iVar1 + 0x2a),(char *)__src,0x32);
            *(undefined1 *)(iVar3 + iVar1 + 0x5b) = 0;
          }
          goto LAB_0005e950;
        }
        if ((param_2 != 0) &&
           (__aeabi_idivmod(*(undefined4 *)(param_1 + 0xc),0xdc), extraout_r1_00 != 0))
        goto LAB_0005e964;
        iVar1 = DAT_0005e9a0;
      }
      settingDisplayTxt(*(undefined4 *)(iVar3 + iVar1),0xff0000);
      goto LAB_0005e964;
    }
    piVar4 = *(int **)(iVar3 + DAT_0005e990);
    if (*piVar4 <= DAT_0005e994) {
      setSimpleInfo(DAT_0005e998 + 0x5e888);
      *piVar4 = *piVar4 + 1;
      saveGemData();
    }
  }
LAB_0005e950:
  *param_1 = -1;
  uVar5 = 1;
  if (-1 < *(int *)(param_1 + 0xe)) {
    freeParticleObjectUsingIndex();
    param_1[0xe] = -1;
    param_1[0xf] = -1;
  }
LAB_0005e964:
  return CONCAT44(psVar2,uVar5);
}

