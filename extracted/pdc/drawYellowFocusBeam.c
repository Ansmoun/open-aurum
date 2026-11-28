// drawYellowFocusBeam @ 00077190

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000771d4) */
/* WARNING: Removing unreachable block (ram,0x000771d4) */

void drawYellowFocusBeam(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  iVar2 = *(char *)(param_1 + 5) * 2;
  iVar1 = (*(char *)(iVar2 + *(int *)(DAT_00077254 + 0x771a0)) * 0x3c + *(int *)(param_1 + 0xc)) -
          **(int **)(DAT_00077258 + 0x771b4);
  iVar2 = (*(char *)(*(int *)(DAT_00077254 + 0x771a0) + iVar2 + 1) * 0x3c + *(int *)(param_1 + 0x10)
          ) - **(int **)(DAT_0007725c + 0x771cc);
  switch(*(undefined4 *)(param_1 + 0x24)) {
  case 0:
    iVar2 = iVar2 + 0xf;
    uVar6 = 0xff;
    iVar3 = 0x60;
    uVar7 = 0x52;
    break;
  case 1:
    iVar2 = iVar2 + 6;
    uVar6 = 0xff;
    iVar3 = 6;
    uVar7 = 0x12;
    break;
  case 2:
    uVar6 = 0xff;
    goto LAB_000771fa;
  case 3:
    uVar6 = 0x7d;
LAB_000771fa:
    iVar2 = iVar2 + 0x25;
    iVar3 = 0x5a;
    uVar7 = 0xca;
    break;
  default:
    uVar6 = 0;
    iVar3 = 0;
    uVar7 = 0;
  }
  GRP_SetAlpha(uVar6);
  GRP_DrawImage(param_2,iVar1,iVar2,7,1);
  iVar5 = iVar2 - iVar3;
  for (iVar4 = 0; iVar5 = iVar5 + -1, iVar4 < iVar2 - iVar3; iVar4 = iVar4 + 1) {
    GRP_SetAlpha(uVar6);
    GRP_DrawSubImage(iVar1,iVar5,uVar7,1,param_2,0,0,1,1);
  }
  return;
}

