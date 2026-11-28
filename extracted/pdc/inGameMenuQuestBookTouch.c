// inGameMenuQuestBookTouch @ 00043c54

void inGameMenuQuestBookTouch(void)

{
  short sVar1;
  char cVar2;
  short sVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  short extraout_r1;
  int iVar7;
  char *pcVar8;
  int local_24;
  
  puVar4 = (undefined4 *)getTouchEvent();
  iVar7 = DAT_00043d98 + 0x43c66;
  pcVar8 = *(char **)(iVar7 + DAT_00043d9c);
  cVar2 = *pcVar8;
  iVar5 = readyTouchPress();
  if (iVar5 == 0) {
    iVar5 = closePointToRect(*puVar4,puVar4[1],10,0x10a,0x28,0x28);
    if (iVar5 == 0) {
      iVar5 = closePointToRect(*puVar4,puVar4[1],0xd7,0x10a,0x28,0x28);
      if (iVar5 == 0) {
        local_24 = 0x36;
        iVar5 = 0;
        do {
          iVar6 = closePointToRect(*puVar4,puVar4[1],0x14,local_24,0xdc,0x21);
          if (iVar6 != 0) {
            if (*(short *)(iVar5 * 2 + *(int *)(iVar7 + DAT_00043da4)) < 0) {
              return;
            }
            **(char **)(iVar7 + DAT_00043da8) = (char)iVar5;
            cVar2 = __divsi3((int)cVar2,6);
            *pcVar8 = (char)iVar5 + cVar2 * '\x06';
            return;
          }
          iVar5 = iVar5 + 1;
          local_24 = local_24 + 0x25;
        } while (iVar5 != 6);
        iVar5 = closePointToRect(*puVar4,puVar4[1],**(int **)(iVar7 + DAT_00043dac) + -0x28,0,0x28,
                                 0x28);
        if (iVar5 != 0) {
          setGameStatusGameMenu(4);
          changeInGameMenu(0x1c,0);
          **(undefined1 **)(iVar7 + DAT_00043da8) = 6;
          play(0x1c,0);
        }
      }
      else {
        sVar1 = **(short **)(iVar7 + DAT_00043da0);
        sVar3 = __divsi3((int)sVar1,6);
        __aeabi_idivmod((int)sVar1,6);
        if (0 < extraout_r1) {
          sVar3 = sVar3 + 1;
        }
        if (*pcVar8 + 6 < sVar3 * 6) {
          *pcVar8 = *pcVar8 + '\x06';
        }
      }
    }
    else if ('\x05' < *pcVar8) {
      *pcVar8 = *pcVar8 + -6;
    }
  }
  return;
}

