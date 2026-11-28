// setPopupPos @ 000377fc

void setPopupPos(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = *(int **)(DAT_00037850 + 0x37806);
  piVar4[4] = 0xf0;
  iVar1 = DAT_00037854;
  piVar4[5] = param_1;
  iVar3 = **(int **)(iVar1 + 0x37810);
  piVar4[2] = iVar3 + -0x78;
  iVar1 = DAT_00037858;
  *piVar4 = iVar3;
  iVar2 = **(int **)(iVar1 + 0x37820) - (param_1 >> 1);
  piVar4[1] = **(int **)(iVar1 + 0x37820);
  piVar4[0xc] = 0x50;
  piVar4[3] = iVar2;
  piVar4[0xd] = 0x16;
  iVar1 = iVar2 + param_1 + -0x21;
  piVar4[6] = iVar3 + -0x28;
  piVar4[7] = iVar1;
  piVar4[8] = iVar3 + -0x50;
  piVar4[9] = iVar1;
  piVar4[10] = iVar3 + 0xf;
  piVar4[0xb] = iVar1;
  return;
}

