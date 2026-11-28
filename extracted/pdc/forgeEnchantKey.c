// forgeEnchantKey @ 00047d68

void forgeEnchantKey(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  char *pcVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  void *__dest;
  
  iVar7 = DAT_00047ef8 + 0x47d74;
  if (**(char **)(iVar7 + DAT_00047efc) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar7 + DAT_00047f00);
  if (iVar2 == -1) {
LAB_00047db4:
    iVar2 = DAT_00047f04;
LAB_00047e1c:
    puVar3 = *(undefined1 **)(iVar7 + iVar2);
    uVar1 = 0;
  }
  else {
    if (iVar2 < 0) {
      if (iVar2 == -5) {
LAB_00047dce:
        if (**(char **)(iVar7 + DAT_00047f04) != '\x01') {
          getItemList(0xe);
          setPopupType(0x13);
          return;
        }
        iVar2 = canISave();
        if (iVar2 == 0) {
          iVar7 = DAT_00047f1c + 0x47e2c;
LAB_00047e2e:
          setPopupInfo(0,0xffffffff,iVar7,DAT_00047f20,0xffffffff,1);
          return;
        }
        if (0x7f < **(byte **)(iVar7 + DAT_00047f08)) {
          return;
        }
        if ('\x0e' < *(char *)(*(int *)(iVar7 + DAT_00047f0c) + 0xc)) {
          iVar7 = DAT_00047f10 + 0x47e06;
          goto LAB_00047e2e;
        }
        setPopupType(0x14);
        **(undefined2 **)(iVar7 + DAT_00047f14) = 0x84;
        iVar2 = DAT_00047f18;
        goto LAB_00047e1c;
      }
      if (iVar2 != -2) {
        if (iVar2 != -0x10) {
          return;
        }
LAB_00047e44:
        if (**(char **)(iVar7 + DAT_00047f24) == '\x01') {
          pcVar4 = *(char **)(iVar7 + DAT_00047f28);
          iVar2 = *(int *)(iVar7 + DAT_00047f2c);
          psVar5 = *(short **)(iVar7 + DAT_00047f0c);
          setItem(*pcVar4 * 0x6a + iVar2,(int)*psVar5,(int)(char)psVar5[9]);
          memcpy((void *)(iVar2 + *pcVar4 * 0x6a),psVar5,0x6a);
          changeInGameMenu(1,1);
          **(char **)(iVar7 + DAT_00047f30) = *pcVar4;
        }
        else if (**(char **)(iVar7 + DAT_00047f24) == '\x02') {
          iVar6 = *(int *)(iVar7 + DAT_00047f34);
          iVar2 = searchEmptyIdx(iVar6,(int)**(char **)(iVar7 + DAT_00047f38));
          __dest = (void *)(iVar2 * 0x6a + iVar6);
          psVar5 = *(short **)(iVar7 + DAT_00047f0c);
          setItem(__dest,(int)*psVar5,(int)(char)psVar5[9]);
          memcpy(__dest,psVar5,0x6a);
          **(char **)(iVar7 + DAT_00047f3c) = **(char **)(iVar7 + DAT_00047f3c) + '\x01';
          changeInGameMenu(2,1);
        }
        play(0x1c,0);
        return;
      }
    }
    else {
      if (iVar2 == 0x32) goto LAB_00047db4;
      if (iVar2 < 0x33) {
        if (iVar2 != 0x30) {
          return;
        }
        goto LAB_00047e44;
      }
      if (iVar2 == 0x35) goto LAB_00047dce;
      if (iVar2 != 0x38) {
        return;
      }
    }
    if (0x7f < **(byte **)(iVar7 + DAT_00047f08)) {
      return;
    }
    uVar1 = 1;
    puVar3 = *(undefined1 **)(iVar7 + DAT_00047f04);
  }
  *puVar3 = uVar1;
  return;
}

