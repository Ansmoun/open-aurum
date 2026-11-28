// drawGrenade @ 0005b5a8

undefined8 drawGrenade(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int extraout_r1;
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar2 = *(int *)(DAT_0005b608 + 0x5b5b2);
  do {
    pcVar3 = (char *)(iVar4 + iVar2);
    if ((*pcVar3 != '\0') && ('\x02' < pcVar3[1])) {
      iVar1 = *(int *)(DAT_0005b610 + 0x5b5d0);
      __aeabi_idivmod(**(undefined4 **)(DAT_0005b60c + 0x5b5cc),3);
      param_1 = 1;
      GRP_DrawImage(*(undefined4 *)((extraout_r1 + 0x37) * 4 + iVar1),
                    (int)*(short *)(pcVar3 + 6) -
                    (int)*(short *)(*(int *)(DAT_0005b614 + 0x5b5e8) + DAT_0005b618),
                    (int)*(short *)(pcVar3 + 8) -
                    (int)*(short *)(*(int *)(DAT_0005b614 + 0x5b5e8) + DAT_0005b61c),4,1,param_2,
                    param_3);
    }
    iVar4 = iVar4 + 0x24;
  } while (iVar4 != 0x48);
  return CONCAT44(param_2,param_1);
}

