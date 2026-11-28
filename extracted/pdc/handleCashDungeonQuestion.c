// handleCashDungeonQuestion @ 0003118c

void handleCashDungeonQuestion(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined1 uVar4;
  undefined1 *puVar5;
  int iVar6;
  int *piVar7;
  char *__s;
  undefined1 *puVar8;
  char acStack_5c [64];
  int local_1c;
  
  iVar6 = DAT_00031320 + 0x31198;
  piVar7 = *(int **)(iVar6 + DAT_00031324);
  local_1c = *piVar7;
  memset(acStack_5c,0,0x40);
  iVar2 = getCashDungeonTempStruct();
  cVar1 = *(char *)(iVar2 + 2);
  iVar2 = getCashDungeonTempStruct();
  sprintf(acStack_5c,(char *)(DAT_00031328 + 0x311be),(int)cVar1,(int)*(char *)(iVar2 + 3));
  pcVar3 = (char *)getCashDungeonTempStruct();
  __s = *(char **)(iVar6 + DAT_0003132c);
  puVar8 = *(undefined1 **)(iVar6 + DAT_00031330);
  if (*pcVar3 == '\0') {
    iVar2 = searchItemFromInven(DAT_00031340);
    if (iVar2 == 0) {
      iVar2 = getCashDungeonTempStruct();
      sprintf(__s,(char *)(DAT_00031358 + 0x312b2),acStack_5c,*(undefined4 *)(iVar2 + 8));
      *puVar8 = 0;
      setPopupInfo(0,0xffffffff,__s,DAT_00031348,0xffffffff,0x19);
      iVar2 = getCashDungeonTempStruct();
      uVar4 = 1;
    }
    else {
      sprintf(__s,(char *)(DAT_0003135c + 0x312e6),acStack_5c,
              *(int *)(iVar6 + DAT_0003134c) + DAT_00031350);
      setPopupInfo(0,0xffffffff,__s,DAT_00031348,0xffffffff,0x19);
      *puVar8 = 0;
      iVar2 = getCashDungeonTempStruct();
      uVar4 = 2;
    }
    *(undefined1 *)(iVar2 + 4) = uVar4;
  }
  else {
    iVar2 = getCashDungeonTempStruct();
    puVar5 = *(undefined1 **)(iVar6 + DAT_00031334);
    if (*(char *)(iVar2 + 1) == '\0') {
      iVar2 = searchItemFromInven(DAT_00031340);
      if (iVar2 == 0) {
        iVar2 = getCashDungeonTempStruct();
        sprintf(__s,(char *)(DAT_00031344 + 0x31234),acStack_5c,*(undefined4 *)(iVar2 + 8));
        *puVar8 = 0;
        setPopupInfo(0,0xffffffff,__s,DAT_00031348,0xffffffff,0x19);
        iVar2 = getCashDungeonTempStruct();
        uVar4 = 1;
      }
      else {
        sprintf(__s,(char *)(DAT_00031354 + 0x31268),acStack_5c,
                *(int *)(iVar6 + DAT_0003134c) + DAT_00031350);
        setPopupInfo(0,0xffffffff,__s,DAT_00031348,0xffffffff,0x19);
        *puVar8 = 0;
        iVar2 = getCashDungeonTempStruct();
        uVar4 = 2;
      }
      *(undefined1 *)(iVar2 + 4) = uVar4;
      uVar4 = 0;
    }
    else {
      sprintf(__s,(char *)(DAT_00031338 + 0x311f8),acStack_5c);
      setPopupInfo(0,0xffffffff,__s,DAT_0003133c,0xffffffff,0x19);
      *puVar8 = 0;
      iVar2 = getCashDungeonTempStruct();
      uVar4 = 1;
      *(undefined1 *)(iVar2 + 4) = 0;
    }
    *puVar5 = uVar4;
  }
  if (local_1c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

