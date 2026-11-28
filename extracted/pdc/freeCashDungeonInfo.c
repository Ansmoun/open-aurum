// freeCashDungeonInfo @ 0003626c

void freeCashDungeonInfo(void)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  puVar1 = (undefined1 *)getCashDungeonPlayStruct();
  *puVar1 = 0;
  iVar2 = getCashDungeonPlayStruct();
  piVar3 = *(int **)(DAT_000362e0 + 0x36288);
  **(undefined2 **)(DAT_000362dc + 0x36284) = *(undefined2 *)(iVar2 + 2);
  iVar4 = *piVar3;
  iVar2 = getCashDungeonPlayStruct();
  *(undefined2 *)(iVar4 + 0x92) = *(undefined2 *)(iVar2 + 4);
  iVar4 = *piVar3;
  iVar2 = getCashDungeonPlayStruct();
  *(undefined2 *)(iVar4 + 0x94) = *(undefined2 *)(iVar2 + 6);
  setUnitStatus(*piVar3,0);
  setGamePlayStatus(2);
  setGameStatusGamePlaying(0);
  endEvenPlayTime();
  setPopupType(0);
  *(undefined2 *)(*(int *)(DAT_000362e4 + 0x362ca) + 0x14c) = 0;
  **(undefined2 **)(DAT_000362e8 + 0x362d4) = 0xa6;
  removeQuestReceiveData();
  return;
}

