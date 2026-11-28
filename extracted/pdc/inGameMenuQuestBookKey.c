// inGameMenuQuestBookKey @ 00043e5c

void inGameMenuQuestBookKey(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  undefined4 uVar5;
  short extraout_r1;
  int iVar6;
  byte bVar7;
  char *param0;
  int iVar8;
  byte *pbVar9;
  int iVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  char *pcVar16;
  
  iVar13 = DAT_000440e8 + 0x43e68;
  iVar14 = (int)**(short **)(iVar13 + DAT_000440ec);
  sVar4 = __divsi3(iVar14,6);
  __aeabi_idivmod(iVar14,6);
  if (0 < extraout_r1) {
    sVar4 = sVar4 + 1;
  }
  if (**(char **)(iVar13 + DAT_000440f0) == '\0') {
    return;
  }
  iVar8 = **(int **)(iVar13 + DAT_000440f4);
  if (iVar8 == -1) {
LAB_00043eee:
    pbVar9 = *(byte **)(iVar13 + DAT_000440f8);
    bVar1 = *pbVar9;
    bVar7 = bVar1 - 1;
    if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) {
      return;
    }
    goto LAB_00043f56;
  }
  if (iVar8 < 0) {
    if (iVar8 == -4) goto LAB_00043f3a;
    if (iVar8 < -3) {
      if (iVar8 == -0x10) goto LAB_000440cc;
      if (iVar8 != -5) {
        return;
      }
LAB_00043f5a:
      pcVar16 = *(char **)(iVar13 + DAT_000440f8);
      if (iVar14 <= *pcVar16) {
        return;
      }
      iVar15 = *(int *)(iVar13 + DAT_000440fc);
      checkShowQuest((int)*(short *)(*pcVar16 * 2 + iVar15));
      sVar4 = **(short **)(iVar13 + DAT_00044100);
      iVar14 = *(int *)(iVar13 + DAT_00044104);
      iVar8 = *(int *)(iVar13 + DAT_00044108);
      iVar10 = *(int *)(iVar13 + DAT_0004410c);
      if (sVar4 == 0) {
        iVar13 = (int)*(short *)(*pcVar16 * 2 + iVar15);
        if (*(char *)(iVar10 + iVar13) == '\0') {
          uVar5 = DAT_00044134;
        }
        else {
          uVar5 = DAT_00044138;
        }
        param0 = (char *)(iVar14 + iVar13 * 0xff);
      }
      else {
        psVar11 = *(short **)(iVar13 + DAT_00044110);
        if (sVar4 == 1) {
          sVar3 = *(short *)(*(int *)(iVar13 + DAT_00044114) + *psVar11 * 8 + 6);
        }
        else {
          sVar3 = *(short *)(*(int *)(iVar13 + DAT_00044118) + *psVar11 * 6 + 4);
        }
        param0 = *(char **)(iVar13 + DAT_00044120);
        if ((int)**(short **)(iVar13 + DAT_0004411c) < (int)sVar3) {
          if (sVar4 == 1) {
            iVar12 = *(short *)(*(int *)(iVar13 + DAT_00044114) + *psVar11 * 8 + 2) * 0x39;
            iVar6 = DAT_00044128;
          }
          else {
            iVar12 = *(short *)(*(int *)(iVar13 + DAT_00044118) + *psVar11 * 6 + 2) * 0x2d;
            iVar6 = DAT_0004412c;
          }
          sprintf(param0,(char *)(DAT_00044130 + 0x44062),
                  (char *)(iVar14 + *(short *)(iVar15 + *pcVar16 * 2) * 0xff),
                  (char *)(iVar12 + *(int *)(iVar13 + iVar6)),
                  (int)**(short **)(iVar13 + DAT_0004411c),(int)sVar3);
          sVar4 = *(short *)(iVar15 + *pcVar16 * 2);
        }
        else {
          sprintf(param0,(char *)(DAT_00044124 + 0x43fe8),
                  iVar14 + *(short *)(iVar15 + *pcVar16 * 2) * 0xff);
          sVar4 = *(short *)(iVar15 + *pcVar16 * 2);
        }
        iVar13 = (int)sVar4;
        if (*(char *)(iVar10 + iVar13) == '\0') {
          uVar5 = DAT_00044134;
        }
        else {
          uVar5 = DAT_00044138;
        }
      }
      setPopupInfo(iVar8 + iVar13 * 0x31,uVar5,param0,DAT_0004413c,0xffffffff,0x17);
      uVar5 = 0x1b;
LAB_000440de:
      play(uVar5,0);
      return;
    }
    if (iVar8 != -3) {
      if (iVar8 != -2) {
        return;
      }
LAB_00043efe:
      pcVar16 = *(char **)(iVar13 + DAT_000440f8);
      cVar2 = *pcVar16;
      *pcVar16 = cVar2 + '\x01';
      if ((int)(char)(cVar2 + '\x01') < sVar4 * 5) {
        return;
      }
      *pcVar16 = (char)sVar4 * '\x05' + -1;
      return;
    }
  }
  else if (iVar8 != 0x34) {
    if (iVar8 < 0x35) {
      if (iVar8 == 0x30) {
LAB_000440cc:
        changeInGameMenu(0x1c,0);
        uVar5 = 0x1c;
        **(undefined1 **)(iVar13 + DAT_00044140) = 5;
        goto LAB_000440de;
      }
      if (iVar8 != 0x32) {
        return;
      }
      goto LAB_00043eee;
    }
    if (iVar8 != 0x36) {
      if (0x35 < iVar8) {
        if (iVar8 != 0x38) {
          return;
        }
        goto LAB_00043efe;
      }
      goto LAB_00043f5a;
    }
LAB_00043f3a:
    pbVar9 = *(byte **)(iVar13 + DAT_000440f8);
    if (sVar4 * 5 <= (char)*pbVar9 + 5) {
      return;
    }
    bVar7 = *pbVar9 + 5;
    goto LAB_00043f56;
  }
  pbVar9 = *(byte **)(iVar13 + DAT_000440f8);
  bVar7 = *pbVar9 - 5;
  if ((char)*pbVar9 < '\x05') {
    return;
  }
LAB_00043f56:
  *pbVar9 = bVar7;
  return;
}

