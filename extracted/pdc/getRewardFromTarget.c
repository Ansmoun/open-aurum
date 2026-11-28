// getRewardFromTarget @ 00060d9c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00061334) */
/* WARNING (jumptable): Removing unreachable block (ram,0x000612e4) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00061268) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00060f6e) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00061034) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00061496) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00061456) */
/* WARNING: Removing unreachable block (ram,0x00061496) */
/* WARNING: Removing unreachable block (ram,0x00061034) */
/* WARNING: Removing unreachable block (ram,0x00061334) */
/* WARNING: Removing unreachable block (ram,0x000612e4) */
/* WARNING: Removing unreachable block (ram,0x00061268) */
/* WARNING: Removing unreachable block (ram,0x00060f6e) */
/* WARNING: Removing unreachable block (ram,0x00061456) */

void getRewardFromTarget(int param_1)

{
  char cVar1;
  ushort uVar2;
  char cVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  short *psVar7;
  undefined4 extraout_r1;
  int iVar8;
  uint extraout_r2;
  short *psVar9;
  uint uVar10;
  int iVar11;
  undefined4 uVar12;
  short sVar13;
  uint uVar14;
  int *piVar15;
  int iVar16;
  undefined4 *puVar17;
  char cVar18;
  char cVar19;
  uint uVar20;
  char *pcVar21;
  undefined8 uVar22;
  uint local_38;
  uint local_34;
  int local_2c;
  
  iVar16 = DAT_00061094 + 0x60da8;
  iVar8 = *(int *)(iVar16 + DAT_00061098);
  psVar9 = *(short **)(iVar16 + DAT_0006109c);
  uVar2 = *(ushort *)(*psVar9 * 0x24 + iVar8);
  if (*(short *)(param_1 + 0xa6) != 1) {
    FUN_000615e8();
  }
  addKill();
  uVar20 = 0;
  if (*(char *)(param_1 + 0xd9) != '\0') {
    FUN_000615e8();
    uVar20 = extraout_r2;
  }
  uVar14 = uVar2 & 0xff;
  if ((uVar2 & 0xff) == 0 || uVar14 == 1) {
    uVar10 = uVar20;
    do {
      psVar7 = (short *)(uVar20 + *(int *)(iVar16 + DAT_000610a0));
      if ((psVar7[1] == *(short *)(param_1 + 2)) &&
         (*(short *)(*psVar7 * 2 + *(int *)(iVar16 + DAT_000610a4)) == 2)) {
        sVar13 = *(short *)(psVar7[2] * 2 + *(int *)(iVar16 + DAT_000610a8));
        sVar4 = psVar7[3];
        if (sVar13 < sVar4) {
          sVar13 = sVar13 + 1;
          *(short *)(psVar7[2] * 2 + *(int *)(iVar16 + DAT_000610a8)) = sVar13;
          **(undefined2 **)(iVar16 + DAT_000610ac) = 1;
          **(undefined2 **)(iVar16 + DAT_000610b0) = 0x14;
          **(undefined2 **)(iVar16 + DAT_000610b4) = (short)uVar10;
          **(short **)(iVar16 + DAT_000610b8) = sVar13;
          if (sVar4 <= sVar13) {
            questEmoticonCheck(*(undefined4 *)(iVar16 + DAT_000610bc));
          }
          break;
        }
      }
      uVar20 = uVar20 + 8;
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar20 != 0x248);
    if ((uVar2 & 0xff) == 0) {
      iVar11 = *(int *)(iVar16 + DAT_000610c0);
      local_38 = uVar14;
      local_34 = uVar14;
      do {
        psVar7 = (short *)(local_38 + iVar11);
        if ((*(short *)(param_1 + 2) == psVar7[1]) &&
           (*(short *)(*psVar7 * 2 + *(int *)(iVar16 + DAT_000610a4)) == 2)) {
          iVar6 = searchItemFromInven((int)psVar7[2]);
          if ((iVar6 != 0) && (psVar7[3] <= *(short *)(iVar6 + 2))) break;
          iVar6 = decideRunByRandomRate((int)psVar7[4]);
          if (iVar6 != 0) {
            setDropItem(*(undefined4 *)(iVar16 + DAT_000610bc),
                        (int)*(short *)(iVar11 + local_34 * 10 + 4),(int)*(short *)(param_1 + 0x92),
                        (int)*(short *)(param_1 + 0x94),1);
            break;
          }
        }
        local_34 = local_34 + 1;
        local_38 = local_38 + 10;
      } while (local_38 != 0x82);
    }
  }
  uVar22 = getEnemyType(param_1);
  uVar12 = (undefined4)((ulonglong)uVar22 >> 0x20);
  local_2c = (int)uVar22;
  if ((uVar14 == 2) && ((local_2c == 4 || (local_2c == 1)))) {
    putEvent(*(undefined4 *)(iVar16 + DAT_000610bc),2,0xc,0,0);
    endEvenPlayTime();
    uVar22 = getCashDungeonPlayStruct();
    uVar12 = (undefined4)((ulonglong)uVar22 >> 0x20);
    *(undefined1 *)uVar22 = 0;
  }
  iVar11 = (int)*psVar9;
  if (iVar11 == 1) {
    FUN_000615e8();
    return;
  }
  cVar1 = *(char *)(iVar8 + iVar11 * 0x24);
  uVar20 = (uint)cVar1;
  if (uVar20 < 6) {
                    /* WARNING: Could not recover jumptable at 0x00060f6e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_00060f6e::switchdataD_00060f72 +
              (uint)(&switchD_00060f6e::switchdataD_00060f72)[uVar20] * 2))
              (uVar20,uVar12,param_1 + 0x88,*(undefined4 *)(iVar16 + DAT_000610c4));
    return;
  }
  if (uVar20 == 5) {
    iVar8 = getEnemyType(param_1);
    if (iVar8 != 1) {
      FUN_000615e8();
      return;
    }
    **(undefined1 **)(iVar16 + DAT_000610d0) = 0;
    psVar9 = *(short **)(iVar16 + DAT_000610d4);
    sVar13 = *psVar9;
    sVar4 = getRandom(4);
    sVar4 = sVar13 + -0xee + sVar4;
    *psVar9 = sVar4;
    if (5 < sVar4) {
      *psVar9 = sVar4 + -6;
    }
    sVar13 = *psVar9 + 0xef;
    *psVar9 = sVar13;
    uVar20 = (int)sVar13 - 0xef;
    if (uVar20 < 6) {
                    /* WARNING: Could not recover jumptable at 0x00061034. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_00061034::switchdataD_00061038 + (uint)*(byte *)(sVar13 + 0x60f49) * 2))
                (uVar20,extraout_r1,*(undefined4 *)(iVar16 + DAT_000610d8),
                 *(undefined4 *)(iVar16 + DAT_000610dc));
      return;
    }
    iVar8 = DAT_000610e4 + 0x61076;
    **(undefined1 **)(iVar16 + DAT_000610e0) = 0;
    **(short **)(iVar16 + DAT_000610e8) = **(short **)(iVar16 + DAT_000610e8) + 2;
    setSimpleInfo(iVar8);
    iVar8 = getRandom(4);
    for (sVar13 = 0; (int)sVar13 < (iVar8 + 5) * 0x1000000 >> 0x18; sVar13 = sVar13 + 1) {
      setDropItemForEquip(*(undefined4 *)(iVar16 + DAT_000613f8),0xffffffff,5,1,
                          (int)*(short *)(param_1 + 0x90),(int)*(short *)(param_1 + 0x92),
                          (int)*(short *)(param_1 + 0x94),1);
    }
    puVar17 = (undefined4 *)(*(int *)(iVar16 + DAT_000613fc) + 0xa0);
    iVar8 = *(int *)(iVar16 + DAT_00061400);
    for (sVar13 = 0; (int)sVar13 < (int)*(char *)(iVar8 + 1); sVar13 = sVar13 + 1) {
      uVar12 = *puVar17;
      puVar17 = puVar17 + 1;
      setUnitStatus(uVar12,4);
    }
    FUN_000615e8();
    return;
  }
  if ((local_2c == 0) && (iVar8 = decideRunByRandomRate(0x28), iVar8 != 0)) {
    FUN_000615e8();
    return;
  }
  if (uVar20 == 4) {
    iVar8 = decideRunByRandomRate(0x19);
    if (iVar8 == 0) {
      FUN_000615e8();
      return;
    }
    if (*(char *)(param_1 + 0x12) != '\n') {
      FUN_000615e8();
      return;
    }
    pcVar21 = *(char **)(iVar16 + DAT_00061404);
    cVar1 = *pcVar21;
    uVar20 = (uint)cVar1;
    if (cVar1 == '\b') {
      uVar20 = getRandom();
    }
    if (uVar20 < 8) {
      sVar13 = *(short *)(uVar20 * 2 + DAT_00061408 + 0x611ea);
    }
    else {
      sVar13 = (short)DAT_0006140c;
    }
    iVar8 = decideRunByRandomRate(0x1e);
    if (iVar8 != 0) {
      sVar13 = sVar13 + 1;
    }
    if (*pcVar21 == '\b') {
      sVar13 = sVar13 + 1;
    }
    setDropItem(*(undefined4 *)(iVar16 + DAT_000613f8),(int)sVar13,(int)*(short *)(param_1 + 0x92),
                (int)*(short *)(param_1 + 0x94),1);
    FUN_000615e8();
    return;
  }
  piVar15 = *(int **)(iVar16 + DAT_00061410);
  if (*piVar15 < 0) {
    uVar12 = *(undefined4 *)(iVar16 + DAT_000613f8);
    if (uVar20 == 2) {
      uVar20 = getRandom(10);
      if (uVar20 < 10) {
        sVar13 = *(short *)(uVar20 * 2 + DAT_00061414 + 0x61266);
      }
      else {
        sVar13 = (short)DAT_00061418;
      }
      setDropItem(uVar12,(int)sVar13,(int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94)
                  ,1);
      *piVar15 = 0x3840;
      if (**(char **)(iVar16 + DAT_0006141c) == '\0') goto LAB_0006125e;
      iVar8 = DAT_00061420;
    }
    else {
      setDropItem(uVar12,DAT_00061418,(int)*(short *)(param_1 + 0x92),
                  (int)*(short *)(param_1 + 0x94),1);
      iVar8 = DAT_00061424;
    }
    *piVar15 = iVar8;
  }
LAB_0006125e:
  cVar3 = '\0';
  switch(local_2c) {
  case 0:
    cVar3 = getRandom(2);
    cVar3 = cVar3 + '\x01';
    break;
  case 1:
  case 4:
    cVar3 = getRandom(3);
    cVar3 = cVar3 + '\x04';
    local_2c = 1;
    break;
  case 2:
    cVar3 = '\n';
    break;
  case 3:
    cVar3 = '\x01';
  }
  **(char **)(iVar16 + DAT_00061428) = (char)local_2c;
  sVar4 = 0;
  sVar13 = 0;
  uVar20 = DAT_0006140c;
  cVar19 = '\0';
  do {
    if ((int)cVar3 <= (int)sVar13) {
      FUN_000615e8();
      return;
    }
    iVar8 = getRandom(0x65);
    iVar11 = 0;
    uVar14 = (uint)cVar1;
    sVar5 = 0;
    do {
      if (uVar14 < 4) {
                    /* WARNING: Could not recover jumptable at 0x000612e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)(&switchD_000612e4::switchdataD_000612e8 +
                  (uint)(&switchD_000612e4::switchdataD_000612e8)[uVar14] * 2))();
        return;
      }
      if (iVar8 < 1) {
        iVar8 = (int)sVar5;
        cVar18 = *(char *)(*(int *)(iVar16 + DAT_0006143c) + iVar8);
        goto LAB_0006132a;
      }
      sVar5 = sVar5 + 1;
      iVar11 = iVar11 + 2;
    } while (sVar5 != 6);
    iVar8 = 6;
    cVar18 = cVar19;
LAB_0006132a:
    switch(cVar18) {
    case '\0':
      uVar20 = DAT_00061628;
      goto LAB_00061546;
    case '\x01':
      setDropItemForEquip(*(undefined4 *)(iVar16 + DAT_000613f8),0xffffffff,uVar14,
                          (int)(char)local_2c,(int)*(short *)(param_1 + 0x90),
                          (int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),(int)sVar4
                          ,cVar19,0);
      break;
    case '\x02':
      iVar11 = *(int *)(iVar16 + DAT_00061440);
      iVar6 = (local_2c << 0x18) >> 0x16;
      iVar8 = decideRunByRandomRate((int)*(short *)(iVar6 + iVar11));
      if (iVar8 == 0) {
        __divsi3(*(short *)(iVar11 + iVar6 + 2) * 100,100 - *(short *)(iVar6 + iVar11));
        iVar8 = decideRunByRandomRate();
        if (iVar8 != 0) {
          iVar8 = 1;
          goto LAB_000613e0;
        }
        goto LAB_000614f0;
      }
      iVar8 = 0;
LAB_000613e0:
      cVar18 = *(char *)(*(int *)(iVar16 + DAT_00061448) + iVar8);
      if (cVar18 != '\0') {
        if (cVar18 != '\x01') goto LAB_000614f0;
        uVar12 = getRandom(8);
        switch(uVar12) {
        case 0:
          uVar20 = DAT_0006161c;
          break;
        case 1:
          iVar8 = 0xa3;
          goto LAB_000614b4;
        case 2:
          uVar20 = DAT_00061608;
          break;
        case 3:
          uVar20 = DAT_0006160c;
          break;
        case 4:
          uVar20 = DAT_00061610;
          break;
        case 5:
          iVar8 = 0xaa;
LAB_000614b4:
          uVar20 = iVar8 << 2;
          break;
        case 6:
          uVar20 = DAT_00061614;
          break;
        case 7:
          uVar20 = DAT_00061618;
        }
        sVar5 = *(short *)(param_1 + 2);
        iVar8 = *(int *)(iVar16 + DAT_00061604);
        goto LAB_000614ca;
      }
      uVar12 = getRandom(8);
      switch(uVar12) {
      case 0:
        iVar8 = 0xa1;
        goto LAB_00061480;
      case 1:
        uVar20 = DAT_000615ec;
        break;
      case 2:
        uVar20 = DAT_000615f0;
        break;
      case 3:
        uVar20 = DAT_000615f4;
        break;
      case 4:
        iVar8 = 0xa8;
LAB_00061480:
        uVar20 = iVar8 << 2;
        break;
      case 5:
        uVar20 = DAT_000615f8;
        break;
      case 6:
        uVar20 = DAT_000615fc;
        break;
      case 7:
        uVar20 = DAT_00061600;
      }
      sVar5 = *(short *)(param_1 + 2);
      iVar8 = *(int *)(iVar16 + DAT_00061604);
LAB_000614ca:
      sVar5 = *(short *)(sVar5 * 0x1a + iVar8);
      if (((ushort)(sVar5 - 3U) < 3) || (sVar5 == 7)) {
        uVar20 = uVar20 + 1;
LAB_000614ec:
        uVar20 = uVar20 & 0xffff;
      }
      else if (sVar5 == 6) {
        uVar20 = uVar20 + 2;
        goto LAB_000614ec;
      }
LAB_000614f0:
      uVar12 = 3;
      if (*(short *)(param_1 + 0x90) < 0x3d) {
        if (0x1e < *(short *)(param_1 + 0x90)) {
          uVar12 = 2;
          goto LAB_00061504;
        }
      }
      else {
LAB_00061504:
        iVar8 = getRandom(uVar12);
        uVar20 = iVar8 + uVar20 & 0xffff;
      }
      if (uVar14 == 2) {
        iVar8 = getRandom(3);
        uVar20 = iVar8 + uVar20 & 0xffff;
      }
      break;
    case '\x03':
      iVar8 = decideRunByRandomRate(0x32,iVar8,iVar11);
      if (iVar8 != 0) {
        uVar20 = DAT_0006162c;
        goto LAB_00061546;
      }
LAB_000615e4:
      uVar20 = DAT_00061630;
      goto LAB_000615c2;
    case '\x04':
      iVar8 = decideRunByRandomRate(10,iVar8,iVar11);
      if (iVar8 == 0) goto LAB_000615e4;
      uVar20 = (uint)*(ushort *)
                      (*(int *)(iVar16 + DAT_00061444) + *(short *)(param_1 + 2) * 0x1a + 0xe);
      break;
    case '\x05':
      uVar20 = (uint)*(ushort *)
                      (*(int *)(iVar16 + DAT_00061604) + *(short *)(param_1 + 2) * 0x1a + 0xc);
    }
    if ((short)uVar20 != -1) {
LAB_00061546:
      sVar4 = 1;
      if ((short)uVar20 == -2) {
        sVar4 = *(short *)(param_1 + 0x90) + 2;
        __divsi3((int)sVar4,10);
        sVar5 = getfluctuantNumber();
        sVar4 = sVar4 + sVar5;
        sVar5 = __divsi3((int)sVar4 * (int)**(short **)(iVar16 + DAT_00061620),100);
        sVar4 = sVar4 + sVar5;
      }
      if (cVar18 != '\x01') {
        setDropItem(*(undefined4 *)(iVar16 + DAT_00061624),(int)(short)uVar20,
                    (int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),(int)sVar4);
      }
    }
LAB_000615c2:
    sVar13 = sVar13 + 1;
    cVar19 = cVar18;
  } while( true );
}

