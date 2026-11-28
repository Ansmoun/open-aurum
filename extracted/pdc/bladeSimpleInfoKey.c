// bladeSimpleInfoKey @ 00042c9c

void bladeSimpleInfoKey(void)

{
  char cVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = DAT_00042d28 + 0x42ca6;
  if (**(char **)(iVar6 + DAT_00042d2c) == '\0') {
    return;
  }
  iVar5 = **(int **)(iVar6 + DAT_00042d30);
  if (iVar5 == -5) {
LAB_00042cc8:
    if (**(char **)(iVar6 + DAT_00042d34) == '\x03') {
      **(char **)(iVar6 + DAT_00042d3c) = **(char **)(iVar6 + DAT_00042d38);
      setPopupType(0);
    }
    else {
      iVar5 = (int)**(char **)(iVar6 + DAT_00042d38);
      cVar1 = *(char *)(*(int *)(iVar6 + DAT_00042d40) + iVar5);
      if ('\x01' < cVar1) {
        iVar7 = *(int *)(iVar6 + DAT_00042d44);
        iVar4 = iVar5 * 3 + (int)**(char **)(iVar6 + DAT_00042d34);
        cVar2 = *(char *)(iVar4 + iVar7);
        *(char *)(*(int *)(iVar6 + DAT_00042d40) + iVar5) = cVar1 + -1;
        *(char *)(iVar4 + iVar7) = cVar2 + '\x01';
      }
    }
    uVar3 = 0x1b;
  }
  else {
    if (iVar5 < -4) {
      if (iVar5 != -0x10) {
        return;
      }
    }
    else if (iVar5 != 0x30) {
      if (iVar5 != 0x35) {
        return;
      }
      goto LAB_00042cc8;
    }
    setPopupType(0);
    uVar3 = 0x1c;
  }
  play(uVar3,0);
  return;
}

