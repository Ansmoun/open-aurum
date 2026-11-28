// drawBossMardukBeam @ 000776bc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000776e2) */
/* WARNING: Removing unreachable block (ram,0x000776e2) */

void drawBossMardukBeam(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  iVar1 = *(int *)(param_1 + 0xc) - **(int **)(DAT_00077764 + 0x776c8);
  iVar4 = *(int *)(param_1 + 0x10) - **(int **)(DAT_00077768 + 0x776da);
  switch(*(undefined4 *)(param_1 + 0x24)) {
  case 0:
    iVar4 = iVar4 + 0xf;
    uVar6 = 0xff;
    iVar2 = 0x60;
    uVar7 = 0x52;
    break;
  case 1:
    iVar4 = iVar4 + 6;
    uVar6 = 0xff;
    iVar2 = 6;
    uVar7 = 0x12;
    break;
  case 2:
    uVar6 = 0xff;
    goto LAB_00077708;
  case 3:
    uVar6 = 0x7d;
LAB_00077708:
    iVar4 = iVar4 + 0x25;
    iVar2 = 0x5a;
    uVar7 = 0xca;
    break;
  default:
    uVar6 = 0;
    iVar2 = 0;
    uVar7 = 0;
  }
  GRP_SetAlpha(uVar6);
  GRP_DrawImage(param_2,iVar1,iVar4,7,1);
  iVar5 = iVar4 - iVar2;
  for (iVar3 = 0; iVar5 = iVar5 + -1, iVar3 < iVar4 - iVar2; iVar3 = iVar3 + 1) {
    GRP_SetAlpha(uVar6);
    GRP_DrawSubImage(iVar1,iVar5,uVar7,1,param_2,0,0,1,1);
  }
  return;
}

