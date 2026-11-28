// drawBossSkillLaser @ 00077568

void drawBossSkillLaser(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  uVar2 = DAT_00077624;
  uVar1 = DAT_00077620;
  iVar6 = *(int *)(param_1 + 0x1c);
  iVar4 = *(int *)(param_1 + 0xc);
  iVar3 = **(int **)(DAT_00077618 + 0x77576);
  if (iVar4 < iVar6) {
    iVar5 = **(int **)(DAT_0007761c + 0x7758e);
    iVar4 = iVar4 - iVar3;
    iVar8 = *(int *)(param_1 + 0x10) - iVar5;
    iVar5 = (*(int *)(param_1 + 0x20) - iVar5) + -0x7d;
    drawLaser(param_2,iVar4,iVar8,(iVar6 - iVar3) + -10,iVar5,DAT_00077620,DAT_00077624);
    iVar7 = (iVar6 - iVar3) + 10;
  }
  else {
    iVar5 = **(int **)(DAT_0007761c + 0x7758e);
    iVar7 = iVar4 - iVar3;
    iVar8 = (*(int *)(param_1 + 0x20) - iVar5) + -0x7d;
    iVar5 = *(int *)(param_1 + 0x10) - iVar5;
    drawLaser(param_2,(iVar6 - iVar3) + -10,iVar8,iVar7,iVar5,DAT_00077620,DAT_00077624);
    iVar4 = (iVar6 - iVar3) + 10;
  }
  drawLaser(param_2,iVar4,iVar8,iVar7,iVar5,uVar1,uVar2);
  return;
}

