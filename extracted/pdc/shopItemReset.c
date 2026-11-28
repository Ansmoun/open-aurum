// shopItemReset @ 00075f00

void shopItemReset(void)

{
  char cVar1;
  undefined2 *puVar2;
  char cVar3;
  int iVar4;
  
  iVar4 = DAT_00075f64 + 0x75f0c;
  **(undefined1 **)(iVar4 + DAT_00075f68) = 0;
  **(undefined1 **)(iVar4 + DAT_00075f6c) = 0;
  cVar1 = **(char **)(iVar4 + DAT_00075f70);
  puVar2 = *(undefined2 **)(iVar4 + DAT_00075f74);
  for (cVar3 = '\0'; cVar3 < cVar1; cVar3 = cVar3 + '\x01') {
    *puVar2 = 0xffff;
    puVar2 = puVar2 + 0x35;
  }
  cVar1 = **(char **)(iVar4 + DAT_00075f78);
  puVar2 = *(undefined2 **)(iVar4 + DAT_00075f7c);
  for (cVar3 = '\0'; cVar3 < cVar1; cVar3 = cVar3 + '\x01') {
    *puVar2 = 0xffff;
    puVar2 = puVar2 + 0x35;
  }
  return;
}

