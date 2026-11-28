// gamePlayingPressTouch4iPad @ 0006092c

void gamePlayingPressTouch4iPad(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  char *pcVar8;
  int *piVar9;
  int *piVar10;
  int *piVar11;
  int iVar12;
  int local_2c;
  int local_28;
  
  iVar2 = getViewType();
  iVar12 = DAT_00060c30 + 0x60944;
  if (**(int **)(iVar12 + DAT_00060c34) != 2) {
    return;
  }
  if (**(char **)(iVar12 + DAT_00060c38) != '\x01') {
    return;
  }
  piVar9 = *(int **)(iVar12 + DAT_00060c3c);
  if (*(char *)(*piVar9 + 0x96) == '\v') {
    return;
  }
  **(undefined1 **)(iVar12 + DAT_00060c40) = 1;
  **(undefined1 **)(iVar12 + DAT_00060c44) = 0;
  piVar10 = *(int **)(iVar12 + DAT_00060c48);
  piVar11 = *(int **)(iVar12 + DAT_00060c4c);
  if (param_3 != 0) {
LAB_00060ac0:
    if (iVar2 == 2) {
      local_2c = param_1;
      local_28 = param_2;
    }
    else {
      local_28 = **(int **)(iVar12 + DAT_00060c78) - param_1;
      local_2c = param_2;
    }
    iVar5 = *piVar11;
    iVar3 = *piVar10;
    iVar6 = piVar10[1];
    iVar2 = withinRange(iVar3,iVar6,local_2c,local_28);
    iVar5 = iVar5 / 2 + 0x28;
    if (iVar5 * iVar5 < iVar2) {
LAB_00060b7c:
      iVar3 = piVar11[2];
      iVar2 = withinRange(piVar10[3],piVar10[4],local_2c,local_28);
      iVar3 = iVar3 / 2 + 5;
      if (iVar3 * iVar3 < iVar2) {
        return;
      }
      if (param_3 == 0) {
        bVar4 = **(byte **)(iVar12 + DAT_00060c58) + 1;
        **(byte **)(iVar12 + DAT_00060c58) = bVar4;
        **(undefined1 **)(iVar12 + DAT_00060c5c) = 0;
        if (0 < (int)((uint)bVar4 * 0x1000000)) {
          **(undefined1 **)(iVar12 + DAT_00060c60) = 2;
          **(undefined4 **)(iVar12 + DAT_00060c64) = 0xfffffffb;
          **(undefined1 **)(iVar12 + DAT_00060c68) = 1;
        }
      }
      if (**(char **)(iVar12 + DAT_00060c6c) != '\x02') {
        return;
      }
      if (**(char **)(iVar12 + DAT_00060c70) == '\b') {
        return;
      }
      **(char **)(iVar12 + DAT_00060c70) = '\b';
      **(undefined1 **)(iVar12 + DAT_00060c74) = 8;
      return;
    }
    if (iVar3 < local_2c) {
      if (local_28 < iVar6) {
        iVar6 = iVar6 - local_28;
        iVar2 = 4;
      }
      else {
        iVar2 = 0;
        iVar6 = local_28 - iVar6;
      }
      if (iVar6 < local_2c - iVar3) {
        iVar2 = 6;
      }
    }
    else {
      uVar7 = iVar3 - local_2c;
      if (local_28 < iVar6) {
        iVar2 = 4;
        if (iVar6 - local_28 < (int)uVar7) {
          iVar2 = 2;
        }
      }
      else {
        iVar2 = ((((int)uVar7 >> 0x1f) - (local_28 - iVar6 >> 0x1f)) +
                (uint)((uint)(local_28 - iVar6) <= uVar7)) * 2;
      }
    }
    pcVar8 = *(char **)(iVar12 + DAT_00060c54);
    if (param_3 == 0) {
      iVar3 = *piVar9;
    }
    else {
      iVar3 = *piVar9;
      if (*(char *)(iVar3 + 0x96) != '\x02') goto LAB_00060c0c;
      if (*pcVar8 == iVar2) goto LAB_00060b7c;
    }
    setUnitStatus(iVar3,0);
LAB_00060c0c:
    cVar1 = (char)iVar2;
    **(char **)(iVar12 + DAT_00060c70) = cVar1;
    **(char **)(iVar12 + DAT_00060c74) = cVar1;
    **(char **)(iVar12 + DAT_00060c7c) = cVar1;
    **(undefined1 **)(iVar12 + DAT_00060c80) = 1;
    *pcVar8 = cVar1;
    return;
  }
  iVar3 = closePointToRect(param_1,param_2,piVar10[6] + -5,piVar10[7] + -5,piVar11[4] + 10,
                           piVar11[5] + 10);
  if (iVar3 != 0) {
    **(byte **)(iVar12 + DAT_00060c50) = **(byte **)(iVar12 + DAT_00060c50) ^ 1;
    play(0x1e,0);
    return;
  }
  iVar3 = closePointToRect(param_1,param_2,piVar10[9] + -5,piVar10[10] + -5,piVar11[6] + 10,
                           piVar11[7] + 10);
  if (iVar3 == 0) {
    iVar3 = closePointToRect(param_1,param_2,piVar10[0xc] + -5,piVar10[0xd] + -5,piVar11[8] + 10,
                             piVar11[9] + 10);
    if (iVar3 == 0) {
      iVar3 = closePointToRect(param_1,param_2,piVar10[0xf] + -5,piVar10[0x10] + -5,piVar11[10] + 10
                               ,piVar11[0xb] + 10);
      if (iVar3 != 0) {
        iVar2 = *piVar9;
        iVar3 = (uint)**(byte **)(iVar12 + DAT_00060c50) * 0x4000000 + 0x2000000;
        goto LAB_00060a2e;
      }
      iVar3 = closePointToRect(param_1,param_2,piVar10[0x12] + -5,piVar10[0x13] + -5,
                               piVar11[0xc] + 10,piVar11[0xd] + 10);
      if (iVar3 == 0) {
        iVar3 = closePointToRect(param_1,param_2,piVar10[0x15] + -5,piVar10[0x16] + -5,
                                 piVar11[0xe] + 10,piVar11[0xf] + 10);
        if (iVar3 != 0) {
          iVar3 = 9;
          iVar2 = *piVar9;
          goto LAB_00060aba;
        }
        goto LAB_00060ac0;
      }
      iVar2 = *piVar9;
      iVar3 = 0x3000000;
      bVar4 = **(byte **)(iVar12 + DAT_00060c50);
    }
    else {
      iVar2 = *piVar9;
      iVar3 = 0x1000000;
      bVar4 = **(byte **)(iVar12 + DAT_00060c50);
    }
    iVar3 = (uint)bVar4 * 0x4000000 + iVar3;
  }
  else {
    iVar2 = *piVar9;
    iVar3 = (uint)**(byte **)(iVar12 + DAT_00060c50) << 0x1a;
  }
LAB_00060a2e:
  iVar3 = iVar3 >> 0x18;
LAB_00060aba:
  useSlot(iVar2,iVar3);
  return;
}

