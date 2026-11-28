// getQuestList @ 00039910

void getQuestList(int param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  undefined2 *puVar4;
  
  puVar4 = *(undefined2 **)(DAT_00039968 + 0x3991c);
  *puVar4 = 0xffff;
  puVar4[1] = 0xffff;
  puVar4[2] = 0xffff;
  puVar4[3] = 0xffff;
  puVar4[4] = 0xffff;
  puVar4[5] = 0xffff;
  sVar1 = **(short **)(DAT_0003996c + 0x39936);
  iVar3 = 0;
  for (uVar2 = 0;
      ((int)(uVar2 + param_1 * 6) < (int)sVar1 && ((uint)(uVar2 < 6) != (int)uVar2 >> 0x1f));
      uVar2 = uVar2 + 1) {
    *(undefined2 *)((int)puVar4 + iVar3) =
         *(undefined2 *)(param_1 * 0xc + *(int *)(DAT_00039970 + 0x3994c) + iVar3);
    iVar3 = iVar3 + 2;
  }
  return;
}

