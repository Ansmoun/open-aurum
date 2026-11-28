// setHeroCharSetNumber @ 00056cf4

undefined8 setHeroCharSetNumber(undefined4 param_1)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_1c;
  
  psVar3 = *(short **)(DAT_00056d54 + 0x56d00);
  iVar6 = *(int *)(DAT_00056d58 + 0x56d02);
  iVar5 = *(int *)(DAT_00056d5c + 0x56d04);
  local_1c = 0;
  do {
    iVar2 = *(char *)(iVar6 + local_1c) * 0x16;
    sVar1 = *(short *)(iVar2 + iVar5);
    iVar4 = *(int *)(DAT_00056d60 + 0x56d1a);
    *psVar3 = sVar1;
    iVar2 = getBodyCostumeImgIdx
                      ((int)*(short *)(iVar4 + sVar1 * 0x14 + 4),(int)*(char *)(iVar5 + iVar2 + 6));
    psVar3[2] = (short)iVar2;
    *(char *)(psVar3 + 1) = (char)*(undefined2 *)(iVar4 + iVar2 * 0x14 + 2);
    psVar3 = psVar3 + 4;
    local_1c = local_1c + 1;
  } while (local_1c != 0xf);
  return CONCAT44(0xf,param_1);
}

