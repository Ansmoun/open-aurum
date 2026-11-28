// checkPositionMove @ 0003369c

undefined8 checkPositionMove(int param_1,int param_2,int param_3,int param_4)

{
  byte bVar1;
  uint uVar2;
  
  if ((param_3 < 0) || (param_2 < 0)) {
LAB_00033712:
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    if ((*(char *)(param_1 + DAT_00033718) <= param_2) ||
       (*(char *)(param_1 + DAT_0003371c) <= param_3)) goto LAB_00033714;
    bVar1 = *(byte *)(param_1 + param_2 * 0x33 + param_3 + DAT_00033720 + 4);
    if (((bVar1 != 0x7f) && ((int)((uint)(byte)~bVar1 << 0x18) < 0)) &&
       (*(short *)(*(int *)(DAT_00033724 + 0x336dc) + param_4 * 0x1e0 + 0xa6) == 1)) {
      if ((param_3 < 1) || (param_2 < 1)) goto LAB_00033712;
      if ((*(char *)(param_1 + DAT_00033718) + -1 <= param_2) ||
         (*(char *)(param_1 + DAT_0003371c) + -1 <= param_3)) goto LAB_00033714;
    }
    uVar2 = (uint)(*(char *)(param_1 + param_2 * 0x33 + param_3 + 0xd) == '\0');
  }
LAB_00033714:
  return CONCAT44(param_1,uVar2);
}

