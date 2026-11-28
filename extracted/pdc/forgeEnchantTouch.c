// forgeEnchantTouch @ 00047f40

void forgeEnchantTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  short *psVar6;
  int iVar7;
  int *piVar8;
  void *__dest;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar7 = DAT_000480ec + 0x47f50;
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    iVar4 = **(int **)(iVar7 + DAT_000480f0);
    piVar8 = *(int **)(iVar7 + DAT_000480f4);
    iVar3 = *piVar8;
    iVar2 = closePointToRect(*puVar1,puVar1[1],iVar4 + -0x62,iVar3 + -0xe,0xc4,0x25);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],iVar4 + -0x46,iVar3 + 0x51,0x8c,0x1e);
      if (iVar2 == 0) {
        iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar7 + DAT_00048114) + -0x24,
                                 (*piVar8 - (**(int **)(iVar7 + DAT_00048118) >> 1)) + 4,0x1f,0x1f);
        if (iVar2 != 0) {
          if (**(char **)(iVar7 + DAT_0004811c) == '\x01') {
            pcVar5 = *(char **)(iVar7 + DAT_00048120);
            iVar2 = *(int *)(iVar7 + DAT_00048124);
            psVar6 = *(short **)(iVar7 + DAT_000480fc);
            setItem(*pcVar5 * 0x6a + iVar2,(int)*psVar6,(int)(char)psVar6[9]);
            memcpy((void *)(iVar2 + *pcVar5 * 0x6a),psVar6,0x6a);
            changeInGameMenu(1,1);
            **(char **)(iVar7 + DAT_00048128) = *pcVar5;
          }
          else if (**(char **)(iVar7 + DAT_0004811c) == '\x02') {
            iVar3 = *(int *)(iVar7 + DAT_0004812c);
            iVar2 = searchEmptyIdx(iVar3,(int)**(char **)(iVar7 + DAT_00048130));
            __dest = (void *)(iVar2 * 0x6a + iVar3);
            psVar6 = *(short **)(iVar7 + DAT_000480fc);
            setItem(__dest,(int)*psVar6,(int)(char)psVar6[9]);
            memcpy(__dest,psVar6,0x6a);
            **(char **)(iVar7 + DAT_00048134) = **(char **)(iVar7 + DAT_00048134) + '\x01';
            changeInGameMenu(2,1);
          }
          play(0x1c,0);
        }
      }
      else {
        iVar2 = canISave();
        if (iVar2 == 0) {
          iVar2 = DAT_0004810c + 0x48008;
        }
        else {
          if (0x7f < **(byte **)(iVar7 + DAT_000480f8)) {
            return;
          }
          if (*(char *)(*(int *)(iVar7 + DAT_000480fc) + 0xc) < '\x0f') {
            setPopupType(0x14);
            **(undefined2 **)(iVar7 + DAT_00048104) = 0x84;
            **(undefined1 **)(iVar7 + DAT_00048108) = 0;
            return;
          }
          iVar2 = DAT_00048100 + 0x47fe0;
        }
        setPopupInfo(0,0xffffffff,iVar2,DAT_00048110,0xffffffff,1);
      }
    }
    else {
      getItemList(0xe);
      setPopupType(0x13);
    }
  }
  return;
}

