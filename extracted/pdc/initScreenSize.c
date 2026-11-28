// initScreenSize @ 0002b1f4

void initScreenSize(int param_1,int param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  undefined4 *puVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  
  iVar10 = DAT_0002b2c8 + 0x2b202;
  **(int **)(iVar10 + DAT_0002b2cc) = param_1;
  iVar5 = DAT_0002b2d4;
  piVar2 = *(int **)(iVar10 + DAT_0002b2d0);
  *piVar2 = param_1;
  iVar1 = DAT_0002b2d8;
  piVar6 = *(int **)(iVar10 + iVar5);
  *piVar6 = param_2;
  piVar7 = *(int **)(iVar10 + iVar1);
  *piVar7 = param_2;
  piVar11 = *(int **)(iVar10 + DAT_0002b2dc);
  piVar9 = *(int **)(iVar10 + DAT_0002b2e0);
  if (param_3 == 0) {
    uVar3 = __floatsisf(param_1);
    uVar4 = __floatsisf(param_2);
    uVar3 = __divsf3(uVar3,uVar4);
    iVar5 = __aeabi_fcmpgt(uVar3,0x3fc00000);
    if (iVar5 == 0) {
      *piVar11 = 0x1e0;
      iVar5 = __divsi3(param_2 * 0x1e0,param_1);
      *piVar9 = iVar5;
    }
    else {
      iVar5 = __divsi3(param_1 * 0x140,param_2);
      *piVar11 = iVar5;
      *piVar9 = 0x140;
    }
    iVar5 = *piVar11;
    if ((param_1 != iVar5) || (*piVar6 != *piVar9)) {
      **(undefined4 **)(iVar10 + DAT_0002b2e4) = 1;
      *piVar2 = iVar5;
      *piVar7 = *piVar9;
    }
  }
  else {
    puVar8 = *(undefined4 **)(iVar10 + DAT_0002b2e4);
    *piVar11 = param_1;
    *piVar9 = param_2;
    *puVar8 = 0;
  }
  **(int **)(iVar10 + DAT_0002b2e8) = *piVar2 >> 1;
  **(int **)(iVar10 + DAT_0002b2ec) = *piVar7 >> 1;
  return;
}

