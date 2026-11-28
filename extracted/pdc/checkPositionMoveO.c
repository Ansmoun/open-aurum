// checkPositionMoveO @ 00033728

bool checkPositionMoveO(int param_1,int param_2,int param_3,int param_4,char param_5)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  if ((param_3 < 0) || (param_2 < 0)) {
LAB_000337fa:
    bVar4 = false;
  }
  else {
    if (*(char *)(param_1 + DAT_00033800) <= param_2) {
      return false;
    }
    if (*(char *)(param_1 + DAT_00033804) <= param_3) {
      return false;
    }
    bVar1 = *(byte *)(param_1 + param_2 * 0x33 + param_3 + DAT_00033808 + 4);
    iVar3 = (int)(char)bVar1;
    iVar2 = *(int *)(DAT_0003380c + 0x3376c);
    if (((iVar3 != 0x7f) && ((int)((uint)(byte)~bVar1 << 0x18) < 0)) &&
       (*(short *)(param_4 * 0x1e0 + iVar2 + 0xa6) == 1)) {
      if ((param_3 < 1) || (param_2 < 1)) goto LAB_000337fa;
      if (*(char *)(param_1 + DAT_00033800) + -1 <= param_2) {
        return false;
      }
      if (*(char *)(param_1 + DAT_00033804) + -1 <= param_3) {
        return false;
      }
    }
    if (((*(char *)(iVar2 + param_4 * 0x1e0 + 0x12) == '\x06') ||
        (bVar4 = false, *(char *)(param_1 + param_2 * 0x33 + param_3 + 0xd) == '\0')) &&
       ((bVar4 = true, iVar3 != -1 &&
        (((iVar3 != param_4 && (bVar4 = false, iVar3 != 0x7f)) &&
         (*(short *)(iVar2 + iVar3 * 0x1e0 + 0xa6) != 2)))))) {
      bVar4 = param_5 != '\0';
    }
  }
  return bVar4;
}

