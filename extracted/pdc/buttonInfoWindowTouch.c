// buttonInfoWindowTouch @ 0003d978

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003da54) */
/* WARNING: Removing unreachable block (ram,0x0003da54) */

void buttonInfoWindowTouch(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 local_44;
  int local_40;
  int local_38 [4];
  int local_28 [5];
  
  memset(local_38,0,0x10);
  memset(local_28,0,0x10);
  iVar1 = getItemInfoTotalLine();
  iVar2 = getDrawItemInfoStartY();
  puVar3 = (undefined4 *)getTouchEvent();
  if (puVar3[5] == 1) {
    *(int *)(DAT_0003db24 + 0x3d9b2) = iVar2;
  }
  iVar4 = readyTouchPress();
  if (iVar4 != 0) {
    return;
  }
  iVar5 = **(int **)(DAT_0003db28 + 0x3d9c6) + -100;
  iVar4 = closePointToRect(*puVar3,puVar3[1],iVar5,param_2 + 0x3e,200,0x3c);
  if (iVar4 != 0) {
    if (iVar1 < 7) {
      return;
    }
    iVar1 = iVar2 + 0x14;
    if (0x3e < iVar2 + 0x14) {
      iVar1 = 0x3e;
    }
LAB_0003da28:
    setDrawItemInfoStartY(iVar1);
    return;
  }
  iVar4 = closePointToRect(*puVar3,puVar3[1],iVar5,param_2 + 0x7a,200,0x3c);
  if (iVar4 != 0) {
    if (iVar1 < 7) {
      return;
    }
    iVar1 = iVar1 * -0x14 + 0xb6;
    if (iVar1 < iVar2 + -0x14) {
      iVar1 = iVar2 + -0x14;
    }
    goto LAB_0003da28;
  }
  iVar1 = getActionPopupType();
  if (iVar1 < 0) {
    return;
  }
  iVar1 = (int)*(char *)(iVar1 * 4 + *(int *)(DAT_0003db2c + 0x3da3e));
  if (iVar1 < 1) {
    return;
  }
  switch(iVar1) {
  case 1:
    local_38[0] = param_1 + 0x5a;
    local_28[0] = param_2 + 0xb4;
    uVar6 = 0x2c;
    local_44 = 100;
    goto LAB_0003dac6;
  case 2:
    local_38[0] = param_1 + 0x32;
    local_28[0] = param_2 + 0xbe;
    local_38[1] = param_1 + 0x96;
    local_28[1] = param_2 + 0xbe;
    break;
  case 3:
    local_38[0] = param_1 + 0x11;
    local_28[0] = param_2 + 0xbe;
    local_38[1] = param_1 + 100;
    local_28[1] = local_28[0];
    local_38[2] = param_1 + 0xb7;
    local_28[2] = local_28[0];
  default:
    uVar6 = 0x18;
    local_44 = 0x50;
    goto LAB_0003dac6;
  case 4:
    local_38[0] = param_1 + 0x32;
    local_38[2] = param_1 + 0x32;
    local_28[0] = param_2 + 0xa1;
    local_38[1] = param_1 + 0x96;
    local_28[1] = param_2 + 0xa1;
    local_28[2] = param_2 + 0xbe;
    local_38[3] = param_1 + 0x96;
    local_28[3] = param_2 + 0xbe;
  }
  uVar6 = 0x18;
  local_44 = 0x50;
  local_28[0] = local_28[1];
LAB_0003dac6:
  local_40 = 0;
  do {
    iVar2 = closePointToRect(*puVar3,puVar3[1],local_38[local_40],local_28[local_40],local_44,uVar6)
    ;
    if (iVar2 != 0) {
      setButtonInfoIndex(local_40);
      iVar1 = 5;
      goto LAB_0003db1a;
    }
    local_40 = local_40 + 1;
  } while (local_40 < iVar1);
  iVar1 = closePointToRect(*puVar3,puVar3[1],param_1 + 0xe6,param_2,0x32,0x32);
  if (iVar1 != 0) {
    iVar1 = 0x10;
LAB_0003db1a:
    pressTouchKeyEvent(-iVar1);
  }
  return;
}

