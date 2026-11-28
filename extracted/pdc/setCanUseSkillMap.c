// setCanUseSkillMap @ 0005f3e0

void setCanUseSkillMap(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  if (param_1 != 0x5c) {
    if (param_1 < 0x5d) {
      if ((param_1 != 0x2b) && ((param_1 != 0x44 && (param_1 != 0x18)))) {
LAB_0005f408:
        iVar2 = *(int *)(DAT_0005f43c + 0x5f412) + param_1 * 0x24;
        if ((*(short *)(iVar2 + 2) < 0) &&
           ((*(short *)(iVar2 + 4) < 0 && (*(short *)(iVar2 + 6) < 0)))) {
          uVar1 = 0;
          goto LAB_0005f432;
        }
      }
    }
    else if ((param_1 != 0x6e) && ((param_1 < 0x6e || (6 < param_1 - 0xddU)))) goto LAB_0005f408;
  }
  uVar1 = 1;
LAB_0005f432:
  **(undefined1 **)(setCanUseSkillMap + DAT_0005f438 + 6) = uVar1;
  return;
}

