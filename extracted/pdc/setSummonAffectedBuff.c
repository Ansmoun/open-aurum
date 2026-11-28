// setSummonAffectedBuff @ 0006867c

void setSummonAffectedBuff(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = getUnitAffectedBuffIndex(0x3c);
  if (-1 < iVar1) {
    getBladeSkill(4);
    param_2 = param_2 + iVar1 * 0xc;
    *(undefined1 *)(param_2 + 0x1a8) = 1;
    *(undefined4 *)(param_2 + 0x1ac) = 0xffffffff;
    *(undefined4 *)(param_2 + 0x1b0) = param_3;
  }
  return;
}

