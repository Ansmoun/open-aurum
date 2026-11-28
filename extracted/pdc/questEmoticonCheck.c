// questEmoticonCheck @ 00034e74

void questEmoticonCheck(int param_1)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  short *psVar9;
  char cVar10;
  int local_30;
  int local_28;
  int local_24;
  
  iVar6 = DAT_00035058 + 0x34e80;
  iVar7 = *(int *)(iVar6 + DAT_0003505c);
  for (iVar4 = 0; iVar4 < *(char *)(iVar7 + 2); iVar4 = iVar4 + 1) {
    iVar5 = *(int *)(iVar4 * 4 + *(int *)(iVar6 + DAT_00035060) + 0x140);
    if (*(byte *)(iVar5 + 200) < 2) {
      setEmoticionType(iVar5,0xffffffff);
    }
  }
  local_28 = 0;
  local_30 = 0;
  do {
    if (*(int *)(param_1 + DAT_00035078) <= local_30) {
      return;
    }
    iVar4 = *(int *)(iVar6 + DAT_00035064);
    psVar8 = (short *)(local_28 + iVar4);
    if ((*psVar8 == 2) && (((ushort)(psVar8[1] - 1U) < 2 || (psVar8[1] == 6)))) {
      iVar5 = (short)(psVar8[6] & (short)~(psVar8[6] >> 0xf) >> 0xf) * 10;
      iVar7 = checkEvent(param_1,local_30,0);
      if (iVar7 != 0) {
        psVar9 = (short *)(iVar4 + (iVar5 + 10 + local_30 * 0x80) * 2);
        uVar3 = 0xff;
        cVar10 = -1;
        for (local_24 = 0; local_24 < *(short *)(iVar4 + (local_30 * 0x80 + iVar5 + 7) * 2);
            local_24 = local_24 + 1) {
          if ((psVar9[-1] == 3) && (psVar9[3] == 0)) {
            if (psVar9[6] == 2) {
              cVar10 = uVar3 != 0;
              uVar3 = (ushort)(byte)cVar10;
            }
            else {
              if ((psVar9[6] != 3) ||
                 (*(short *)(*psVar9 * 2 + *(int *)(iVar6 + DAT_00035068)) != 2)) goto LAB_00034f60;
              uVar3 = 0;
              cVar10 = '\0';
            }
LAB_00034f68:
            sVar2 = psVar8[1];
            if (sVar2 == 2) {
              cVar1 = *(char *)(param_1 + psVar8[3] * 0x33 + (int)psVar8[4] + DAT_00035074 + 4);
              if (cVar1 != -1) {
                iVar7 = *(int *)(iVar6 + DAT_00035070) + cVar1 * 0x1e0;
LAB_00035006:
                if (*(char *)(iVar7 + 200) != '\0') {
                  setEmoticionType(iVar7,(int)cVar10);
                }
              }
            }
            else if (sVar2 == 6) {
              iVar7 = searchDialogCheck(param_1,(int)psVar8[4],(int)psVar8[5]);
              if (-1 < iVar7) {
                iVar7 = iVar7 * 0x1e0 + *(int *)(iVar6 + DAT_00035070);
                sVar2 = *(short *)(iVar7 + 0xa6);
                goto LAB_00035002;
              }
            }
            else if ((sVar2 == 1) &&
                    (cVar1 = *(char *)(param_1 + psVar8[3] * 0x33 + (int)psVar8[4] + DAT_0003506c +
                                      4), cVar1 != -1)) {
              iVar7 = cVar1 * 0x1e0 + *(int *)(iVar6 + DAT_00035070);
              sVar2 = *(short *)(iVar7 + 0xa6);
LAB_00035002:
              if (sVar2 == 2) goto LAB_00035006;
            }
          }
          else {
LAB_00034f60:
            if (cVar10 != -1) goto LAB_00034f68;
          }
          psVar9 = psVar9 + 10;
        }
      }
    }
    local_30 = local_30 + 1;
    local_28 = local_28 + 0x100;
  } while( true );
}

