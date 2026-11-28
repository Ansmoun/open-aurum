// forgeSokettingKey @ 00048138

void forgeSokettingKey(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  
  iVar4 = DAT_000481e0 + 0x48142;
  if (**(char **)(iVar4 + DAT_000481e4) == '\0') {
    return;
  }
  iVar2 = **(int **)(iVar4 + DAT_000481e8);
  if (iVar2 == -1) {
LAB_0004817a:
    iVar2 = DAT_000481ec;
LAB_000481b8:
    puVar3 = *(undefined1 **)(iVar4 + iVar2);
    uVar1 = 0;
  }
  else {
    if (iVar2 < 0) {
      if (iVar2 == -5) {
LAB_00048190:
        if (**(char **)(iVar4 + DAT_000481ec) != '\x01') {
          getItemList(10);
          setPopupType(0x13);
          return;
        }
        if (0x7f < **(byte **)(iVar4 + DAT_000481f0)) {
          return;
        }
        setPopupType(0x14);
        **(undefined2 **)(iVar4 + DAT_000481f4) = 0x83;
        iVar2 = DAT_000481f8;
        goto LAB_000481b8;
      }
      if (iVar2 != -2) {
        if (iVar2 != -0x10) {
          return;
        }
LAB_000481ce:
        changeInGameMenu(2,1);
        play(0x1c,0);
        return;
      }
    }
    else {
      if (iVar2 == 0x32) goto LAB_0004817a;
      if (iVar2 < 0x33) {
        if (iVar2 != 0x30) {
          return;
        }
        goto LAB_000481ce;
      }
      if (iVar2 == 0x35) goto LAB_00048190;
      if (iVar2 != 0x38) {
        return;
      }
    }
    if (0x7f < **(byte **)(iVar4 + DAT_000481f0)) {
      return;
    }
    uVar1 = 1;
    puVar3 = *(undefined1 **)(iVar4 + DAT_000481ec);
  }
  *puVar3 = uVar1;
  return;
}

