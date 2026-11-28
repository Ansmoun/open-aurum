// getBodyCostumeImgIdx @ 0006993c

int getBodyCostumeImgIdx(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  
  iVar2 = 0;
  sVar1 = 0;
  do {
    psVar3 = (short *)(iVar2 + *(int *)(DAT_00069974 + 0x69948));
    if ((*psVar3 == param_1) && (psVar3[1] == param_2)) goto LAB_0006996e;
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 4;
  } while (iVar2 != 0x2b0);
  sVar1 = (short)DAT_00069978;
LAB_0006996e:
  return (int)sVar1;
}

