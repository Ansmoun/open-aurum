// searchDialogCheck @ 00034d40

int searchDialogCheck(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  int local_2c;
  
  iVar9 = DAT_00034e5c + 0x34d4e;
  local_2c = 0;
  iVar10 = 0;
  do {
    if (*(int *)(param_1 + DAT_00034e70) <= iVar10) {
      return -1;
    }
    iVar5 = *(int *)(iVar9 + DAT_00034e60);
    psVar8 = (short *)(local_2c + iVar5);
    if (((*psVar8 == 2) && ((ushort)(psVar8[1] - 1U) < 2)) &&
       (iVar2 = checkEvent(param_1,iVar10,0), iVar2 != 0)) {
      iVar6 = (short)(psVar8[6] & (short)~(psVar8[6] >> 0xf) >> 0xf) * 10;
      psVar7 = (short *)(iVar5 + (iVar6 + 0xf + iVar10 * 0x80) * 2);
      for (iVar2 = 0; iVar2 < *(short *)(iVar5 + (iVar10 * 0x80 + iVar6 + 7) * 2); iVar2 = iVar2 + 1
          ) {
        if (((*psVar7 == 9) && (psVar7[1] == param_2)) && (psVar7[2] == param_3)) {
          if (psVar8[1] == 1) {
            iVar4 = (int)psVar8[4] + psVar8[3] * 0x33 + param_1;
            iVar3 = DAT_00034e64;
          }
          else {
            if (psVar8[1] != 2) goto LAB_00034e34;
            iVar4 = (int)psVar8[4] + psVar8[3] * 0x33 + param_1;
            iVar3 = DAT_00034e68;
          }
          cVar1 = *(char *)(iVar4 + iVar3 + 4);
          if (cVar1 != -1) {
            return (int)*(char *)(cVar1 * 0x1e0 + *(int *)(iVar9 + DAT_00034e6c));
          }
        }
LAB_00034e34:
        psVar7 = psVar7 + 10;
      }
    }
    iVar10 = iVar10 + 1;
    local_2c = local_2c + 0x100;
  } while( true );
}

