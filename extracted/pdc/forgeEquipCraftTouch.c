// forgeEquipCraftTouch @ 00048f90

void forgeEquipCraftTouch(void)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  char cVar8;
  byte *pbVar9;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar7 = DAT_00049110 + 0x48fa2;
  pbVar9 = *(byte **)(iVar7 + DAT_00049114);
  bVar5 = *pbVar9;
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    iVar3 = closePointToRect(*puVar2,puVar2[1],0x73,0xf,0x3c,0x20);
    if (iVar3 == 0) {
      iVar3 = closePointToRect(*puVar2,puVar2[1],10,0x10a,0x28,0x28);
      if (iVar3 == 0) {
        iVar3 = closePointToRect(*puVar2,puVar2[1],0xd7,0x10a,0x28,0x28);
        if (iVar3 == 0) {
          iVar3 = 0x36;
          cVar8 = '\0';
          do {
            iVar4 = closePointToRect(*puVar2,puVar2[1],0x14,iVar3,0xdc,0x21);
            if (iVar4 != 0) {
              **(char **)(iVar7 + DAT_00049120) = cVar8;
              cVar1 = __divsi3((int)(char)bVar5,6);
              *pbVar9 = cVar8 + cVar1 * '\x06';
              goto LAB_00049106;
            }
            cVar8 = cVar8 + '\x01';
            iVar3 = iVar3 + 0x25;
          } while (cVar8 != '\x06');
          iVar3 = closePointToRect(*puVar2,puVar2[1],0x136,**(int **)(iVar7 + DAT_00049124) + -0x41,
                                   100,0x23);
          if (iVar3 == 0) {
            iVar3 = closePointToRect(*puVar2,puVar2[1],**(int **)(iVar7 + DAT_0004912c) + -0x28,0,
                                     0x28,0x28);
            if (iVar3 == 0) {
              return;
            }
            setGamePlayStatus(4);
            changeInGameMenu(0x1c,0);
            **(undefined1 **)(iVar7 + DAT_00049120) = 4;
          }
          else {
            if (0x21 < (char)*pbVar9) {
              return;
            }
            if (*(char *)(*(int *)(iVar7 + DAT_00049128) + (int)(char)*pbVar9) == '\0') {
              return;
            }
            setPopupType(0x15);
          }
LAB_00049106:
          play(0x1b,0);
          return;
        }
        bVar5 = *pbVar9;
        bVar6 = bVar5 + 6;
        *pbVar9 = bVar6;
        if ((char)bVar6 < '$') {
          return;
        }
        bVar5 = bVar5 - 0x1e;
      }
      else {
        bVar5 = *pbVar9;
        bVar6 = bVar5 - 6;
        *pbVar9 = bVar6;
        bVar5 = bVar5 + 0x1e;
        if (-1 < (int)((uint)bVar6 << 0x18)) {
          return;
        }
      }
      *pbVar9 = bVar5;
    }
    else {
      **(undefined1 **)(iVar7 + DAT_00049118) = 0x16;
      **(undefined1 **)(iVar7 + DAT_0004911c) = 2;
      checkCraftCrystal();
      *pbVar9 = 0;
    }
  }
  return;
}

