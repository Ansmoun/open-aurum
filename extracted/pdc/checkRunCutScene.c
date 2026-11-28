// checkRunCutScene @ 00035274

undefined8 checkRunCutScene(int param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  
  bVar1 = (int)**(char **)(DAT_000352b8 + 0x35280) < (int)**(short **)(DAT_000352bc + 0x35284);
  if (!bVar1) {
    setGameStatusGamePlaying(1);
    param_1 = (int)**(char **)(DAT_000352c0 + 0x352a0);
    putEvent(*(undefined4 *)(DAT_000352c4 + 0x352a4),2,7,0x13,param_1,param_2,param_3);
  }
  return CONCAT44(param_1,(uint)bVar1);
}

