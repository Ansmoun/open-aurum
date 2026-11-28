// GRP_DrawBox @ 00079468

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000794ba) */
/* WARNING: Removing unreachable block (ram,0x000794ba) */

void GRP_DrawBox(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                undefined4 param_6)

{
  int iVar1;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14 [2];
  
  local_18 = 0;
  local_14[0] = 0;
  local_28 = param_4;
  local_24 = param_3;
  local_20 = param_2;
  local_1c = param_1;
  GRP_SetAlign(&local_1c,&local_20,param_3,param_4,param_5);
  iVar1 = GRP_ResetDrawPos(local_1c,local_20,&local_24,&local_28,&local_18,local_14);
  if (iVar1 != 0) {
    iVar1 = local_1c + local_18;
    switch(param_6) {
    case 0:
      GL_DrawRect(iVar1);
      break;
    case 1:
      FUN_00078f50(iVar1);
      break;
    case 2:
      FUN_00078fd6(iVar1);
      break;
    case 3:
      FUN_000790c8(iVar1,local_20 + local_14[0],local_24,local_28);
    }
  }
  GRP_SetAlpha(0xff);
  return;
}

