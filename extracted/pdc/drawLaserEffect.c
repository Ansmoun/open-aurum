// drawLaserEffect @ 000773dc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000773f8) */
/* WARNING: Removing unreachable block (ram,0x000773f8) */

void drawLaserEffect(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  uVar1 = DAT_00077560;
  iVar3 = DAT_00077558 + 0x773e8;
  puVar6 = *(undefined4 **)(iVar3 + DAT_0007755c);
  switch(param_2) {
  case 0:
    drawLaser(param_1,0,0x3c,0x32,0,DAT_00077560,0xff0000);
    uVar8 = *puVar6;
    uVar9 = 0xff0000;
    uVar2 = 0;
    uVar4 = 0x1e;
    uVar5 = 0x69;
    goto LAB_0007754e;
  case 1:
    drawLaser(param_1,0,0x3c,0x32,0,DAT_00077560,0xff0000);
    drawLaser(param_1,0,0x1e,0x69,*puVar6,uVar1,0xff0000);
    drawLaser(param_1,0,0x10e,**(undefined4 **)(iVar3 + DAT_00077564),0xdc,uVar1,0xff0000);
    uVar4 = *puVar6;
    uVar8 = 0;
    uVar9 = 0xff0000;
    uVar2 = 0x5a;
    uVar5 = 0xa0;
    goto LAB_0007754e;
  case 2:
  case 3:
    drawLaser(param_1,0,0x3c,0x32,0,DAT_00077560,0xff0000);
    drawLaser(param_1,0,0x1e,0x69,*puVar6,uVar1,0xff0000);
    puVar7 = *(undefined4 **)(iVar3 + DAT_00077564);
    drawLaser(param_1,0,0x10e,*puVar7,0xdc,uVar1,0xff0000);
    drawLaser(param_1,0x5a,*puVar6,0xa0,0,uVar1,0xff0000);
    uVar5 = *puVar7;
    uVar9 = 0xff0000;
    break;
  default:
    drawLaser(param_1,0,0x3c,0x32,0,DAT_00077560,DAT_00077560);
    drawLaser(param_1,0,0x1e,0x69,*puVar6,uVar1,uVar1);
    puVar7 = *(undefined4 **)(iVar3 + DAT_00077564);
    drawLaser(param_1,0,0x10e,*puVar7,0xdc,uVar1,uVar1);
    drawLaser(param_1,0x5a,*puVar6,0xa0,0,uVar1,uVar1);
    uVar5 = *puVar7;
    uVar9 = uVar1;
  }
  uVar8 = 0x122;
  uVar2 = 0;
  uVar4 = 0x6e;
LAB_0007754e:
  drawLaser(param_1,uVar2,uVar4,uVar5,uVar8,uVar1,uVar9);
  return;
}

