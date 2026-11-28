// loadFieldEnemy @ 00057ab8

void loadFieldEnemy(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar2 = param_1 + iVar1;
    iVar1 = iVar1 + 10;
    *(undefined2 *)(iVar2 + DAT_00057ad4) = 0;
  } while (iVar1 != 300);
  return;
}

