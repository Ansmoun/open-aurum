// moveBoss2Target @ 0006cc30

undefined8 moveBoss2Target(char *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  
  pcVar5 = param_1;
  moveFieldUnitToTarget(param_1,1);
  uVar4 = 1;
  if ((*(short *)(param_1 + 0xa0) == 2) &&
     ((*(short *)(param_1 + 0x92) != *(short *)(param_1 + 0xa2) ||
      (*(short *)(param_1 + 0xa4) != *(short *)(param_1 + 0x94))))) {
    uVar4 = 1;
    if ((*(short *)(param_1 + 0xac) < 0x46) && (uVar4 = 0, 0x1d < *(short *)(param_1 + 0xac))) {
      uVar1 = cPtO();
      uVar2 = cPtO((int)*(short *)(param_1 + 0xa4));
      pcVar5 = (char *)0x0;
      iVar3 = checkPositionMoveBoss
                        (*(undefined4 *)(DAT_0006ccb0 + 0x6cca0),uVar1,uVar2,(int)*param_1,0,param_2
                        );
      uVar4 = (uint)(iVar3 == 0);
    }
  }
  return CONCAT44(pcVar5,uVar4);
}

