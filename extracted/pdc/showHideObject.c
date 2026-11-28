// showHideObject @ 00055e28

void showHideObject(int param_1,int param_2,int param_3)

{
  char cVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  short sVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short *psVar10;
  undefined2 local_28;
  
  cVar1 = *(char *)(param_1 + DAT_00055ef8);
  sVar5 = 0;
  iVar4 = DAT_00055efc + 0x55e40;
  cVar6 = '\0';
  iVar8 = param_1;
  do {
    if ((int)cVar1 <= (int)sVar5) {
      return;
    }
    iVar7 = 0;
    cVar2 = *(char *)(param_1 + DAT_00055f0c);
    for (sVar3 = 0; (int)sVar3 < (int)cVar2; sVar3 = sVar3 + 1) {
      iVar9 = (int)cVar6;
      if (3 < iVar9) {
        return;
      }
      if (param_3 == 0) {
        if (((int)*(short *)(iVar9 * 2 + *(int *)(iVar4 + DAT_00055f04)) == (int)sVar5) &&
           ((int)*(short *)(iVar9 * 2 + *(int *)(iVar4 + DAT_00055f08)) == (int)sVar3)) {
          cVar6 = cVar6 + '\x01';
          local_28 = (undefined2)param_2;
          *(undefined2 *)(iVar8 + iVar7 + DAT_00055f00) = local_28;
        }
      }
      else {
        psVar10 = (short *)(iVar8 + iVar7 + DAT_00055f00);
        if (*psVar10 == param_2) {
          cVar6 = cVar6 + '\x01';
          *(short *)(iVar9 * 2 + *(int *)(iVar4 + DAT_00055f04)) = sVar5;
          *(short *)(iVar9 * 2 + *(int *)(iVar4 + DAT_00055f08)) = sVar3;
          *psVar10 = -1;
        }
      }
      iVar7 = iVar7 + 2;
    }
    sVar5 = sVar5 + 1;
    iVar8 = iVar8 + 0x66;
  } while( true );
}

