// canBossDamage @ 00057734

bool canBossDamage(int param_1)

{
  char cVar1;
  char *pcVar2;
  bool bVar3;
  
  bVar3 = true;
  if (*(char *)(param_1 + 0x12) == '\x06') {
    cVar1 = *(char *)(param_1 + 0x96);
    pcVar2 = *(char **)(DAT_00057774 + 0x57748);
    if (((*pcVar2 != cVar1) && (pcVar2[1] != cVar1)) && (pcVar2[2] != cVar1)) {
      bVar3 = pcVar2[3] == cVar1;
    }
  }
  return bVar3;
}

