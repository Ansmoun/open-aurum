// GRP_FillBox @ 00079370

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000793c2) */
/* WARNING: Removing unreachable block (ram,0x000793c2) */

void GRP_FillBox(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,
                undefined4 param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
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
  GRP_SetAlign(&local_24,&local_28,param_3,param_4,param_5);
  iVar2 = GRP_ResetDrawPos(local_24,local_28,&local_2c,&local_30,&local_20,local_1c);
  iVar1 = local_2c;
  iVar4 = local_30;
  if (iVar2 == 0) goto switchD_000793c2_default;
  iVar2 = local_24 + local_20;
  iVar5 = local_28 + local_1c[0];
  switch(param_6) {
  case 0:
    iVar3 = local_2c;
    goto LAB_0007945a;
  case 1:
    FUN_00078f9e(iVar2,iVar5,local_2c,local_30);
    break;
  case 2:
    FUN_0007906c(iVar2,iVar5,local_2c,local_30);
    break;
  case 3:
    iVar3 = local_2c + -6;
    GL_FillRect(iVar2 + 3,iVar5,iVar3,1);
    GL_FillRect(iVar2 + 2,iVar5 + 1,iVar1 + -4,1);
    GL_FillRect(iVar2 + 1,iVar5 + 2,iVar1 + -2,1);
    iVar6 = iVar5 + iVar4;
    GL_FillRect(iVar2,iVar5 + 3,iVar1,iVar4 + -6);
    GL_FillRect(iVar2 + 1,iVar6 + -3,iVar1 + -2,1);
    GL_FillRect(iVar2 + 2,iVar6 + -2,iVar1 + -4,1);
    iVar5 = iVar6 + -1;
    iVar2 = iVar2 + 3;
    iVar4 = 1;
LAB_0007945a:
    GL_FillRect(iVar2,iVar5,iVar3,iVar4);
  }
switchD_000793c2_default:
  GRP_SetAlpha(0xff);
  return;
}

