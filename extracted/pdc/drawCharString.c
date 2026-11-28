// drawCharString @ 000724c4

int drawCharString(char *param_1,undefined4 param_2,int param_3,int param_4,int param_5)

{
  size_t sVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  sVar1 = strlen(param_1);
  piVar6 = *(int **)(DAT_000725f8 + 0x724de);
  piVar5 = *(int **)(DAT_000725fc + 0x724e0);
  iVar2 = *piVar6;
  iVar3 = *piVar5;
  piVar4 = *(int **)(DAT_00072600 + 0x724e6);
  if (iVar2 + iVar3 < (int)sVar1) {
    local_38 = 0;
    if (iVar3 < (int)sVar1) {
      local_38 = 2 - (uint)(0x18 < (byte)(param_1[iVar3] + 0x50U));
      *piVar5 = iVar3 + local_38;
    }
    if ((param_1[*piVar5 + iVar2] == '|') ||
       (iVar2 = getSubImageStringLength(param_1), param_4 < iVar2)) {
      *piVar6 = *piVar6 + (*piVar5 - local_38);
      *piVar5 = 0;
      *piVar4 = *piVar4 + 1;
    }
  }
  drawChars(param_1,*piVar6,*piVar5,param_2,param_3 + param_5 * *piVar4);
  local_38 = 0;
  local_2c = 0;
  local_30 = param_3;
  while( true ) {
    if (*piVar4 <= local_2c) break;
    local_34 = 0;
    while( true ) {
      iVar2 = local_38 + local_34;
      local_34 = local_34 + (2 - (uint)(0x18 < (byte)(param_1[iVar2] + 0x50U)));
      if ((param_1[local_34 + local_38] == '|') ||
         (iVar3 = getSubImageStringLength(param_1,local_38,local_34), param_4 < iVar3)) break;
      drawChars(param_1,local_38,local_34,param_2,local_30);
    }
    local_2c = local_2c + 1;
    local_30 = local_30 + param_5;
    local_38 = iVar2;
  }
  GRP_SetAlpha(0xff);
  iVar2 = 1;
  if ((int)sVar1 <= *piVar6 + *piVar5) {
    iVar2 = 3 - (uint)(**(char **)(DAT_00072604 + 0x725d8) == '\x01');
  }
  return iVar2;
}

