// runCutScene @ 000352c8

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000352e8) */
/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000356d6) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00035378) */
/* WARNING: Removing unreachable block (ram,0x000356d6) */
/* WARNING: Removing unreachable block (ram,0x000352e8) */
/* WARNING: Removing unreachable block (ram,0x00035378) */

void runCutScene(int param_1)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  char cVar9;
  undefined1 uVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  undefined2 *puVar15;
  char *pcVar16;
  int iVar17;
  short *psVar18;
  bool bVar19;
  
  iVar5 = DAT_00035a88;
  iVar12 = DAT_00035948;
  iVar17 = DAT_000355d0 + 0x352d4;
  iVar13 = *(int *)(iVar17 + DAT_000355d4);
  psVar18 = *(short **)(param_1 * 4 + iVar13);
  switch(psVar18[1]) {
  case 0:
    sVar1 = psVar18[3];
    iVar5 = *(int *)(iVar17 + DAT_000355d8);
    iVar12 = 0;
    if (sVar1 == 0) {
      do {
        pcVar16 = (char *)(iVar5 + iVar12 * 0x1e0);
        iVar6 = isHeroUnit(pcVar16);
        if (iVar6 != 0) goto LAB_0003535a;
        iVar12 = iVar12 + 1;
      } while (iVar12 != 0x28);
      pcVar16 = (char *)0x0;
    }
    else {
      psVar18 = (short *)(iVar5 + 2);
      iVar12 = 0;
      do {
        if (*psVar18 == sVar1) {
          pcVar16 = (char *)(iVar5 + iVar12 * 0x1e0);
          goto LAB_0003535a;
        }
        iVar12 = iVar12 + 1;
        psVar18 = psVar18 + 0xf0;
      } while (iVar12 != 0x28);
      pcVar16 = (char *)0x0;
    }
LAB_0003535a:
    psVar18 = *(short **)(iVar13 + param_1 * 4);
    if ((pcVar16 == (char *)0x0) && (psVar18[2] != 4)) {
      pcVar16 = (char *)**(undefined4 **)(iVar17 + DAT_000355dc);
    }
    switch(psVar18[2]) {
    case 0:
      uVar7 = 0;
      goto LAB_00035470;
    case 1:
      setUnitDirection(pcVar16,(int)(char)psVar18[4]);
      break;
    case 2:
      sVar1 = psVar18[5];
      iVar12 = (int)psVar18[4];
      psVar11 = (short *)(pcVar16 + 0x92);
      if (**(char **)(iVar17 + DAT_000355e0) == '\0') {
        iVar5 = cPtO((int)*psVar11);
        if (iVar5 != iVar12) goto LAB_00035a2c;
        iVar12 = cPtO((int)*(short *)(pcVar16 + 0x94));
        if (iVar12 != sVar1) goto LAB_00035a2c;
        setUnitStatus(pcVar16,0);
        iVar12 = 0;
        do {
          if (param_1 <= (short)iVar12) {
            *(undefined1 *)(*(int *)(iVar17 + DAT_000355e8) + param_1) = 1;
            goto LAB_000359ee;
          }
          iVar12 = iVar12 + 1;
        } while (*(char *)(*(int *)(iVar17 + DAT_000355e8) + iVar12 + -1) != '\0');
        goto switchD_000352e8_default;
      }
      setUnitStatus(pcVar16,0);
      uVar7 = cPtO((int)*psVar11);
      uVar8 = cPtO((int)*(short *)(pcVar16 + 0x94));
      uVar14 = *(undefined4 *)(iVar17 + DAT_000355e4);
      removeUnitPosition(uVar14,uVar7,uVar8,(int)*pcVar16);
      sVar2 = cOtP(iVar12);
      *psVar11 = sVar2;
      sVar2 = cOtP((int)sVar1);
      *(short *)(pcVar16 + 0x94) = sVar2;
      setUnitMapObjPosition(uVar14,iVar12,(int)sVar1,(int)*pcVar16,1);
      goto LAB_000354a4;
    case 3:
      uVar7 = 4;
LAB_00035470:
      setUnitStatus(pcVar16,uVar7);
      break;
    case 4:
      pcVar16 = (char *)addNewUnit((int)sVar1,2);
      psVar18 = *(short **)(iVar13 + param_1 * 4);
      dropUnit(*(undefined4 *)(iVar17 + DAT_000355e4),(int)psVar18[4],(int)psVar18[5],(int)*pcVar16,
               1);
LAB_000354a4:
      *(undefined1 *)(*(int *)(iVar17 + DAT_000355e8) + param_1) = 1;
      pcVar16 = *(char **)(iVar17 + DAT_000355ec);
      cVar9 = *pcVar16 + '\x01';
      goto LAB_000359f6;
    case 5:
      deleteGroupUnit(2,(int)sVar1);
      break;
    default:
      goto switchD_000352e8_default;
    }
    break;
  case 1:
    if (psVar18[2] == 0) {
      uVar7 = *(undefined4 *)(iVar17 + DAT_000355e4);
      iVar12 = (int)psVar18[4];
      iVar5 = (int)psVar18[5];
      if (**(char **)(iVar17 + DAT_000355e0) == '\0') {
        setCamera(uVar7,1,iVar12,iVar5);
        iVar12 = updateCamera(uVar7);
        if (iVar12 == 0) goto switchD_000352e8_default;
        break;
      }
      uVar8 = 0;
    }
    else {
      if (psVar18[2] != 1) goto switchD_000352e8_default;
      iVar5 = *(int *)(iVar17 + DAT_000355d8);
      iVar12 = 0;
      if (psVar18[3] == 0) {
        do {
          pcVar16 = (char *)(iVar5 + iVar12 * 0x1e0);
          iVar13 = isHeroUnit(pcVar16);
          if (iVar13 != 0) goto LAB_0003555e;
          iVar12 = iVar12 + 1;
        } while (iVar12 != 0x28);
      }
      else {
        iVar12 = 0;
        psVar11 = (short *)(iVar5 + 2);
        do {
          if (*psVar11 == psVar18[3]) {
            pcVar16 = (char *)(iVar5 + iVar12 * 0x1e0);
            goto LAB_0003555e;
          }
          iVar12 = iVar12 + 1;
          psVar11 = psVar11 + 0xf0;
        } while (iVar12 != 0x28);
      }
      pcVar16 = (char *)**(undefined4 **)(iVar17 + DAT_00035aa4);
LAB_0003555e:
      uVar8 = 2;
      uVar7 = *(undefined4 *)(iVar17 + DAT_000355e4);
      iVar5 = (int)*pcVar16;
      iVar12 = -1;
    }
    setCamera(uVar7,uVar8,iVar12,iVar5);
    break;
  case 2:
    sVar1 = psVar18[3];
    if (psVar18[2] == 0) {
      *(undefined2 *)(sVar1 * 2 + *(int *)(iVar17 + DAT_000355f0)) = 3;
      **(short **)(iVar17 + DAT_000355f4) = sVar1;
      removeQuestReceiveData((int)sVar1);
      uVar7 = 1;
LAB_000355c2:
      putNewAlert((int)sVar1,uVar7);
    }
    else if (psVar18[2] == 1) {
      *(undefined2 *)(sVar1 * 2 + *(int *)(iVar17 + DAT_000355f0)) = 2;
      **(short **)(iVar17 + DAT_000355f4) = sVar1;
      putQuestReceiveData((int)sVar1);
      uVar7 = 0;
      goto LAB_000355c2;
    }
    questEmoticonCheck(*(undefined4 *)(iVar17 + DAT_000355e4));
    break;
  case 3:
    sVar1 = psVar18[4];
    sVar2 = psVar18[3];
    if (psVar18[2] == 0) {
      iVar12 = putItemToInven((int)sVar2,(int)sVar1);
      if (iVar12 == 0) {
        **(short **)(iVar17 + DAT_0003592c) = sVar1;
        putNewAlert((int)sVar2,3);
      }
    }
    else if (psVar18[2] == 1) {
      removeItemFromInven((int)sVar2,(int)sVar1);
    }
    break;
  case 4:
    if (psVar18[2] == 0) {
      if (**(char **)(iVar17 + DAT_00035930) == '\0') {
        play((int)psVar18[3]);
      }
    }
    else if (psVar18[2] == 1) {
      BGM_StopMusic();
      stop();
    }
    break;
  case 5:
    if ((psVar18[2] != 0) || (**(char **)(iVar17 + DAT_00035930) != '\0'))
    goto switchD_000352e8_default;
    sVar1 = psVar18[4];
    sVar2 = psVar18[3];
    pcVar16 = *(char **)(iVar17 + DAT_00035934);
    if (*pcVar16 != '\0') {
      *pcVar16 = '\0';
      vib((int)sVar2);
      setShake((int)(char)sVar1,4);
    }
    updateShake();
    if (**(char **)(iVar17 + DAT_00035938) != '\0') goto switchD_000352e8_default;
    *pcVar16 = '\x01';
LAB_00035790:
    *(undefined1 *)(*(int *)(iVar17 + DAT_00035940) + param_1) = 1;
    goto LAB_000359ee;
  case 6:
    switch(psVar18[2]) {
    case 0:
      psVar11 = *(short **)(iVar17 + DAT_0003593c);
      if (**(char **)(iVar17 + DAT_00035930) != '\0') {
        *psVar11 = 0;
        *(undefined1 *)(*(int *)(iVar17 + DAT_00035940) + param_1) = 1;
        **(char **)(iVar17 + DAT_00035944) = **(char **)(iVar17 + DAT_00035944) + '\x01';
        **(undefined1 **)(iVar17 + DAT_00035948) = 0;
        goto switchD_000352e8_default;
      }
      if (0xf < *psVar11) {
        *psVar11 = *psVar11 + -0xf;
        goto switchD_000352e8_default;
      }
      *psVar11 = 0;
      *(undefined1 *)(*(int *)(iVar17 + DAT_00035940) + param_1) = 1;
      **(char **)(iVar17 + DAT_00035944) = **(char **)(iVar17 + DAT_00035944) + '\x01';
      pcVar16 = *(char **)(iVar17 + DAT_00035948);
      cVar9 = '\0';
      break;
    case 1:
      pcVar16 = *(char **)(iVar17 + DAT_00035934);
      if (*pcVar16 != '\0') {
        *pcVar16 = '\0';
        **(undefined1 **)(iVar17 + iVar12) = 1;
        **(undefined4 **)(iVar17 + DAT_0003594c) = 0;
      }
      psVar11 = *(short **)(iVar17 + DAT_0003593c);
      if ((**(char **)(iVar17 + DAT_00035930) == '\0') && (*psVar11 < 0xf0)) {
        *psVar11 = *psVar11 + 0xf;
        goto switchD_000352e8_default;
      }
      *psVar11 = 0xff;
      cVar9 = '\x01';
      *(undefined1 *)(*(int *)(iVar17 + DAT_00035940) + param_1) = 1;
      **(char **)(iVar17 + DAT_00035944) = **(char **)(iVar17 + DAT_00035944) + '\x01';
      break;
    case 2:
      **(undefined1 **)(iVar17 + DAT_00035950) = 1;
      goto LAB_00035790;
    case 3:
      **(undefined1 **)(iVar17 + DAT_00035950) = 2;
      goto LAB_000359e6;
    default:
      goto switchD_000352e8_default;
    }
    goto LAB_000359f6;
  case 7:
    if (psVar18[2] != 0) goto switchD_000352e8_default;
    sVar1 = psVar18[3];
    psVar11 = *(short **)(iVar17 + DAT_00035954);
    *psVar11 = sVar1;
    if (sVar1 < 0) {
      *psVar11 = sVar1 + 0x100;
    }
    uVar3 = cOtP((int)psVar18[4]);
    uVar4 = cOtP((int)psVar18[5]);
    iVar12 = **(int **)(iVar17 + DAT_00035958);
    *(undefined2 *)(iVar12 + 0x92) = uVar3;
    *(undefined2 *)(iVar12 + 0x94) = uVar4;
    bVar19 = **(short **)(iVar17 + DAT_0003595c) == *psVar11;
    if (bVar19) {
      setAllUnitPosition(*(undefined4 *)(iVar17 + DAT_00035960));
    }
    setGameStatusGamePlaying(bVar19);
    break;
  case 8:
    if (psVar18[2] == 0) {
      **(int **)(iVar17 + DAT_00035964) = (int)psVar18[3];
      *(undefined1 *)(*(int *)(iVar17 + DAT_00035940) + param_1) = 1;
      **(char **)(iVar17 + DAT_00035944) = **(char **)(iVar17 + DAT_00035944) + '\x01';
      setGameStatusGamePlaying(2);
    }
    goto switchD_000352e8_default;
  case 9:
    if (psVar18[2] == 0) {
      uVar10 = (undefined1)psVar18[5];
      iVar5 = (int)psVar18[3];
      psVar11 = (short *)(*(int *)(iVar17 + DAT_00035968) + 2);
      iVar12 = 0;
      do {
        if (*psVar11 == psVar18[4]) {
          iVar12 = *(int *)(iVar17 + DAT_00035968) + iVar12 * 0x1e0;
          goto LAB_00035888;
        }
        iVar12 = iVar12 + 1;
        psVar11 = psVar11 + 0xf0;
      } while (iVar12 != 0x28);
      iVar12 = **(int **)(iVar17 + DAT_00035958);
LAB_00035888:
      iVar6 = (int)*(short *)(iVar12 + 0x92);
      iVar13 = (int)*(short *)(iVar12 + 0x94);
      cVar9 = *(char *)(iVar12 + 0x97);
      uVar7 = getEffectTotalFrame(iVar5);
      iVar12 = (int)cVar9;
    }
    else {
      if (psVar18[2] != 1) break;
      iVar5 = (int)psVar18[3];
      iVar6 = cOtP((int)psVar18[4]);
      iVar13 = cOtP((int)psVar18[5]);
      uVar7 = getEffectTotalFrame(iVar5);
      iVar12 = 0;
      uVar10 = 1;
    }
    createEffectObject(iVar6,iVar13,uVar10,iVar12,iVar5,uVar7);
    break;
  case 10:
    if (psVar18[2] != 0) goto switchD_000352e8_default;
    psVar11 = *(short **)(iVar17 + DAT_0003596c);
    if (**(char **)(iVar17 + DAT_00035934) != '\0') {
      **(char **)(iVar17 + DAT_00035934) = '\0';
      *psVar11 = -1;
    }
    sVar1 = *psVar11;
    *psVar11 = sVar1 + 1;
    if ((short)(sVar1 + 1) != psVar18[3]) goto switchD_000352e8_default;
    break;
  case 0xb:
    if (psVar18[2] == 0) {
      pcVar16 = *(char **)(iVar17 + DAT_00035a84);
      if (*pcVar16 == -1) {
        *pcVar16 = '\0';
        **(undefined2 **)(iVar17 + iVar5) = 0;
        **(undefined2 **)(iVar17 + DAT_00035a8c) = 0;
        loadCutSceneImage();
      }
      if ((**(char **)(iVar17 + DAT_00035a90) == '\0') && (*pcVar16 < '\a'))
      goto switchD_000352e8_default;
      puVar15 = *(undefined2 **)(iVar17 + DAT_00035a8c);
      *pcVar16 = -1;
      *puVar15 = 0xffff;
    }
    else {
      if (psVar18[2] != 1) goto switchD_000352e8_default;
      pcVar16 = *(char **)(iVar17 + DAT_00035a84);
      if (*pcVar16 == -1) {
        *pcVar16 = '\0';
        **(undefined2 **)(iVar17 + iVar5) = 0;
        **(undefined2 **)(iVar17 + DAT_00035a8c) = 1;
        loadCutSceneImage();
      }
      if (*pcVar16 < '\x03') goto switchD_000352e8_default;
      puVar15 = *(undefined2 **)(iVar17 + DAT_00035a8c);
      *pcVar16 = -1;
      *puVar15 = 0xffff;
    }
    freeCutSceneImage();
    break;
  default:
    goto switchD_000352e8_default;
  }
