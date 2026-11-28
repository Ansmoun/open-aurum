// drawUnit @ 0006c83c

void drawUnit(int param_1,int param_2,int param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int local_2c;
  
  if ((param_1 != 0) && (-1 < *(short *)(param_1 + 2))) {
    uVar2 = getMiniDirectionOld((int)*(char *)(param_1 + 0x97));
    iVar3 = getSetNameDefineIdx(param_1,uVar2,param_4);
    iVar3 = *(int *)(*(short *)(param_1 + 4) * 4 + *(int *)(DAT_0006ca44 + 0x6c876)) + iVar3 * 0xb;
    iVar9 = (int)*(char *)(iVar3 + 2);
    iVar14 = (int)*(char *)(iVar3 + 3);
    iVar5 = (int)*(char *)(iVar3 + 4);
    iVar10 = (int)*(char *)(iVar3 + 5);
    iVar15 = (int)*(char *)(iVar3 + 6);
    iVar6 = (int)*(char *)(iVar3 + 7);
    iVar11 = (int)*(char *)(iVar3 + 8);
    iVar16 = (int)*(char *)(iVar3 + 9);
    iVar7 = (int)*(char *)(iVar3 + 10);
    iVar12 = (int)*(char *)(iVar3 + 0xb);
    iVar3 = (int)*(char *)(iVar3 + 0xc);
    drawUnitHalo(param_1,param_2,param_3 + -0x28);
    drawShadow(param_1,param_2,param_3);
    iVar4 = isThisPortalUnit(param_1);
    if (iVar4 != 0) {
      *(undefined1 *)(param_1 + 0xc9) = 10;
      *(undefined4 *)(param_1 + 0xcc) = 0xff;
    }
    if ((*(byte *)(param_1 + 0xc9) < 10) && ((1 << *(byte *)(param_1 + 0xc9) & DAT_0006ca48) != 0))
    {
      drawScalingUnit(param_1,param_2,param_3,iVar9,iVar14,iVar5,iVar10,iVar15,iVar6,iVar11,iVar16,
                      iVar7,iVar12,iVar3);
    }
    else {
      if (*(short *)(param_1 + 2) == 0x74) {
        cVar1 = *(char *)(param_1 + 0x96);
        if ((cVar1 == '\x03') || (cVar1 == '\x01')) {
          iVar4 = getRotateDirection((int)*(char *)(param_1 + 0x97),4);
          local_2c = 0xff;
          iVar17 = 0;
          do {
            *(undefined1 *)(param_1 + 0xc9) = 3;
            iVar13 = DAT_0006ca4c;
            *(int *)(param_1 + 0xcc) = local_2c;
            iVar8 = iVar17 * *(char *)(iVar4 * 2 + *(int *)(iVar13 + 0x6c98a)) * 5;
            iVar13 = iVar17 * *(char *)(*(int *)(iVar13 + 0x6c98a) + iVar4 * 2 + 1) * 5;
            iVar17 = iVar17 + 1;
            drawNormalSizeUnit(param_1,param_2 + iVar8,param_3 + iVar13,iVar9,iVar14,iVar5,iVar10,
                               iVar15,iVar6,iVar11,iVar16,iVar7,iVar12,iVar3);
            local_2c = local_2c + -0x32;
          } while (iVar17 != 5);
          *(undefined1 *)(param_1 + 0xc9) = 0;
        }
        else if (cVar1 == '\x0e') {
          *(undefined1 *)(param_1 + 0xc9) = 5;
          *(undefined4 *)(param_1 + 0xcc) = DAT_0006ca50;
        }
      }
      drawNormalSizeUnit(param_1,param_2,param_3,iVar9,iVar14,iVar5,iVar10,iVar15,iVar6,iVar11,
                         iVar16,iVar7,iVar12,iVar3);
    }
    drawUnitEffect(param_1,param_2,param_3,param_4);
  }
  return;
}

