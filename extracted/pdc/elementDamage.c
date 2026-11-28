// elementDamage @ 000575e0

int elementDamage(int param_1,int param_2,int param_3,int param_4,short param_5,short param_6,
                 short param_7,short param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = __divsi3(param_1 * param_5,DAT_00057660);
  iVar2 = __divsi3(param_2 * param_6,DAT_00057660);
  iVar3 = __divsi3(param_3 * param_7,DAT_00057660);
  iVar4 = __divsi3(param_4 * param_8,DAT_00057660);
  return (param_1 + iVar1 & ~(param_1 + iVar1) >> 0x1f) +
         (param_2 + iVar2 & ~(param_2 + iVar2) >> 0x1f) +
         (param_3 + iVar3 & ~(param_3 + iVar3) >> 0x1f) +
         (param_4 + iVar4 & ~(param_4 + iVar4) >> 0x1f);
}