LAB_000359e6:
  *(undefined1 *)(*(int *)(iVar17 + DAT_00035a94) + param_1) = 1;
LAB_000359ee:
  pcVar16 = *(char **)(iVar17 + DAT_00035a98);
  cVar9 = *pcVar16 + '\x01';
LAB_000359f6:
  *pcVar16 = cVar9;
switchD_000352e8_default:
  while ((pcVar16 = (char *)0x0, *psVar18 == 0 && (**(char **)(iVar17 + DAT_00035a90) == '\0'))) {
    psVar18 = (short *)0xffffffff;
    **(undefined1 **)(iVar17 + DAT_00035a84) = 0xff;
    **(undefined2 **)(iVar17 + DAT_00035a88) = 0xffff;
    **(undefined2 **)(iVar17 + DAT_00035a8c) = 0xffff;
    FUN_000352d2();
LAB_00035a2c:
    setUnitStatus(pcVar16,1);
    iVar12 = pcVar16[0x97] * 2;
    moveMapP(pcVar16,(int)pcVar16[0x97],*(char *)(iVar12 + *(int *)(iVar17 + DAT_00035a9c)) * 3,
             *(char *)(*(int *)(iVar17 + DAT_00035a9c) + iVar12 + 1) * 3,1,0);
    updateCamera(*(undefined4 *)(iVar17 + DAT_00035aa0));
  }
  return;
}

