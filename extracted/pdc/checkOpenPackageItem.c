// checkOpenPackageItem @ 000768ec

uint checkOpenPackageItem(short *param_1)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  short extraout_r1;
  short extraout_r1_00;
  char *pcVar5;
  uint uVar6;
  int iVar7;
  short *psVar8;
  int local_28;
  
  iVar3 = getPackageItemIndex((int)*param_1);
  iVar7 = DAT_000769c4 + 0x76902;
  pcVar5 = *(char **)(iVar7 + DAT_000769c8);
  psVar8 = (short *)(iVar3 * 0x16 + 2 + *(int *)(iVar7 + DAT_000769cc));
  uVar6 = (int)*pcVar5 - 1;
  local_28 = 5;
  do {
    uVar1 = psVar8[1];
    iVar3 = (int)*psVar8;
    if (-1 < iVar3) {
      iVar4 = searchItemFromInven(iVar3);
      if ((iVar4 == 0) || (*(char *)(*(int *)(iVar7 + DAT_000769d0) + iVar3 * 9 + 5) != '\0')) {
        uVar6 = uVar6 + 1;
      }
      else {
        iVar3 = getItemTotalCount(*(undefined4 *)(iVar7 + DAT_000769d4),(int)*pcVar5,iVar3);
        __aeabi_idivmod(iVar3,0x32);
        iVar4 = (int)(short)uVar1;
        if (extraout_r1 != 0) {
          if (iVar3 + iVar4 < 0x33) goto LAB_0007699e;
          iVar4 = (int)(((uVar1 - 0x32) + iVar3) * 0x10000) >> 0x10;
        }
        sVar2 = __divsi3(iVar4,0x32);
        __aeabi_idivmod(iVar4,0x32);
        uVar6 = (uVar6 + sVar2 + 1) - (uint)(extraout_r1_00 == 0);
      }
    }
LAB_0007699e:
    psVar8 = psVar8 + 2;
    local_28 = local_28 + -1;
    if (local_28 == 0) {
      return (((int)**(char **)(iVar7 + DAT_000769d8) >> 0x1f) - ((int)uVar6 >> 0x1f)) +
             (uint)(uVar6 <= (uint)(int)**(char **)(iVar7 + DAT_000769d8)) & 0xff;
    }
  } while( true );
}

