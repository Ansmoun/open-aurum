// moveMapP @ 0006a12c

bool moveMapP(char *param_1,undefined4 param_2,short param_3,short param_4,undefined1 param_5)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  short *psVar7;
  short *psVar8;
  
  psVar8 = (short *)(param_1 + 0x92);
  iVar2 = cPtO((int)*psVar8);
  psVar7 = (short *)(param_1 + 0x94);
  iVar3 = cPtO((int)*psVar7);
  uVar6 = *(undefined4 *)(DAT_0006a1bc + 0x6a160);
  removeUnitPosition(uVar6,iVar2,iVar3,(int)*param_1);
  sVar1 = *psVar8;
  *psVar8 = param_3 + sVar1;
  *psVar7 = param_4 + *psVar7;
  iVar4 = cPtO((int)(short)(param_3 + sVar1));
  iVar5 = cPtO((int)*psVar7);
  setUnitMapObjPosition(uVar6,iVar4,iVar5,(int)*param_1,param_5);
  return iVar3 != iVar5 || iVar2 != iVar4;
}

