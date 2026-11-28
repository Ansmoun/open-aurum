// setAllUnitPosition @ 000574a0

void setAllUnitPosition(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  char cVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int local_24;
  
  piVar4 = *(int **)(DAT_000575d0 + 0x574ac);
  local_24 = 0;
  iVar6 = *(int *)(DAT_000575d4 + 0x574b6);
  piVar5 = piVar4 + 0x50;
  while( true ) {
    if (*(char *)(iVar6 + 2) <= local_24) break;
    uVar1 = cPtO((int)*(short *)(*piVar5 + 0x92));
    uVar2 = cPtO((int)*(short *)(*piVar5 + 0x94));
    setUnitMapObjPosition(param_1,uVar1,uVar2,(int)*(char *)*piVar5,1);
    local_24 = local_24 + 1;
    piVar5 = piVar5 + 1;
  }
  iVar7 = 0;
  piVar5 = piVar4 + 0x28;
  while( true ) {
    if (*(char *)(iVar6 + 1) <= iVar7) break;
    iVar7 = iVar7 + 1;
    uVar1 = cPtO((int)*(short *)(*piVar5 + 0x92));
    uVar2 = cPtO((int)*(short *)(*piVar5 + 0x94));
    setUnitMapObjPosition(param_1,uVar1,uVar2,(int)*(char *)*piVar5,1);
    piVar5 = piVar5 + 1;
  }
  checkGatePos(*piVar4);
  if (*(short *)((char *)*piVar4 + 0x92) < 0) {
    cVar3 = *(char *)*piVar4;
    iVar6 = (int)*(char *)(param_1 + DAT_000575d8) >> 1;
    iVar7 = (int)*(char *)(param_1 + DAT_000575dc) >> 1;
  }
  else {
    iVar6 = cPtO();
    iVar7 = cPtO((int)*(short *)(*piVar4 + 0x94));
    cVar3 = *(char *)*piVar4;
  }
  dropUnit(param_1,iVar6,iVar7,(int)cVar3,1);
  uVar1 = cPtO((int)*(short *)(*piVar4 + 0x92));
  uVar2 = cPtO((int)*(short *)(*piVar4 + 0x94));
  putEvent(param_1,2,0,uVar1,uVar2);
  return;
}

