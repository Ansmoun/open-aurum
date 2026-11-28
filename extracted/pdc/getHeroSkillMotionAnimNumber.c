// getHeroSkillMotionAnimNumber @ 00068d68

int getHeroSkillMotionAnimNumber(int param_1,uint param_2)

{
  int iVar1;
  
  if ((*(byte *)(param_1 + 0x98) < 0x3f) && (param_2 < 0x23)) {
    iVar1 = (int)*(char *)((char)*(byte *)(param_1 + 0x98) * 0x23 + param_2 +
                          *(int *)(DAT_00068d90 + 0x68d82));
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

