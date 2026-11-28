// networkGetGiftKey @ 00030f68

void networkGetGiftKey(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int extraout_r1;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  char *__s;
  
  iVar1 = getGetGiftListStruct();
  iVar2 = getSelectIndex();
  uVar8 = *(undefined4 *)(iVar1 + 8);
  __aeabi_idivmod(uVar8,5);
  iVar7 = DAT_000310c4 + 0x30f8a;
  if (extraout_r1 == 0) {
    iVar3 = __divsi3(uVar8,5);
  }
  else {
    iVar3 = __divsi3(uVar8,5);
    iVar3 = iVar3 + 1;
  }
  iVar4 = *(int *)(iVar1 + 4);
  if (**(char **)(iVar7 + DAT_000310c8) == '\0') {
    return;
  }
  setNetNoTouchTime();
  iVar6 = *(int *)(iVar1 + 0xc);
  if (((iVar6 < 1) && (iVar5 = **(int **)(iVar7 + DAT_000310cc), iVar5 != 0x30)) && (iVar5 != -0x10)
     ) {
    return;
  }
  iVar5 = **(int **)(iVar7 + DAT_000310cc);
  if (iVar5 == -1) {
LAB_0003100c:
    iVar1 = iVar2 + -1;
    if (iVar2 == 0) {
      iVar1 = iVar6 + -1;
    }
LAB_00031020:
    setSelectIndex(iVar1);
    return;
  }
  if (iVar5 < 0) {
    if (iVar5 != -4) {
      if (iVar5 < -3) {
        if (iVar5 != -0x10) {
          if (iVar5 != -5) {
            return;
          }
LAB_00031058:
          __s = *(char **)(iVar7 + DAT_000310d0);
          sprintf(__s,(char *)(DAT_000310d4 + 0x31068),iVar1 + iVar2 * 0x20 + 0x68);
          setPopupInfo(0,0xffffffff,__s,DAT_000310d8,0xffffffff,4);
          **(undefined1 **)(iVar7 + DAT_000310dc) = 0;
          setPopupNextStepType(0x10);
          uVar8 = 0x1b;
          goto LAB_000310b8;
        }
LAB_00031092:
        setPopupInfo(0,0xffffffff,DAT_000310e0 + 0x3109e,DAT_000310d8,0xffffffff,4);
        **(undefined1 **)(iVar7 + DAT_000310dc) = 0;
        setPopupNextStepType(0xb);
        uVar8 = 0x1c;
LAB_000310b8:
        play(uVar8,0);
        return;
      }
      if (iVar5 != -3) {
        if (iVar5 != -2) {
          return;
        }
LAB_00031016:
        iVar1 = 0;
        if (iVar2 != iVar6 + -1) {
          iVar1 = iVar2 + 1;
        }
        goto LAB_00031020;
      }
LAB_00031026:
      iVar2 = iVar4 + -1;
      if (iVar4 == 0) {
        iVar2 = iVar3 + -1;
      }
      goto LAB_00031042;
    }
  }
  else {
    if (iVar5 == 0x34) goto LAB_00031026;
    if (iVar5 < 0x35) {
      if (iVar5 == 0x30) goto LAB_00031092;
      if (iVar5 != 0x32) {
        return;
      }
      goto LAB_0003100c;
    }
    if (iVar5 != 0x36) {
      if (iVar5 < 0x36) goto LAB_00031058;
      if (iVar5 != 0x38) {
        return;
      }
      goto LAB_00031016;
    }
  }
  iVar2 = 0;
  if (iVar4 != iVar3 + -1) {
    iVar2 = iVar4 + 1;
  }
LAB_00031042:
  *(int *)(iVar1 + 4) = iVar2;
  if (1 < iVar3) {
    makeDataPacket(6,0);
    setPopupType(6);
  }
  return;
}

