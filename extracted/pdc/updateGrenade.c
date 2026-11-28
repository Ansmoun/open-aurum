// updateGrenade @ 000625ec

void updateGrenade(void)

{
  char *pcVar1;
  short sVar2;
  short sVar3;
  bool bVar4;
  char cVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  char *pcVar9;
  char *pcVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  int local_24;
  int *local_20;
  
  iVar12 = DAT_000627f4 + 0x625f8;
  pcVar9 = *(char **)(iVar12 + DAT_000627f8);
  local_24 = 0;
  psVar11 = (short *)(pcVar9 + 8);
  pcVar10 = pcVar9;
  do {
    if (*pcVar10 != '\0') {
      *(short *)(pcVar9 + local_24 + 0x12) = psVar11[3];
      *(undefined2 *)(pcVar9 + local_24 + 0x14) = *(undefined2 *)(pcVar9 + local_24 + 0x10);
      psVar11[3] = *(short *)(pcVar10 + 6);
      *(short *)(pcVar9 + local_24 + 0x10) = *psVar11;
      iVar13 = 0;
      local_20 = (int *)(*(int *)(iVar12 + DAT_000627fc) + 0xa0);
      for (cVar5 = '\0'; (iVar13 == 0 && (cVar5 < *(char *)(*(int *)(iVar12 + DAT_00062800) + 1)));
          cVar5 = cVar5 + '\x01') {
        iVar8 = *local_20;
        local_20 = local_20 + 1;
        iVar13 = 0;
        if (*(char *)(iVar8 + 0x96) != '\x04') {
          uVar6 = withinRange((int)*(short *)(pcVar10 + 6),(int)*psVar11,
                              (int)*(short *)(iVar8 + 0x92),*(short *)(iVar8 + 0x94) + -0x14);
          iVar13 = (uint)(uVar6 < 0x271) - ((int)uVar6 >> 0x1f);
        }
      }
      if (iVar13 == 0) {
        iVar13 = *(int *)(pcVar9 + local_24 + 0x1c);
        bVar4 = false;
        if (iVar13 == 0) {
          iVar13 = closeUnitBetweenPoint
                             ((int)*(short *)(pcVar10 + 6),(int)*psVar11,0x26,0x26,(int)psVar11[1],
                              (int)psVar11[2]);
          if (iVar13 != 0) goto LAB_000626f8;
        }
        else if (*(char *)(iVar13 + 0x96) == '\x04') {
          pcVar1 = pcVar9 + local_24 + 0x1c;
          pcVar1[0] = '\0';
          pcVar1[1] = '\0';
          pcVar1[2] = '\0';
          pcVar1[3] = '\0';
        }
        else {
          iVar13 = withinRange((int)*(short *)(pcVar10 + 6),(int)*psVar11,
                               (int)*(short *)(iVar13 + 0x92),*(short *)(iVar13 + 0x94) + -0x14);
          if (iVar13 < 0x271) goto LAB_000626f8;
        }
      }
      else {
LAB_000626f8:
        bVar4 = true;
      }
      cVar5 = pcVar10[1];
      pcVar10[1] = cVar5 + '\x01';
      if (('\x1e' < (char)(cVar5 + '\x01')) || (bVar4)) {
        setShake(2,4);
        sVar2 = *(short *)(pcVar10 + 6);
        sVar3 = *psVar11;
        **(int **)(iVar12 + DAT_00062804) = (int)sVar2;
        **(int **)(iVar12 + DAT_00062808) = (int)sVar3;
        uVar7 = getEffectTotalFrame(0x18);
        createEffectObject((int)sVar2,(int)sVar3,1,0,0x18,uVar7);
        hitTargetByLauncher((int)*(short *)(pcVar10 + 6),(int)*psVar11,DAT_0006280c,
                            *(undefined4 *)(pcVar9 + local_24 + 0x18));
        iVar13 = DAT_00062810;
        *pcVar10 = '\0';
        **(undefined4 **)(iVar12 + iVar13) = 1;
      }
      else {
        iVar13 = *(int *)(iVar12 + DAT_00062814);
        *(short *)(pcVar10 + 6) =
             (short)pcVar10[4] * (short)*(char *)(pcVar10[3] * 2 + iVar13) + *(short *)(pcVar10 + 6)
        ;
        *psVar11 = (short)pcVar10[5] * (short)*(char *)(iVar13 + pcVar10[3] * 2 + 1) + *psVar11;
        cVar5 = pcVar10[2];
        pcVar10[2] = cVar5 - 1U;
        if ((int)((uint)(byte)(cVar5 - 1U) << 0x18) < 0) {
          iVar13 = *(int *)(pcVar9 + local_24 + 0x1c);
          if (iVar13 == 0) {
            sVar2 = psVar11[1];
            sVar3 = psVar11[2];
          }
          else {
            sVar2 = *(short *)(iVar13 + 0x92);
            sVar3 = *(short *)(iVar13 + 0x94);
          }
          cVar5 = getTargetDirection(*(short *)(pcVar10 + 6) + 0xf,*psVar11 + 0xf,(int)sVar2,
                                     (int)sVar3);
          pcVar10[3] = cVar5;
          cVar5 = getRandom(2);
          pcVar10[2] = cVar5 + '\x01';
        }
      }
    }
    pcVar10 = pcVar10 + 0x24;
    psVar11 = psVar11 + 0x12;
    local_24 = local_24 + 0x24;
    if (local_24 == 0x48) {
      return;
    }
  } while( true );
}

