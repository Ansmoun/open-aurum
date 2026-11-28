// saveOption @ 00059914

void saveOption(void)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  pvVar2 = malloc(100);
  iVar1 = DAT_000599ec;
  iVar3 = DAT_000599e4 + 0x59926;
  puVar4 = *(undefined4 **)(iVar3 + DAT_000599e8);
  *puVar4 = pvVar2;
  puVar5 = *(undefined4 **)(iVar3 + iVar1);
  *puVar5 = 0;
  writeDataInt(**(undefined4 **)(iVar3 + DAT_000599f0));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_000599f4));
  writeDataByte((int)**(char **)(iVar3 + DAT_000599f8));
  writeDataByte((int)**(char **)(iVar3 + DAT_000599fc));
  writeDataByte((int)**(char **)(iVar3 + DAT_00059a00));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a04));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a08));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a0c));
  writeDataByte((int)**(char **)(iVar3 + DAT_00059a10));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a14));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a18));
  getRegistExperience();
  writeDataBoolean();
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a1c));
  writeDataBoolean(**(undefined1 **)(iVar3 + DAT_00059a20));
  writeDataByte((int)**(char **)(iVar3 + DAT_00059a24));
  FILE_SaveNSData(*(undefined4 *)(iVar3 + DAT_00059a28),*puVar4,*puVar5);
  MC_knlFree(pvVar2);
  return;
}

