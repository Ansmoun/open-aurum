// putPackageItemToInven @ 000769dc

void putPackageItemToInven(short *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *param3;
  char *pcVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int *piVar9;
  short local_108 [54];
  char local_9c [128];
  int local_1c;
  
  piVar9 = *(int **)(DAT_00076ad4 + 0x769e8);
  local_1c = *piVar9;
  iVar2 = getPackageItemIndex((int)*param_1);
  sVar1 = *param_1;
  local_9c[0] = '\0';
  memset(local_108,0,0x6a);
  memcpy(local_108,param_1,0x6a);
  iVar3 = useItem((int)local_108[0],**(undefined4 **)(DAT_00076ad8 + 0x76a20),0xffffffff);
  if (iVar3 == 0) {
    setPopupInfo(0,0xffffffff,DAT_00076adc + 0x76a3c,DAT_00076ae0,0xffffffff,1);
  }
  iVar8 = 0;
  iVar3 = *(int *)(DAT_00076ae4 + 0x76a50);
  while( true ) {
    iVar6 = iVar2 * 0x16 + iVar3 + iVar8;
    iVar4 = (int)*(short *)(iVar6 + 2);
    if ((-1 < iVar4) && (iVar4 = putItemToInven(iVar4,(int)*(short *)(iVar6 + 4),0), iVar4 != 0))
    break;
    iVar8 = iVar8 + 4;
    if (iVar8 == 0x14) {
      pcVar5 = (char *)getLocalizedString(sVar1 * 0x2d + *(int *)(DAT_00076aec + 0x76a94));
      param3 = (char *)getLocalizedString(DAT_00076af0 + 0x76aa2);
      sprintf(local_9c,(char *)(DAT_00076af4 + 0x76aae),pcVar5,param3);
      pcVar5 = local_9c;
      uVar7 = DAT_00076af8;
LAB_00076ac0:
      setPopupInfo(0,0xffffffff,pcVar5,uVar7,0xffffffff,1);
      if (local_1c != *piVar9) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  }
  pcVar5 = (char *)(DAT_00076ae8 + 0x76a78);
  uVar7 = DAT_00076ae0;
  goto LAB_00076ac0;
}

