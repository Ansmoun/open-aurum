// runEventOneLine @ 000375b8

undefined8 runEventOneLine(int param_1,int param_2)

{
  int iVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_20;
  
  iVar5 = 0;
  *(undefined4 *)(param_1 + DAT_000376b4) = 0;
  local_20 = param_1;
  for (iVar4 = 0; iVar4 < *(int *)(param_1 + DAT_000376d8); iVar4 = iVar4 + 1) {
    iVar3 = param_1 + param_2 * 0xc;
    local_20 = iVar3 + DAT_000376bc;
    psVar2 = (short *)(iVar5 + *(int *)(DAT_000376b8 + 0x375d8));
    if ((((*psVar2 == *(short *)(local_20 + 6)) &&
         (local_20 = iVar3 + DAT_000376c0, psVar2[1] == *(short *)(local_20 + 6))) &&
        (local_20 = iVar3 + DAT_000376c4, psVar2[2] == *(short *)(local_20 + 6))) &&
       (((local_20 = iVar3 + DAT_000376c8, psVar2[3] == *(short *)(local_20 + 6) &&
         (local_20 = iVar3 + DAT_000376cc, psVar2[4] == *(short *)(local_20 + 6))) &&
        ((psVar2[5] == *(short *)(iVar3 + DAT_000376d0 + 6) &&
         (iVar1 = checkEvent(param_1,iVar4,1), iVar3 = DAT_000376b4, iVar1 != 0)))))) {
      iVar1 = *(int *)(param_1 + DAT_000376b4);
      *(short *)((iVar1 + DAT_000376d4) * 2 + param_1) = (short)iVar4;
      *(int *)(param_1 + iVar3) = iVar1 + 1;
    }
    iVar5 = iVar5 + 0x100;
  }
  iVar4 = param_1;
  iVar5 = 0;
  while( true ) {
    iVar4 = iVar4 + 2;
    iVar3 = *(int *)(param_1 + DAT_000376b4);
    if (iVar3 <= iVar5) break;
    runResult(param_1,(int)*(short *)(iVar4 + DAT_000376dc));
    iVar5 = iVar5 + 1;
  }
  return CONCAT44(local_20,(uint)((iVar3 >> 0x1f) - iVar3) >> 0x1f);
}

