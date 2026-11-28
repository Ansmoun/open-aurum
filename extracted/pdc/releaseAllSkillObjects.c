// releaseAllSkillObjects @ 0007b928

void releaseAllSkillObjects(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar1 = DAT_0007b968;
  puVar4 = *(undefined4 **)(DAT_0007b960 + 0x7b934);
  iVar2 = *(int *)(DAT_0007b964 + 0x7b936);
  iVar3 = 0;
  do {
    *(undefined4 *)(iVar2 + iVar3) = 0xffffffff;
    iVar3 = iVar3 + 0x5c;
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  } while (iVar3 != iVar1);
  **(undefined4 **)(DAT_0007b96c + 0x7b952) = 0;
  **(undefined1 **)(DAT_0007b970 + 0x7b95a) = 0;
  return;
}

