// checkMoreFieldSpawn @ 00065204

void checkMoreFieldSpawn(void)

{
  short sVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  int extraout_r1;
  int extraout_r1_00;
  int iVar5;
  byte bVar6;
  short *psVar7;
  int iVar8;
  short *psVar9;
  int iVar10;
  byte *pbVar11;
  int iVar12;
  short sVar13;
  char *pcVar14;
  int iVar15;
  int *piVar16;
  short sVar17;
  short *psVar18;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  
  iVar12 = DAT_000654d0 + 0x65210;
  pcVar14 = *(char **)(iVar12 + DAT_000654d4);
  if (*pcVar14 == -1) {
    iVar5 = *(int *)(iVar12 + DAT_000654e0);
    psVar7 = *(short **)(iVar12 + DAT_000654e4);
    if (*(short *)(*psVar7 * 0x24 + iVar5) == 6) {
      iVar5 = *(int *)(iVar12 + DAT_000654e8);
      if (*(char *)(iVar5 + 1) == '\0') {
        psVar7 = *(short **)(iVar12 + DAT_000654ec);
        if ((*psVar7 == 0) && (0 < **(short **)(iVar12 + DAT_000654f0))) {
          piVar16 = (int *)(*(int *)(iVar12 + DAT_000654f4) + 0x140);
          for (local_34 = 0; local_34 < *(char *)(iVar5 + 2); local_34 = local_34 + 1) {
            iVar10 = *piVar16;
            if (*(short *)(iVar10 + 2) == 0x112) {
              iVar15 = __divsi3(*(undefined4 *)(iVar10 + 0x20),10);
              *(int *)(iVar10 + 0x1c) = *(int *)(iVar10 + 0x1c) + iVar15;
              iVar10 = *piVar16;
              if (*(int *)(iVar10 + 0x20) < *(int *)(iVar10 + 0x1c)) {
                *(int *)(iVar10 + 0x1c) = *(int *)(iVar10 + 0x20);
              }
              iVar10 = getRandom(3);
              for (iVar15 = 0; iVar15 < iVar10 + 3; iVar15 = iVar15 + 1) {
                iVar3 = getRandom(**(char **)(iVar12 + DAT_000654f8) + -10);
                iVar8 = *(char *)(*piVar16 + 0x97) * 2;
                setDropItem(*(undefined4 *)(iVar12 + DAT_000654dc),(iVar3 + 0x300) * 0x10000 >> 0x10
                            ,(int)((*(char *)(iVar8 + *(int *)(iVar12 + DAT_000654fc)) * 0x5a +
                                   (uint)*(ushort *)(*piVar16 + 0x92)) * 0x10000) >> 0x10,
                            (int)((*(char *)(iVar8 + *(int *)(iVar12 + DAT_000654fc) + 1) * 0x5a +
                                  (uint)*(ushort *)(*piVar16 + 0x94)) * 0x10000) >> 0x10,1);
              }
              play(0x1f,0);
            }
            piVar16 = piVar16 + 1;
          }
        }
        sVar4 = *psVar7;
        *psVar7 = sVar4 + 1;
        if (99 < (short)(sVar4 + 1)) {
          psVar18 = *(short **)(iVar12 + DAT_000654f0);
          iVar10 = 0;
          iVar5 = 0;
          sVar4 = *psVar18;
          do {
            psVar9 = (short *)(iVar10 + *(int *)(iVar12 + DAT_00065500));
            if (((int)*psVar9 == **(char **)(iVar12 + DAT_000654f8) + -10) && (psVar9[1] == sVar4))
            {
              iVar5 = *(int *)(iVar12 + DAT_00065500) + iVar5 * 0xe;
              sVar1 = *(short *)(iVar5 + 4);
              sVar2 = *(short *)(iVar5 + 8);
              sVar13 = *(short *)(iVar5 + 6);
              sVar17 = *(short *)(iVar5 + 10);
              **(undefined2 **)(iVar12 + DAT_00065504) = *(undefined2 *)(iVar5 + 0xc);
              iVar5 = DAT_00065508;
              *psVar7 = 0;
              *psVar18 = sVar4 + 1;
              **(undefined2 **)(iVar12 + iVar5) = 0x50;
              play(0x18,0);
              iVar12 = *(int *)(iVar12 + DAT_000654dc);
              if ((int)sVar13 + (int)sVar17 < 2) {
                local_24 = 0;
              }
              else {
                local_24 = __divsi3((int)*(char *)(iVar12 + DAT_00065510));
              }
              local_34 = 0;
              pcVar14 = (char *)0x0;
              local_30 = 0;
              goto LAB_000654c2;
            }
            iVar10 = iVar10 + 0xe;
            iVar5 = iVar5 + 1;
          } while (iVar10 != DAT_0006550c);
          setGameStatusGamePlaying(0x11);
          setPopupInfo(0,0xffffffff,DAT_0006570c + 0x656be,DAT_00065710,0xffffffff,1);
          *psVar18 = **(short **)(iVar12 + DAT_00065714);
          checkDefenseMode();
        }
      }
    }
    else {
      local_2c = 0;
      local_28 = 0;
      iVar10 = *(int *)(iVar12 + DAT_000656f0);
      for (; local_28 < *(char *)(iVar10 + DAT_000656f4); local_28 = local_28 + 1) {
        iVar15 = local_2c + iVar10;
        psVar18 = (short *)(iVar15 + DAT_000656d8);
        if (*psVar18 != 0) {
          psVar9 = (short *)(iVar15 + DAT_000656dc);
          if (*psVar9 < 0) {
            if ((-1 < *(short *)(iVar15 + DAT_000656e8)) &&
               (*(char *)(*(int *)(iVar12 + DAT_000656ec) +
                          *(short *)(iVar15 + DAT_000656e8) * 0x1e0 + 0x96) == '\x04')) {
              *psVar9 = *(short *)(iVar5 + *psVar7 * 0x24 + 0x14);
            }
          }
          else {
            sVar4 = *psVar9 + -1;
            *psVar9 = sVar4;
            if (sVar4 == -1) {
              if (*psVar18 == 1) {
                sVar4 = *psVar7;
                iVar3 = getRandom(2);
                pcVar14 = (char *)addNewUnit((int)*(short *)(iVar5 + (sVar4 * 0x12 + iVar3 + 1) * 2)
                                             ,1);
                if (*(short *)(iVar5 + *psVar7 * 0x24 + 0x14) == -1) goto LAB_000655b0;
              }
              else {
                pcVar14 = (char *)addNewUnit((int)*(short *)(iVar5 + *psVar7 * 0x24 + 6),1);
LAB_000655b0:
                *psVar18 = 0;
              }
              if (pcVar14 != (char *)0x0) {
                dropUnit(iVar10,(int)*(short *)(iVar15 + DAT_000656e0),
                         (int)*(short *)(iVar15 + DAT_000656e4),(int)*pcVar14,1);
                setUnitStatus(pcVar14,10);
                *(short *)(iVar15 + DAT_000656e8) = (short)*pcVar14;
              }
            }
          }
        }
        local_2c = local_2c + 10;
      }
      piVar16 = *(int **)(iVar12 + DAT_000656f8);
      iVar10 = *piVar16;
      if (iVar10 != 0) {
        iVar10 = closeUnitBetween(iVar10,**(undefined4 **)(iVar12 + DAT_000656fc));
        psVar18 = *(short **)(iVar12 + DAT_00065700);
        if (iVar10 <= DAT_00065704) {
          *psVar18 = *psVar18 + -1;
        }
        if (*psVar18 < 0) {
          iVar10 = *piVar16;
          sVar4 = *(short *)(iVar5 + *psVar7 * 0x24 + 2);
          __aeabi_idivmod(**(undefined4 **)(iVar12 + DAT_00065708),3);
          spawnMonster(iVar10,(int)sVar4,(extraout_r1_00 + 3) * 0x1000000 >> 0x18);
          *psVar18 = 0xb4;
        }
      }
    }
  }
  else {
    pbVar11 = *(byte **)(iVar12 + DAT_000654d8);
    if ((-1 < (int)((uint)*pbVar11 << 0x18)) &&
       (bVar6 = *pbVar11 + 1, *pbVar11 = bVar6, 'x' < (char)bVar6)) {
      putEvent(*(undefined4 *)(iVar12 + DAT_000654dc),2,10,0,0);
      *pcVar14 = -1;
      *pbVar11 = 0xff;
    }
  }
  return;
LAB_000654c2:
  if (*(char *)(iVar12 + DAT_00065510) <= local_30) {
    return;
  }
  iVar5 = iVar12 + local_34;
  sVar4 = *(short *)(iVar5 + DAT_00065514);
  if ((sVar4 != 0) && ((local_24 < 1 || (__aeabi_idivmod(local_30), extraout_r1 == 0)))) {
    if (sVar4 == 1) {
      if (sVar17 < 1) {
        pcVar14 = (char *)0x0;
        if (sVar13 < 1) goto LAB_000654b6;
        sVar13 = sVar13 + -1;
        pcVar14 = (char *)addNewUnit((int)sVar1);
      }
      else {
        sVar17 = sVar17 + -1;
        pcVar14 = (char *)addNewUnit((int)sVar2);
      }
    }
    if (pcVar14 != (char *)0x0) {
      dropUnit(iVar12,(int)*(short *)(iVar5 + DAT_00065518),(int)*(short *)(iVar5 + DAT_0006551c),
               (int)*pcVar14,1);
      setUnitStatus(pcVar14,10);
      *(short *)(iVar5 + DAT_00065520) = (short)*pcVar14;
    }
  }
LAB_000654b6:
  local_30 = local_30 + 1;
  local_34 = local_34 + 10;
  goto LAB_000654c2;
}

