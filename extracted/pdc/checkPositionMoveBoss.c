// checkPositionMoveBoss @ 00033810

undefined8 checkPositionMoveBoss(int param_1,int param_2,int param_3,int param_4,char param_5)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int local_20;
  
  local_20 = param_1;
  if ((param_3 < 0) || (param_2 < 0)) {
LAB_000338b4:
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    if ((*(char *)(param_1 + DAT_000338b8) <= param_2) ||
       (local_20 = (int)*(char *)(param_1 + DAT_000338bc), local_20 <= param_3)) goto LAB_000338b6;
    bVar1 = *(byte *)(param_1 + param_2 * 0x33 + param_3 + DAT_000338c0 + 4);
    iVar3 = (int)(char)bVar1;
    if ((iVar3 == 0x7f) || (-1 < (int)((uint)(byte)~bVar1 << 0x18))) {
      uVar2 = 1;
      if (iVar3 == -1) goto LAB_000338b6;
    }
    else if (*(short *)(*(int *)(DAT_000338c4 + 0x3385a) + param_4 * 0x1e0 + 0xa6) == 1) {
      if ((param_3 < 1) || (param_2 < 1)) goto LAB_000338b4;
      if ((*(char *)(param_1 + DAT_000338b8) + -1 <= param_2) || (local_20 + -1 <= param_3))
      goto LAB_000338b6;
    }
    uVar2 = 1;
    if ((iVar3 != param_4) &&
       ((uVar2 = 0, iVar3 != 0x7f &&
        (*(short *)(*(int *)(DAT_000338c8 + 0x3389e) + iVar3 * 0x1e0 + 0xa6) != 2)))) {
      uVar2 = (uint)(param_5 != '\0');
    }
  }
LAB_000338b6:
  return CONCAT44(local_20,uVar2);
}

