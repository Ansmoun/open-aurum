// eventGateCheck @ 00034658

undefined8 eventGateCheck(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_1c;
  
  iVar6 = 0;
  iVar2 = 0;
  iVar4 = *(int *)(param_1 + DAT_0003470c);
  local_1c = param_2;
  do {
    if (iVar4 <= iVar2) {
      return CONCAT44(local_1c,iVar4);
    }
    iVar3 = *(int *)(DAT_00034710 + 0x3466e);
    psVar5 = (short *)(iVar6 + iVar3);
    if (*psVar5 == 2) {
      if (psVar5[1] == 0) {
        iVar1 = iVar2 * 0x80 + (short)(psVar5[6] & (short)~(psVar5[6] >> 0xf) >> 0xf) * 10;
        local_1c = (int)*(short *)(iVar3 + (iVar1 + 7) * 2);
        iVar7 = 0;
        for (iVar8 = 0; iVar8 < local_1c; iVar8 = iVar8 + 1) {
          iVar7 = iVar7 + 0x14;
          if (*(short *)(iVar3 + iVar1 * 2 + iVar7 + -2) == 0xe) {
            *(undefined2 *)((psVar5[3] * 0x33 + (int)psVar5[4] + DAT_00034714) * 2 + param_1 + 2) =
                 200;
            break;
          }
        }
      }
      else if (((psVar5[1] == 2) && (-1 < psVar5[3])) && (-1 < psVar5[4])) {
        *(undefined1 *)(psVar5[3] * 0x33 + param_1 + (int)psVar5[4] + DAT_00034718 + 4) = 0x7f;
      }
    }
    iVar2 = iVar2 + 1;
    iVar6 = iVar6 + 0x100;
  } while( true );
}

