// searchUnitByPos @ 00059220

undefined8 searchUnitByPos(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  iVar2 = *(int *)(DAT_00059268 + 0x5922c);
  iVar3 = 0;
  psVar4 = (short *)(iVar2 + 0x92);
  while ((iVar1 = cPtO((int)*psVar4), iVar1 != param_1 ||
         (iVar1 = cPtO((int)psVar4[1]), iVar1 != param_2))) {
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 0xf0;
    if (iVar3 == 0x28) {
      iVar2 = 0;
LAB_00059264:
      return CONCAT44(param_1,iVar2);
    }
  }
  iVar2 = iVar2 + iVar3 * 0x1e0;
  goto LAB_00059264;
}

