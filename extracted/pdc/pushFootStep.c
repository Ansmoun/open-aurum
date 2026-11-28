// pushFootStep @ 0003507c

void pushFootStep(void)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  short sVar9;
  short *psVar10;
  int local_24;
  
  pcVar8 = (char *)**(undefined4 **)(DAT_0003515c + 0x35088);
  local_24 = getRotateDirection((int)pcVar8[0x97],4);
  if (pcVar8[0x96] == '\x02') {
    sVar9 = 0x12;
    if (0x7f < **(byte **)(DAT_00035160 + 0x350aa)) {
      local_24 = getRotateDirection(local_24,4);
      sVar9 = 0x24;
    }
    setUnitStatus(pcVar8,0);
  }
  else {
    sVar9 = 0x12;
    if (pcVar8[0x96] == '\v') {
      setUnitStatus(pcVar8,0);
      sVar9 = 0x24;
    }
  }
  psVar4 = (short *)(pcVar8 + 0x92);
  uVar2 = cPtO((int)*psVar4);
  psVar10 = (short *)(pcVar8 + 0x94);
  uVar3 = cPtO((int)*psVar10);
  uVar7 = *(undefined4 *)(DAT_00035164 + 0x350fa);
  removeUnitPosition(uVar7,uVar2,uVar3,(int)*pcVar8);
  iVar5 = (local_24 << 0x18) >> 0x17;
  iVar6 = *(int *)(DAT_00035168 + 0x35114);
  sVar1 = sVar9 * *(char *)(iVar5 + iVar6) + *psVar4;
  *psVar4 = sVar1;
  *psVar10 = *(char *)(iVar6 + iVar5 + 1) * sVar9 + *psVar10;
  uVar2 = cPtO((int)sVar1);
  uVar3 = cPtO((int)*psVar10);
  setUnitMapObjPosition(uVar7,uVar2,uVar3,(int)*pcVar8,1);
  return;
}

