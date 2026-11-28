// handleGameOverUseItem @ 0005aa30

undefined8 handleGameOverUseItem(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar3 = DAT_0005aac8 + 0x5aa3c;
  psVar1 = (short *)searchItemFromInven(0x310);
  if (psVar1 == (short *)0x0) {
    param_2 = 4;
    param_1 = 0xffffffff;
    setPopupInfo(0,0xffffffff,DAT_0005aacc + 0x5aa50,DAT_0005aad0,0xffffffff,4,param_3);
    setPopupNextStepType(0x12);
  }
  else {
    removeItemFromInven((int)*psVar1,1);
    piVar4 = *(int **)(iVar3 + DAT_0005aad4);
    iVar2 = *piVar4;
    *(undefined4 *)(iVar2 + 0x1c) = *(undefined4 *)(iVar2 + 0x20);
    *(undefined4 *)(iVar2 + 0x24) = *(undefined4 *)(iVar2 + 0x28);
    setUnitStatus(iVar2,0);
    *(undefined1 *)(*piVar4 + 0x98) = 0xff;
    **(undefined1 **)(iVar3 + DAT_0005aad8) = 0x12;
    **(undefined4 **)(iVar3 + DAT_0005aadc) = 0x1e;
    setGamePlayStatus(2);
    setGameStatusGamePlaying(1);
    play((int)*(short *)(*(int *)(iVar3 + DAT_0005aae0) + **(short **)(iVar3 + DAT_0005aae4) * 0x24
                        + 0x12),1);
  }
  play(0x1b,0);
  return CONCAT44(param_2,param_1);
}

