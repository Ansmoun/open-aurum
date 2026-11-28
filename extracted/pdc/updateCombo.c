// updateCombo @ 0005be14

void updateCombo(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_0005bec4 + 0x5be20;
  iVar3 = **(int **)(iVar2 + DAT_0005bec8);
  if ((**(char **)(iVar2 + DAT_0005becc) == '\b') || (**(char **)(iVar2 + DAT_0005bed0) == '\0')) {
    **(char **)(iVar2 + DAT_0005bed0) = '\0';
    **(short **)(iVar2 + DAT_0005bed4) = **(short **)(iVar2 + DAT_0005bed4) + 1;
    checkSpecialComboKey();
    if ((int)*(short *)(iVar3 + 0xac) < (int)**(char **)(iVar2 + DAT_0005bed8)) {
      return;
    }
    setUnitAttackDirection(iVar3);
    if (4 < **(byte **)(iVar2 + DAT_0005bedc)) {
      return;
    }
    uVar1 = 1 << (uint)**(byte **)(iVar2 + DAT_0005bedc);
    if ((uVar1 & 0x1b) == 0) {
      if (-1 < (int)(uVar1 << 0x1d)) {
        return;
      }
      if (**(char **)(iVar2 + DAT_0005bee4) != '\0') {
        if (0x7f < *(byte *)(*(int *)(iVar2 + DAT_0005bee8) + 2)) goto LAB_0005beb2;
        **(undefined1 **)(iVar2 + DAT_0005beec) = 1;
      }
    }
    else {
      if (**(char **)(iVar2 + DAT_0005bee0) == '\0') goto LAB_0005beb2;
      **(char **)(iVar2 + DAT_0005bee0) = '\0';
    }
    setCombo();
  }
  else {
LAB_0005beb2:
    setUnitStatus(iVar3,0);
  }
  return;
}

