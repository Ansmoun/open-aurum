// drawSmokeAnimation @ 00055fa8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00055fda) */
/* WARNING: Removing unreachable block (ram,0x00055fda) */

void drawSmokeAnimation(int param_1,int param_2)

{
  uint uVar1;
  int extraout_r1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  __aeabi_idivmod(**(int **)(DAT_00056088 + 0x55fb4) + **(int **)(DAT_0005608c + 0x55fb6),0x18);
  uVar1 = (int)(((uint)(extraout_r1 >> 0x1f) >> 0x1e) + extraout_r1) >> 2;
  if (4 < uVar1) {
    return;
  }
  iVar3 = *(int *)(DAT_00056090 + 0x55fda);
  switch(uVar1) {
  case 0:
    uVar2 = *(undefined4 *)(iVar3 + 0xd0);
    uVar4 = 0;
    break;
  case 1:
    uVar2 = *(undefined4 *)(iVar3 + 0xd0);
    param_2 = param_2 + -0xf;
    uVar4 = 0x3e;
    break;
  case 2:
    uVar2 = *(undefined4 *)(iVar3 + 0xd0);
    param_2 = param_2 + -0x1e;
    uVar4 = 0x7c;
    break;
  case 3:
    GRP_SetAlpha(0x96);
    param_1 = param_1 + -5;
    param_2 = param_2 + -0x28;
    goto LAB_00056062;
  case 4:
    GRP_SetAlpha(100);
    param_1 = param_1 + -10;
    param_2 = param_2 + -0x32;
LAB_00056062:
    uVar2 = *(undefined4 *)(iVar3 + 0xd0);
    uVar4 = 0x7c;
  }
  GRP_DrawSubImageEX(param_1,param_2,0x3e,0x34,uVar2,uVar4,0,4,7,1);
  return;
}

