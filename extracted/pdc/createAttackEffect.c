// createAttackEffect @ 00032fec

void createAttackEffect(int param_1,int param_2,int param_3)

{
  char cVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char cVar9;
  
  cVar1 = *(char *)(param_1 + 0x97);
  iVar8 = 0;
  iVar6 = *(int *)(DAT_0003308c + 0x3300e);
  do {
    iVar7 = (int)*(char *)(param_2 * 0x29 + iVar6 + iVar8);
    if (iVar7 < 0) {
      return;
    }
    if (iVar7 == param_3) {
      iVar7 = (int)*(short *)(param_2 * 0x52 + *(int *)(DAT_00033090 + 0x33030) + iVar8 * 2);
      cVar2 = *(char *)(param_2 * 0x29 + *(int *)(DAT_00033094 + 0x33040) + iVar8);
      cVar9 = '\x01';
      if ((cVar2 != '\x02') && (cVar9 = '\0', cVar1 != 4)) {
        cVar9 = cVar2;
      }
      sVar3 = *(short *)(param_1 + 0x92);
      sVar4 = *(short *)(param_1 + 0x94);
      uVar5 = getEffectTotalFrame(iVar7);
      createEffectObject((int)sVar3,(int)sVar4,cVar9,(int)cVar1,iVar7,uVar5);
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 != 0x29);
  return;
}

