// updateMissile @ 00063bb8

void updateMissile(void)

{
  char cVar1;
  short sVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  char *pcVar10;
  short *psVar11;
  short *psVar12;
  int iVar13;
  short *local_3c;
  short *local_34;
  int local_30;
  
  iVar13 = DAT_00063ee0 + 0x63bc4;
  if (**(char **)(iVar13 + DAT_00063ee4) == '\0') {
    psVar11 = *(short **)(iVar13 + DAT_00063ee8);
    local_34 = psVar11 + 1;
    local_3c = psVar11 + 2;
    local_30 = 0;
    psVar12 = psVar11;
    do {
      if (*psVar12 == -0x32) {
        sVar8 = *(short *)((int)psVar11 + local_30 + 0x12) + 1;
        *(short *)((int)psVar11 + local_30 + 0x12) = sVar8;
        if (2 < sVar8) {
          *psVar12 = -100;
        }
      }
      else if (*psVar12 != -100) {
        *(short *)((int)psVar11 + local_30 + 0x12) = *(short *)((int)psVar11 + local_30 + 0x12) + 1;
        iVar9 = (int)*(short *)((int)psVar11 + local_30 + 8);
        if (iVar9 == -1) {
          sVar8 = *(short *)((int)psVar11 + local_30 + 0xc);
          sVar2 = *(short *)((int)psVar11 + local_30 + 0xe);
          sVar4 = sVar8 - sVar2;
          if (sVar2 <= sVar8) {
            sVar4 = sVar2;
          }
          *(short *)((int)psVar11 + local_30 + 0xc) = sVar8 - sVar2;
          if ((short)(sVar8 - sVar2) < 1) {
LAB_00063e8c:
            *psVar12 = -100;
          }
          else {
            iVar9 = *(short *)((int)psVar11 + local_30 + 0x10) * 2;
            cVar1 = *(char *)(*(int *)(iVar13 + DAT_00063f00) + iVar9 + 1);
            *local_34 = *(char *)(iVar9 + *(int *)(iVar13 + DAT_00063f00)) * sVar4 + *local_34;
            *local_3c = sVar4 * cVar1 + *local_3c;
          }
        }
        else {
          iVar5 = *(int *)(iVar13 + DAT_00063eec);
          pcVar10 = (char *)(iVar9 * 0x1e0 + iVar5);
          iVar6 = (int)*(short *)(pcVar10 + 0x92) - (int)*local_34;
          iVar7 = (int)*(short *)(pcVar10 + 0x94) - (int)*local_3c;
          sVar8 = *(short *)((int)psVar11 + local_30 + 0xe);
          uVar3 = iVar7 + (iVar7 >> 0x1f) ^ iVar7 >> 0x1f;
          if ((int)sVar8 < (iVar6 + (iVar6 >> 0x1f) ^ iVar6 >> 0x1f)) {
            if (iVar6 < 1) {
              sVar8 = -sVar8;
            }
            *local_34 = sVar8 + *local_34;
          }
          else if ((int)uVar3 <= (int)sVar8) {
            if (*psVar12 == -1) {
              if (((*(short *)(**(short **)(iVar13 + DAT_00063ef4) * 0x24 +
                              *(int *)(iVar13 + DAT_00063ef0)) == 6) &&
                  (*(short *)(pcVar10 + 2) == 0x112)) &&
                 (*(short *)(*(short *)((int)psVar11 + local_30 + 10) * 0x1e0 + iVar5 + 0xa6) == 1))
              {
                if (pcVar10[0x96] != '\x04') {
                  setDamagePrint(1,(int)*(short *)(pcVar10 + 0x92),(int)*(short *)(pcVar10 + 0x94),1
                                );
                  iVar9 = *(int *)(pcVar10 + 0x1c);
                  *(int *)(pcVar10 + 0x1c) = iVar9 + -1;
                  if (iVar9 + -1 < 1) {
                    setUnitStatus(pcVar10,4);
                    deleteUnit(2,(int)*pcVar10);
                    setGameStatusGamePlaying(0x11);
                    setPopupInfo(0,0xffffffff,DAT_00063ef8 + 0x63d22,DAT_00063efc,0xffffffff,1);
                    play(0xc,0);
                    checkDefenseMode();
                  }
                  iVar9 = decideRunByRandomRate(0x28);
                  if (iVar9 != 0) {
                    createParticleObject
                              ((int)*(short *)(pcVar10 + 0x92),*(short *)(pcVar10 + 0x94) + -0xf,1,7
                               ,0);
                  }
                }
                goto LAB_00063e8c;
              }
              iVar9 = normalHitUnit(iVar5 + *(short *)((int)psVar11 + local_30 + 10) * 0x1e0,
                                    iVar5 + iVar9 * 0x1e0);
              if (iVar9 == 0) {
                *psVar12 = -100;
              }
              else {
                if (*(short *)(iVar5 + *(short *)((int)psVar11 + local_30 + 10) * 0x1e0 + 0xa6) == 0
                   ) {
                  *psVar12 = -0x32;
                  *local_34 = *(short *)(iVar5 + *(short *)((int)psVar11 + local_30 + 8) * 0x1e0 +
                                        0x92);
                  *local_3c = *(short *)(iVar5 + *(short *)((int)psVar11 + local_30 + 8) * 0x1e0 +
                                        0x94);
                  flyMeToTheMoon(iVar5 + *(short *)((int)psVar11 + local_30 + 10) * 0x1e0,
                                 iVar5 + *(short *)((int)psVar11 + local_30 + 8) * 0x1e0,0x12);
                }
                else {
                  *psVar12 = -100;
                }
                *(undefined2 *)((int)psVar11 + local_30 + 0x12) = 0;
              }
            }
            else {
              normalHitUnit(*(short *)((int)psVar11 + local_30 + 10) * 0x1e0 + iVar5,pcVar10);
            }
            goto LAB_00063ebc;
          }
          sVar8 = *(short *)((int)psVar11 + local_30 + 0xe);
          if ((int)sVar8 < (int)uVar3) {
            if (iVar7 < 1) {
              sVar8 = -sVar8;
            }
            *local_3c = sVar8 + *local_3c;
          }
          sVar8 = *(short *)((int)psVar11 + local_30 + 0xc) -
                  *(short *)((int)psVar11 + local_30 + 0xe);
          *(short *)((int)psVar11 + local_30 + 0xc) = sVar8;
          if (sVar8 < 1) {
            *psVar12 = -100;
          }
        }
      }
LAB_00063ebc:
      local_30 = local_30 + 0x14;
      local_34 = local_34 + 10;
      local_3c = local_3c + 10;
      psVar12 = psVar12 + 10;
    } while (local_30 != 300);
  }
  return;
}

