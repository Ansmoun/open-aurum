// drawUnitHalo @ 00056eb8

undefined8 drawUnitHalo(char *param_1,undefined4 param_2,undefined4 param_3)

{
  short extraout_r1;
  int iVar1;
  uint uVar2;
  int iVar3;
  char *local_18;
  undefined4 local_14;
  
  local_18 = param_1;
  local_14 = param_2;
  if ((param_1 != (char *)0x0) && (uVar2 = *(ushort *)(param_1 + 2) - 0x53 & 0xffff, uVar2 < 0x16))
  {
    iVar3 = (int)*(char *)(DAT_00056f30 + 0x56ed4 + uVar2);
    if (iVar3 != -1) {
      __aeabi_idivmod((int)*param_1 + **(int **)(DAT_00056f34 + 0x56ee2),0x14);
      iVar1 = (int)extraout_r1;
      if (iVar1 < 10) {
        iVar1 = iVar1 * 10 + 100;
      }
      else {
        iVar1 = iVar1 * -10 + 300;
      }
      GRP_SetAlpha(iVar1);
      local_18 = (char *)0x7;
      local_14 = 1;
      GRP_DrawImageEX(*(undefined4 *)((iVar3 + 6) * 4 + *(int *)(DAT_00056f38 + 0x56f1a)),param_2,
                      param_3,4);
    }
  }
  return CONCAT44(local_14,local_18);
}

