// checkLevelUp @ 0006fd48

void checkLevelUp(int param_1)

{
  if (*(short *)(param_1 + 0x90) < 200) {
    while( true ) {
      if (*(int *)(param_1 + 0x88) < *(int *)(param_1 + 0x8c)) break;
      levelUp(param_1);
    }
  }
  return;
}

