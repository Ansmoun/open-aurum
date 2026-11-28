// setBladeSkillEffect @ 00068518

undefined8 setBladeSkillEffect(int param_1,undefined4 param_2,undefined4 param_3)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  short *psVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar9 = DAT_000685fc + 0x68524;
  iVar10 = *(int *)(iVar9 + DAT_00068600);
  cVar5 = -1;
  cVar7 = '\0';
  psVar6 = (short *)(iVar10 + 2);
  do {
    if (*psVar6 == *(short *)(param_1 + 2)) {
      cVar5 = cVar7;
    }
    cVar7 = cVar7 + '\x01';
    psVar6 = psVar6 + 5;
  } while (cVar7 != '\x06');
  if (cVar5 != -1) {
    sVar1 = *(short *)(iVar10 + cVar5 * 10 + 8);
    iVar3 = getBladeSkillValue();
    if (sVar1 == 2) {
      iVar8 = **(int **)(iVar9 + DAT_00068604);
      iVar9 = iVar3 + *(int *)(iVar8 + 0x24);
      *(int *)(iVar8 + 0x24) = iVar9;
      if (*(int *)(iVar8 + 0x28) < iVar9) {
        *(int *)(iVar8 + 0x24) = *(int *)(iVar8 + 0x28);
      }
      sVar1 = *(short *)(iVar8 + 0x92);
      uVar2 = *(ushort *)(iVar8 + 0x94);
      uVar4 = 0xe;
    }
    else {
      if (sVar1 != 5) {
        if (((sVar1 == 1) && (iVar9 = isBoss(param_2), iVar9 == 0)) &&
           (iVar9 = getEnemyType(param_2), iVar9 == 0)) {
          iVar9 = decideRunByRandomRate(iVar3);
          if (iVar9 == 0) {
            setUnitStatus(param_2,5);
          }
          else {
            setBaseWeaponEffect(param_2,0x22);
          }
        }
        goto LAB_000685fa;
      }
      iVar8 = **(int **)(iVar9 + DAT_00068604);
      iVar9 = iVar3 + *(int *)(iVar8 + 0x1c);
      *(int *)(iVar8 + 0x1c) = iVar9;
      if (*(int *)(iVar8 + 0x20) < iVar9) {
        *(int *)(iVar8 + 0x1c) = *(int *)(iVar8 + 0x20);
      }
      sVar1 = *(short *)(iVar8 + 0x92);
      uVar2 = *(ushort *)(iVar8 + 0x94);
      uVar4 = 0xf;
    }
    setDamagePrint(uVar4,(int)sVar1,(int)((uVar2 - 0xf) * 0x10000) >> 0x10,iVar3,param_1,iVar10,
                   param_3);
  }
LAB_000685fa:
  return CONCAT44(iVar10,param_1);
}

