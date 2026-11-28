// inGameMenuSelectTouch @ 0004b7dc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0004b878) */
/* WARNING: Removing unreachable block (ram,0x0004b878) */

void inGameMenuSelectTouch(void)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char extraout_r1;
  undefined4 uVar6;
  undefined1 uVar7;
  undefined4 uVar8;
  int iVar9;
  undefined1 *puVar10;
  int iVar11;
  char cVar12;
  char cVar13;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar11 = DAT_0004ba08 + 0x4b7ec;
  iVar3 = readyTouchPress();
  if (iVar3 != 0) {
    return;
  }
  cVar13 = -1;
  iVar3 = **(int **)(iVar11 + DAT_0004ba0c);
  iVar9 = **(int **)(iVar11 + DAT_0004ba10);
  cVar12 = '\0';
  do {
    uVar6 = *puVar2;
    uVar8 = puVar2[1];
    __aeabi_idivmod((int)cVar12,3);
    cVar1 = __divsi3((int)cVar12,3);
    iVar4 = closePointToRect(uVar6,uVar8,iVar3 + extraout_r1 * 0x6e + -0x99,
                             iVar9 + cVar1 * 0x46 + -0x69,0x5a,0x46);
    if (iVar4 != 0) {
      **(char **)(iVar11 + DAT_0004ba14) = cVar12;
      cVar13 = cVar12;
    }
    cVar12 = cVar12 + '\x01';
  } while (cVar12 != '\t');
  switch(cVar13) {
  case '\0':
  case '\x01':
  case '\x02':
  case '\x05':
    break;
  case '\x03':
    cVar13 = '\x04';
    break;
  case '\x04':
    **(undefined1 **)(iVar11 + DAT_0004ba18) = 2;
    checkCraftCrystal();
    cVar13 = '\x16';
    break;
  case '\x06':
    cVar13 = '!';
    break;
  case '\a':
    cVar13 = '\x12';
    break;
  case '\b':
    cVar13 = '\a';
    break;
  default:
    if (cVar13 != -1) goto LAB_0004b8ac;
    iVar3 = closePointToRect(*puVar2,puVar2[1],0,**(int **)(iVar11 + DAT_0004ba5c) + -0x23,0x9b,0x23
                            );
    if (iVar3 != 0) {
      setGamePlayStatus(4);
      iVar3 = 0x22;
      goto LAB_0004b9ce;
    }
    iVar3 = closePointToRect(*puVar2,puVar2[1],**(int **)(iVar11 + DAT_0004ba60) + -0x28,0,0x28,0x28
                            );
    if (iVar3 == 0) {
      return;
    }
    setGamePlayStatus(2);
    uVar7 = 2;
    puVar10 = *(undefined1 **)(iVar11 + DAT_0004ba64);
    goto LAB_0004b9fa;
  }
LAB_0004b8ac:
  **(char **)(iVar11 + DAT_0004ba1c) = cVar13;
  if (cVar13 == '\x12') {
    if (**(short **)(iVar11 + DAT_0004ba44) == 2) {
      iVar3 = DAT_0004ba48 + 0x4b944;
    }
    else {
      pcVar5 = (char *)getCashDungeonPlayStruct();
      if (*pcVar5 == '\0') {
        iVar3 = canISave();
        if (iVar3 != 0) {
          changeInGameMenu(0x23,1);
          **(undefined1 **)(iVar11 + DAT_0004ba54) = 0;
          return;
        }
        iVar3 = DAT_0004ba4c + 0x4b962;
LAB_0004b960:
        setPopupInfo(0,0xffffffff,iVar3,DAT_0004ba50,0xffffffff,1);
        return;
      }
      iVar3 = DAT_0004ba58 + 0x4b988;
    }
    setPopupInfo(0,0xffffffff,iVar3,DAT_0004ba24,0xffffffff,4);
LAB_0004b994:
    uVar7 = 0;
    puVar10 = *(undefined1 **)(iVar11 + DAT_0004ba54);
LAB_0004b9fa:
    *puVar10 = uVar7;
  }
  else {
    if (cVar13 == '!') {
      iVar3 = canISave();
      if (iVar3 == 0) {
        setPopupInfo(0,0xffffffff,DAT_0004ba20 + 0x4b8d6,DAT_0004ba24,0xffffffff,1);
        iVar3 = DAT_0004ba2c;
        cVar13 = '\"';
        **(undefined1 **)(iVar11 + DAT_0004ba28) = 1;
        **(undefined1 **)(iVar11 + DAT_0004ba30) = (char)**(undefined4 **)(iVar11 + iVar3);
        **(undefined1 **)(iVar11 + DAT_0004ba38) = **(undefined1 **)(iVar11 + DAT_0004ba34);
      }
    }
    else if (cVar13 == '\x0e') {
      iVar3 = canISave();
      if (iVar3 == 0) {
        iVar3 = DAT_0004ba3c + 0x4b914;
        goto LAB_0004b960;
      }
      setPopupInfo(0,0xffffffff,DAT_0004ba40 + 0x4b91e,DAT_0004ba24,0xffffffff,4);
      setProcessingType(5);
      goto LAB_0004b994;
    }
    setGamePlayStatus(4);
    iVar3 = (int)cVar13;
LAB_0004b9ce:
    changeInGameMenu(iVar3,1);
  }
  return;
}

