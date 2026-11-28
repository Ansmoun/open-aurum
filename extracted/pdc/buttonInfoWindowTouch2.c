// buttonInfoWindowTouch2 @ 00045924

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000459fc) */
/* WARNING: Removing unreachable block (ram,0x000459fc) */

void buttonInfoWindowTouch2(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int local_38 [4];
  int local_28 [5];
  
  memset(local_38,0,0x10);
  memset(local_28,0,0x10);
  iVar1 = getItemInfoTotalLine();
  iVar2 = getDrawItemInfoStartY2();
  puVar3 = (undefined4 *)getTouchEvent();
  if (puVar3[5] == 1) {
    *(int *)(DAT_00045aa4 + 0x4596a) = iVar2;
  }
  iVar4 = readyTouchPress();
  if (iVar4 != 0) {
    return;
  }
  iVar6 = **(int **)(DAT_00045aa8 + 0x45972) + 10;
  iVar4 = closePointToRect(*puVar3,puVar3[1],iVar6,param_2 + 0x3e,200,0x3c);
  if (iVar4 == 0) {
    iVar4 = closePointToRect(*puVar3,puVar3[1],iVar6,param_2 + 0x7a,200,0x3c);
    if (iVar4 == 0) {
      iVar1 = getActionPopupType();
      if (iVar1 < 0) {
        return;
      }
      iVar2 = *(int *)(DAT_00045aac + 0x459ea);
      iVar4 = (int)*(char *)(iVar1 * 4 + iVar2);
      if (iVar4 < 1) {
        return;
      }
      switch(iVar4) {
      case 1:
        local_38[0] = param_1 + 0x46;
        local_28[0] = param_2 + 0xdc;
        break;
      case 2:
        local_38[0] = param_1 + 10;
        local_28[0] = param_2 + 0xdc;
        local_38[1] = param_1 + 0x82;
        local_28[1] = param_2 + 0xdc;
        break;
      case 3:
        local_38[0] = param_1 + 10;
        local_28[0] = param_2 + 0xb5;
        local_38[1] = param_1 + 0x82;
        local_28[1] = param_2 + 0xb5;
        local_38[2] = param_1 + 10;
        local_28[2] = param_2 + 0xe6;
        break;
      case 4:
        local_38[0] = param_1 + 10;
        local_28[0] = param_2 + 0xb5;
        local_38[1] = param_1 + 0x82;
        local_28[1] = param_2 + 0xb5;
        local_38[2] = param_1 + 10;
        local_28[2] = param_2 + 0xe6;
        local_38[3] = param_1 + 0x82;
        local_28[3] = param_2 + 0xe6;
      }
      piVar7 = local_38;
      iVar6 = 0;
      do {
        iVar5 = *piVar7;
        piVar7 = piVar7 + 1;
        iVar5 = closePointToRect(*puVar3,puVar3[1],iVar5,local_28[iVar6],100,0x2c);
        if (iVar5 != 0) {
          setButtonInfoIndex(iVar6);
          iVar4 = getButtonInfoIndex();
          handlePressButton((int)*(char *)(iVar2 + iVar1 * 4 + iVar4 + 1));
          return;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < iVar4);
      return;
    }
    if (iVar1 < 7) {
      return;
    }
    iVar1 = iVar1 * -0x14 + 0xb6;
    if (iVar1 < iVar2 + -0x14) {
      iVar1 = iVar2 + -0x14;
    }
  }
  else {
    if (iVar1 < 7) {
      return;
    }
    iVar1 = iVar2 + 0x14;
    if (0x3e < iVar2 + 0x14) {
      iVar1 = 0x3e;
    }
  }
  setDrawItemInfoStartY2(iVar1);
  return;
}

