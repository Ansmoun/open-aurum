// setUnitImageNumber @ 00069290

void setUnitImageNumber(int param_1)

{
  short sVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  short *psVar13;
  char *local_2c;
  
  iVar10 = DAT_00069554;
  iVar2 = checkMonsterCostumeStatus((int)*(short *)(param_1 + 2));
  iVar4 = DAT_0006955c;
  iVar7 = (int)*(short *)(param_1 + 2);
  iVar10 = iVar10 + 0x692aa;
  iVar8 = *(int *)(iVar10 + DAT_00069558);
  sVar1 = *(short *)(iVar7 * 0x16 + iVar8);
  *(short *)(param_1 + 4) = sVar1;
  iVar12 = *(int *)(iVar10 + iVar4);
  iVar9 = (int)sVar1;
  *(char *)(param_1 + 6) = (char)*(undefined2 *)(iVar12 + iVar9 * 0x14);
  local_2c = *(char **)(iVar10 + DAT_00069560);
  iVar4 = 0;
  do {
    if (((int)*local_2c == (int)*(short *)(iVar9 * 0x14 + iVar12)) &&
       ((int)*(short *)(iVar8 + iVar7 * 0x16 + 2) == (int)local_2c[1])) {
      *(char *)(param_1 + 6) = (char)iVar4;
      break;
    }
    iVar4 = iVar4 + 1;
    local_2c = local_2c + 2;
  } while (iVar4 != 0x28);
  if (iVar2 == 0) {
    iVar4 = iVar12 + iVar9 * 0x14;
    *(char *)(param_1 + 7) = (char)*(undefined2 *)(iVar4 + 2);
    pcVar3 = *(char **)(iVar10 + DAT_00069568);
    uVar5 = 0;
    do {
      if (((int)*pcVar3 == (int)*(short *)(iVar4 + 2)) &&
         ((int)*(short *)(iVar8 + iVar7 * 0x16 + 4) == (int)pcVar3[1])) goto LAB_00069370;
      uVar5 = uVar5 + 1;
      pcVar3 = pcVar3 + 2;
    } while (uVar5 != 0x37);
  }
  else {
    uVar5 = (uint)*(ushort *)(*(int *)(iVar10 + DAT_00069564) + iVar7 * 0x1a + 0x14);
LAB_00069370:
    *(char *)(param_1 + 7) = (char)uVar5;
  }
  iVar4 = iVar12 + iVar9 * 0x14;
  *(undefined2 *)(param_1 + 8) = *(undefined2 *)(iVar4 + 4);
  iVar11 = 0;
  iVar6 = 0;
  do {
    psVar13 = (short *)(iVar11 + *(int *)(iVar10 + DAT_0006956c));
    if ((*(short *)(iVar4 + 4) == *psVar13) && (*(short *)(iVar7 * 0x16 + iVar8 + 6) == psVar13[1]))
    {
      *(short *)(param_1 + 8) = (short)iVar6;
      break;
    }
    iVar6 = iVar6 + 1;
    iVar11 = iVar11 + 4;
  } while (iVar6 != 0xac);
  if (iVar2 == 0) {
    iVar2 = iVar12 + iVar9 * 0x14;
    *(char *)(param_1 + 10) = (char)*(undefined2 *)(iVar2 + 6);
    pcVar3 = *(char **)(iVar10 + DAT_00069570);
    iVar4 = 0;
    do {
      if (((int)*pcVar3 == (int)*(short *)(iVar2 + 6)) &&
         ((int)*(short *)(iVar8 + iVar7 * 0x16 + 8) == (int)pcVar3[1])) {
        *(char *)(param_1 + 10) = (char)iVar4;
        break;
      }
      iVar4 = iVar4 + 1;
      pcVar3 = pcVar3 + 2;
    } while (iVar4 != 0x3d);
    iVar4 = iVar12 + iVar9 * 0x14;
    *(char *)(param_1 + 0xb) = (char)*(undefined2 *)(iVar4 + 8);
    pcVar3 = *(char **)(iVar10 + DAT_000696f0);
    uVar5 = 0;
    do {
      if (((int)*pcVar3 == (int)*(short *)(iVar4 + 8)) &&
         ((int)*(short *)(iVar7 * 0x16 + iVar8 + 10) == (int)pcVar3[1])) goto LAB_00069460;
      uVar5 = uVar5 + 1;
      pcVar3 = pcVar3 + 2;
    } while (uVar5 != 0x2f);
  }
  else {
    iVar4 = *(int *)(iVar10 + DAT_00069564) + iVar7 * 0x1a;
    *(char *)(param_1 + 10) = (char)*(undefined2 *)(iVar4 + 0x16);
    uVar5 = (uint)*(ushort *)(iVar4 + 0x18);
LAB_00069460:
    *(char *)(param_1 + 0xb) = (char)uVar5;
  }
  iVar2 = iVar12 + iVar9 * 0x14;
  *(char *)(param_1 + 0xc) = (char)*(undefined2 *)(iVar2 + 10);
  pcVar3 = *(char **)(iVar10 + DAT_00069574);
  iVar4 = 0;
  do {
    if (((int)*pcVar3 == (int)*(short *)(iVar2 + 10)) &&
       ((int)*(short *)(iVar8 + iVar7 * 0x16 + 0xc) == (int)pcVar3[1])) {
      *(char *)(param_1 + 0xc) = (char)iVar4;
      break;
    }
    iVar4 = iVar4 + 1;
    pcVar3 = pcVar3 + 2;
  } while (iVar4 != 0x53);
  iVar4 = iVar12 + iVar9 * 0x14;
  *(char *)(param_1 + 0xd) = (char)*(undefined2 *)(iVar4 + 0xc);
  pcVar3 = *(char **)(iVar10 + DAT_00069578);
  iVar2 = 0;
  do {
    if (((int)*pcVar3 == (int)*(short *)(iVar4 + 0xc)) &&
       ((int)*(short *)(iVar7 * 0x16 + iVar8 + 0xe) == (int)pcVar3[1])) {
      *(char *)(param_1 + 0xd) = (char)iVar2;
      break;
    }
    iVar2 = iVar2 + 1;
    pcVar3 = pcVar3 + 2;
  } while (iVar2 != 0x3f);
  iVar2 = iVar12 + iVar9 * 0x14;
  *(char *)(param_1 + 0xe) = (char)*(undefined2 *)(iVar2 + 0xe);
  pcVar3 = *(char **)(iVar10 + DAT_0006957c);
  iVar4 = 0;
  do {
    if (((int)*pcVar3 == (int)*(short *)(iVar2 + 0xe)) &&
       ((int)*(short *)(iVar8 + iVar7 * 0x16 + 0x10) == (int)pcVar3[1])) {
      *(char *)(param_1 + 0xe) = (char)iVar4;
      break;
    }
    iVar4 = iVar4 + 1;
    pcVar3 = pcVar3 + 2;
  } while (iVar4 != 0x30);
  iVar4 = iVar12 + iVar9 * 0x14;
  *(char *)(param_1 + 0xf) = (char)*(undefined2 *)(iVar4 + 0x10);
  pcVar3 = *(char **)(iVar10 + DAT_000696e8);
  iVar2 = 0;
  do {
    if (((int)*pcVar3 == (int)*(short *)(iVar4 + 0x10)) &&
       ((int)*(short *)(iVar7 * 0x16 + iVar8 + 0x12) == (int)pcVar3[1])) {
      *(char *)(param_1 + 0xf) = (char)iVar2;
      break;
    }
    iVar2 = iVar2 + 1;
    pcVar3 = pcVar3 + 2;
  } while (iVar2 != 0x2e);
  iVar12 = iVar12 + iVar9 * 0x14;
  *(char *)(param_1 + 0x10) = (char)*(undefined2 *)(iVar12 + 0x12);
  pcVar3 = *(char **)(iVar10 + DAT_000696ec);
  iVar10 = 0;
  while (((int)*pcVar3 != (int)*(short *)(iVar12 + 0x12) ||
         ((int)*(short *)(iVar8 + iVar7 * 0x16 + 0x14) != (int)pcVar3[1]))) {
    iVar10 = iVar10 + 1;
    pcVar3 = pcVar3 + 2;
    if (iVar10 == 0x2c) {
LAB_0006961e:
      if (iVar9 != -1) {
        loadMyAnim(param_1);
      }
      if (*(short *)(param_1 + 8) != -1) {
        loadMyBody(param_1);
      }
      if (*(char *)(param_1 + 7) != -1) {
        loadMyHead(param_1);
      }
      if (*(char *)(param_1 + 6) != -1) {
        loadMyHelmet(param_1);
      }
      if (*(char *)(param_1 + 10) != -1) {
        loadMySword(param_1);
      }
      if (*(char *)(param_1 + 0xb) != -1) {
        loadMyShield(param_1);
      }
      if (*(char *)(param_1 + 0xc) != -1) {
        loadMyArmor(param_1);
      }
      if (*(char *)(param_1 + 0xd) != -1) {
        loadMyRighthand(param_1);
      }
      if (*(char *)(param_1 + 0xe) != -1) {
        loadMyLefthand(param_1);
      }
      if (*(char *)(param_1 + 0xf) != -1) {
        loadMyBoots(param_1);
      }
      if (*(char *)(param_1 + 0x10) != -1) {
        loadMyEtclayer(param_1);
      }
      return;
    }
  }
  *(char *)(param_1 + 0x10) = (char)iVar10;
  goto LAB_0006961e;
}

