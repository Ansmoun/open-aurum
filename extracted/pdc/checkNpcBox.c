// checkNpcBox @ 0003447c

undefined8 checkNpcBox(int param_1,int param_2,int param_3)

{
  char cVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = *(int *)(DAT_00034518 + 0x34488);
  iVar3 = cPtO((int)*(short *)(param_2 + 0x92) + *(char *)(param_3 * 2 + iVar5) * 0x12);
  iVar5 = cPtO((int)*(short *)(param_2 + 0x94) + *(char *)(iVar5 + param_3 * 2 + 1) * 0x12);
  if ((iVar5 < 0) || (iVar3 < 0)) {
    uVar4 = 1;
  }
  else {
    uVar4 = 1;
    if ((((iVar3 < *(char *)(param_1 + DAT_0003451c)) && (iVar5 < *(char *)(param_1 + DAT_00034520))
         ) && (cVar1 = *(char *)(param_1 + iVar3 * 0x33 + iVar5 + DAT_00034524 + 4), uVar4 = 0,
              cVar1 != -1)) &&
       ((uVar4 = 1, cVar1 != 0x7f &&
        (sVar2 = *(short *)(*(int *)(DAT_00034528 + 0x344fc) + cVar1 * 0x1e0 + 0xa6), sVar2 != 2))))
    {
      uVar4 = (uint)(sVar2 == 1);
    }
  }
  return CONCAT44(param_1,uVar4);
}

