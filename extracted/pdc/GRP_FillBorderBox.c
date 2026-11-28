// GRP_FillBorderBox @ 000794ea

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00079540) */
/* WARNING: Removing unreachable block (ram,0x00079540) */

void GRP_FillBorderBox(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,
                      undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [2];
  
  local_20 = 0;
  local_1c[0] = 0;
  local_30 = param_4;
  local_2c = param_3;
  local_28 = param_2;
  local_24 = param_1;
  GRP_SetAlign(&local_24,&local_28,param_3,param_4,param_7);
  iVar3 = GRP_ResetDrawPos(local_24,local_28,&local_2c,&local_30,&local_20,local_1c);
  iVar2 = local_2c;
  iVar1 = local_30;
  if (iVar3 != 0) {
    iVar3 = local_24 + local_20;
    iVar4 = local_28 + local_1c[0];
    switch(param_8) {
    case 0:
      GRP_SetColor(param_5);
      GL_FillRect(iVar3 + 1,iVar4 + 1,iVar2 + -2,iVar1 + -2);
      GRP_SetColor(param_6);
      GL_DrawRect(iVar3,iVar4,iVar2,iVar1);
      break;
    case 1:
      GRP_SetColor(param_5);
      GL_FillRect(iVar3 + 1,iVar4 + 1,iVar2 + -2,iVar1 + -2);
      GRP_SetColor(param_6);
      FUN_00078f50(iVar3,iVar4,iVar2,iVar1);
      break;
    case 2:
      GRP_SetColor(param_5);
      FUN_00078f9e(iVar3 + 1,iVar4 + 1,iVar2 + -2,iVar1 + -2);
      GRP_SetColor(param_6);
      FUN_00078fd6(iVar3,iVar4,iVar2,iVar1);
      break;
    case 3:
      GRP_SetColor(param_5);
      FUN_0007906c(iVar3 + 1,iVar4 + 1,iVar2 + -2,iVar1 + -2);
      GRP_SetColor(param_6);
      FUN_000790c8(iVar3,iVar4,iVar2,iVar1);
    }
  }
  GRP_SetAlpha(0xff);
  return;
}

