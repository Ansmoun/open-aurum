// writeDataLong @ 000596b8

void writeDataLong(uint param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  piVar5 = *(int **)(DAT_000598e0 + 0x596c4);
  piVar4 = *(int **)(DAT_000598e4 + 0x596d0);
  cVar1 = (char)param_1;
  if (param_2 < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4) = cVar1;
  uVar2 = param_2 >> 0x1f;
  cVar1 = (char)((uVar2 >> 0x18) + param_1 >> 8);
  if ((int)(param_2 + (uint)CARRY4(uVar2 >> 0x18,param_1)) < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4 + 1) = cVar1;
  cVar1 = (char)((uVar2 >> 0x10) + param_1 >> 0x10);
  if ((int)(param_2 + (uint)CARRY4(uVar2 >> 0x10,param_1)) < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4 + 2) = cVar1;
  cVar1 = (char)((uVar2 >> 8) + param_1 >> 0x18);
  if ((int)(param_2 + (uint)CARRY4(uVar2 >> 8,param_1)) < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4 + 3) = cVar1;
  iVar3 = param_2 + (uint)CARRY4(uVar2,param_1);
  cVar1 = (char)iVar3;
  if (iVar3 < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4 + 4) = cVar1;
  iVar3 = (uVar2 >> 0x18) + param_2 + (uint)CARRY4(uVar2 >> 0x18 | uVar2 << 8,param_1);
  cVar1 = (char)((uint)iVar3 >> 8);
  if (iVar3 < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4 + 5) = cVar1;
  iVar3 = (uVar2 >> 0x10) + param_2 + (uint)CARRY4(uVar2 >> 0x10 | uVar2 << 0x10,param_1);
  cVar1 = (char)((uint)iVar3 >> 0x10);
  if (iVar3 < 0) {
    cVar1 = ((byte)DAT_000598e8 | cVar1 - 1U) + 1;
  }
  *(char *)(*piVar5 + *piVar4 + 6) = cVar1;
  *(char *)(*piVar5 + *piVar4 + 7) =
       (char)((uVar2 >> 8) + param_2 + (uint)CARRY4(uVar2 >> 8 | uVar2 << 0x18,param_1) >> 0x18);
  *piVar4 = *piVar4 + 8;
  return;
}

