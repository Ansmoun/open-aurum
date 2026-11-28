// drawUnitImg @ 00070730

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007075e) */
/* WARNING: Removing unreachable block (ram,0x0007075e) */

void drawUnitImg(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  if (param_1 == 0) {
    return;
  }
  uVar1 = MC_grpGetImageProperty(param_1,0);
  uVar2 = MC_grpGetImageProperty(param_1,1);
  switch(param_4) {
  case 1:
    param_5 = 10;
    goto LAB_00070792;
  case 2:
    GRP_SetColor(DAT_00070848);
    GRP_SetScale(10);
    uVar1 = 1;
    goto LAB_0007078a;
  case 3:
    GRP_SetAlpha(param_5);
    GRP_DrawImage(param_1,param_2,param_3,0,0);
    return;
  case 4:
    GRP_SetColor(param_5);
    uVar3 = 1;
    break;
  case 5:
    GRP_SetColor(param_5);
    uVar3 = 4;
    break;
  case 6:
    GRP_SetColor(param_5);
    uVar3 = 5;
    break;
  case 7:
    uVar3 = 2;
    break;
  case 8:
    uVar3 = 3;
    break;
  case 9:
LAB_00070792:
    GRP_SetScale(param_5);
    uVar1 = 0;
LAB_0007078a:
    GRP_DrawImageEX(param_1,param_2,param_3,0,uVar1,0);
    return;
  case 10:
    GRP_SetAlpha(param_5);
    uVar3 = 7;
    break;
  default:
    GRP_DrawSubImage(param_2,param_3,uVar1,uVar2,param_1,0,0,0,0);
    return;
  }
  GRP_DrawSubImageEX(param_2,param_3,uVar1,uVar2,param_1,0,0,0,uVar3,0);
  return;
}

