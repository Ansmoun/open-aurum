// successSaveFileUpload @ 0002dc2c

void successSaveFileUpload(int param_1)

{
  undefined2 *puVar1;
  
  FILE_RemoveData(DAT_0002dc8c + 0x2dc36);
  FILE_RemoveData(DAT_0002dc90 + 0x2dc3e);
  FILE_RemoveData(DAT_0002dc94 + 0x2dc46);
  FILE_RemoveData(DAT_0002dc98 + 0x2dc4e);
  if (param_1 != 0) {
    FILE_RemoveData(DAT_0002dc9c + 0x2dc5a);
  }
  puVar1 = *(undefined2 **)(DAT_0002dca0 + 0x2dc66);
  *puVar1 = 0xffff;
  puVar1[1] = 0xffff;
  puVar1[2] = 0xffff;
  **(undefined1 **)(DAT_0002dca4 + 0x2dc74) = 0;
  initAllRankingScore();
  saveList();
  if (param_1 == 0) {
    setNothingServerSaveData(0);
  }
  return;
}

