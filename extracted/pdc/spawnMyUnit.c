// spawnMyUnit @ 0006b898

void spawnMyUnit(void)

{
  short sVar1;
  char cVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  int iVar6;
  char *pcVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  char cVar10;
  int *piVar11;
  short *psVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  char *pcVar19;
  int local_3c;
  
  iVar18 = DAT_0006ba74 + 0x6b8a4;
  pcVar19 = *(char **)(iVar18 + DAT_0006ba78);
  piVar11 = *(int **)(iVar18 + DAT_0006ba7c);
  iVar17 = *piVar11;
  iVar6 = (int)*pcVar19;
  if ((-1 < iVar6) && (psVar12 = *(short **)(iVar18 + DAT_0006ba80), *psVar12 < 1)) {
    sVar1 = *(short *)(*(int *)(iVar18 + DAT_0006ba84) + iVar6 * 10 + 2);
    iVar6 = getBladeDataValue(iVar6,8);
    cVar2 = getBladeDataValue((int)*pcVar19,1);
    sVar4 = getBladeDataValue((int)*pcVar19,9);
    if (iVar6 <= *(int *)(iVar17 + 0x24)) {
      uVar15 = (uint)**(byte **)(iVar18 + DAT_0006ba88);
      local_3c = 0;
      iVar13 = (int)((uVar15 - 1) * 0x1000000) >> 0x18;
      while (uVar16 = uVar15 - 1, uVar15 = uVar16 & 0xff, 0 < (int)(uVar16 * 0x1000000)) {
        iVar14 = *(int *)((int)piVar11 + local_3c + iVar13 * 4);
        setDamagePrint(8,(int)*(short *)(iVar14 + 0x92),
                       (int)((*(ushort *)(iVar14 + 0x94) + 0x28) * 0x10000) >> 0x10,8);
        deleteUnit(0,(int)**(char **)((int)piVar11 + local_3c + iVar13 * 4));
        local_3c = local_3c + -4;
      }
      *(int *)(iVar17 + 0x24) = *(int *)(iVar17 + 0x24) - iVar6;
      for (cVar10 = '\0'; cVar10 < cVar2; cVar10 = cVar10 + '\x01') {
        pcVar7 = (char *)addNewUnit((int)sVar1,0);
        if (pcVar7 != (char *)0x0) {
          resetOurUnitStat(pcVar7,(int)sVar4);
          uVar8 = cPtO((int)*(short *)(iVar17 + 0x92));
          uVar9 = cPtO((int)*(short *)(iVar17 + 0x94));
          dropUnit(*(undefined4 *)(iVar18 + DAT_0006ba8c),uVar8,uVar9,(int)*pcVar7,0);
          setUnitStatus(pcVar7,0);
          createParticleObject((int)*(short *)(pcVar7 + 0x92),(int)*(short *)(pcVar7 + 0x94),1,0,0);
          uVar8 = getBladeDataValue((int)*pcVar19,5);
          *(undefined4 *)(pcVar7 + 0x20) = uVar8;
          *(undefined4 *)(pcVar7 + 0x1c) = uVar8;
          uVar8 = getBladeDataValue((int)*pcVar19,3);
          *(undefined4 *)(pcVar7 + 0x40) = uVar8;
          *(undefined4 *)(pcVar7 + 0x38) = uVar8;
          cVar3 = getBladeDataValue((int)*pcVar19,7);
          pcVar7[0x83] = cVar3;
          uVar5 = getBladeDataValue((int)*pcVar19,4);
          *(undefined2 *)(pcVar7 + 0x70) = uVar5;
          iVar6 = getBladeDataValue((int)*pcVar19,6);
          *(int *)(pcVar7 + 0x18) = iVar6;
          *(int *)(pcVar7 + 0x14) = iVar6 * iVar6;
          uVar5 = getBladeDataValue((int)*pcVar19,0);
          *(undefined2 *)(pcVar7 + 0x1d8) = uVar5;
          *(undefined2 *)(pcVar7 + 0x1da) = uVar5;
        }
      }
      **(undefined2 **)(iVar18 + DAT_0006ba90) = 300;
      *psVar12 = 300;
    }
  }
  return;
}

