// destroyMonster @ 00059338

void destroyMonster(void)

{
  undefined4 uVar1;
  int iVar2;
  char cVar3;
  undefined4 *puVar4;
  
  cVar3 = '\x01';
  iVar2 = *(int *)(DAT_0005936c + 0x59348);
  puVar4 = (undefined4 *)(*(int *)(DAT_00059368 + 0x59344) + 0xa4);
  while( true ) {
    if (*(char *)(iVar2 + 1) <= cVar3) break;
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    setUnitStatus(uVar1,4);
    cVar3 = cVar3 + '\x01';
  }
  return;
}

