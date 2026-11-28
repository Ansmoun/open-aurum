// loadObject @ 000572a4

void loadObject(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar4 = DAT_00057320 + 0x572b0;
  if (param_2 != 0) {
    do {
      if ((*(char *)(param_1 + iVar2 + DAT_00057324) == '\0') &&
         (*(int *)(iVar2 * 0x10 + *(int *)(iVar4 + DAT_00057328) + 4) != 0)) {
        freeImageGameObject();
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 0x91);
  }
  iVar2 = 0;
  do {
    if (*(char *)(param_1 + iVar2 + DAT_00057324) != '\0') {
      iVar3 = iVar2 * 0x10 + *(int *)(iVar4 + DAT_00057328);
      if (*(int *)(iVar3 + 4) == 0) {
        newGameObject(iVar3,iVar2,DAT_00057324,0,param_4);
      }
      loadImageGameObject(iVar3);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 0x91);
  iVar3 = 0;
  iVar2 = *(int *)(iVar4 + DAT_0005732c);
  do {
    puVar1 = (undefined1 *)(iVar3 + iVar2);
    iVar3 = iVar3 + 1;
    *puVar1 = 0;
  } while (iVar3 != 0x1e);
  return;
}

