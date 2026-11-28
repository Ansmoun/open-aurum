// checkNewFreePowerDungeon @ 00059f5c

undefined4 checkNewFreePowerDungeon(void)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  getCurrentTime();
  piVar2 = *(int **)(DAT_00059fb4 + 0x59f68);
  iVar3 = *piVar2;
  iVar4 = piVar2[1];
  iVar5 = piVar2[2];
  loadJoypadFromFile();
  uVar1 = 0;
  piVar2 = *(int **)(DAT_00059fb8 + 0x59f76);
  if (piVar2[3] < 1) {
    if (*piVar2 == iVar3) {
      if (piVar2[1] == iVar4) {
        if (piVar2[2] == iVar5) {
          return 0;
        }
        if (iVar5 <= piVar2[2]) {
          return 0;
        }
      }
      else if (iVar4 <= piVar2[1]) {
        return 0;
      }
    }
    else if (iVar3 <= *piVar2) {
      return 0;
    }
    *piVar2 = iVar3;
    piVar2[1] = iVar4;
    piVar2[2] = iVar5;
    piVar2[3] = 1;
    saveJoypad2File();
    uVar1 = 1;
  }
  return uVar1;
}

