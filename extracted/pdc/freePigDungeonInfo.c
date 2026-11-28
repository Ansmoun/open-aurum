// freePigDungeonInfo @ 000361dc

void freePigDungeonInfo(void)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 in_r3;
  int iVar3;
  
  iVar3 = DAT_00036248 + 0x361e8;
  **(undefined2 **)(iVar3 + DAT_00036250) = **(undefined2 **)(iVar3 + DAT_0003624c);
  iVar2 = **(int **)(iVar3 + DAT_00036254);
  *(undefined2 *)(iVar2 + 0x92) = **(undefined2 **)(iVar3 + DAT_00036258);
  uVar1 = **(undefined2 **)(iVar3 + DAT_0003625c);
  *(undefined2 *)(iVar2 + 0x94) = uVar1;
  setUnitStatus(iVar2,0,uVar1,(undefined2 *)(iVar2 + 0x94),in_r3);
  **(undefined2 **)(iVar3 + DAT_00036260) = 0;
  *(undefined2 *)(*(int *)(iVar3 + DAT_00036264) + 0x14a) = 0;
  **(undefined2 **)(iVar3 + DAT_00036268) = 0xa5;
  removeQuestReceiveData();
  endEvenPlayTime();
  setPopupType(0);
  setGamePlayStatus(2);
  setGameStatusGamePlaying(0);
  return;
}

