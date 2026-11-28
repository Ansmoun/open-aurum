// quickSlotPopupKey @ 0003a874

void quickSlotPopupKey(void)

{
  byte bVar1;
  char cVar2;
  undefined4 uVar3;
  byte bVar4;
  short sVar5;
  int iVar6;
  byte *pbVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  
  iVar12 = DAT_0003aa28 + 0x3a880;
  if (**(char **)(iVar12 + DAT_0003aa2c) == '\0') {
    return;
  }
  iVar6 = **(int **)(iVar12 + DAT_0003aa30);
  if (iVar6 == 0x30) {
LAB_0003aa08:
    setPopupType(0);
  }
  else {
    if (iVar6 < 0x31) {
      if (iVar6 == -5) {
LAB_0003a8f4:
        pcVar8 = *(char **)(iVar12 + DAT_0003aa38);
        pcVar9 = *(char **)(iVar12 + DAT_0003aa34);
        sVar5 = *pcVar8 * 4 + (short)*pcVar9;
        cVar2 = **(char **)(iVar12 + DAT_0003aa3c);
        pcVar10 = *(char **)(iVar12 + DAT_0003aa40);
        iVar11 = sVar5 * 10;
        pcVar10[iVar11] = cVar2;
        iVar6 = DAT_0003aa54;
        if (cVar2 == '\0') {
          *(undefined2 *)(pcVar10 + iVar11 + 2) =
               *(undefined2 *)
                (**(char **)(iVar12 + DAT_0003aa44) * 0x6a + *(int *)(iVar12 + DAT_0003aa48));
          resetSlotSum((int)(char)sVar5);
          setRegistQuickSlotCooltime((int)sVar5);
          if (*(char *)(*(short *)(pcVar10 + iVar11 + 2) * 9 + *(int *)(iVar12 + DAT_0003aa4c)) ==
              '\x1a') {
            setInvenCooltimeCounter(0);
          }
        }
        else if (cVar2 == '\x03') {
          cVar2 = **(char **)(iVar12 + DAT_0003aa50);
          *(short *)(pcVar10 + iVar11 + 2) = (short)cVar2;
          sVar5 = *(short *)(*(int *)(iVar12 + iVar6) + cVar2 * 0x1a + 6) * 10;
          *(short *)(pcVar10 + iVar11 + 6) = sVar5;
          *(short *)(pcVar10 + iVar11 + 8) = sVar5;
        }
        iVar12 = *pcVar8 * 4 + (int)*pcVar9;
        iVar6 = iVar12 * 10;
        iVar11 = 0;
        pcVar8 = pcVar10;
        do {
          if (((iVar11 != iVar12) && (pcVar10[iVar6] == *pcVar8)) &&
             (*(short *)(pcVar10 + iVar6 + 2) == *(short *)(pcVar8 + 2))) {
            (pcVar10 + iVar11 * 10 + 2)[0] = -1;
            (pcVar10 + iVar11 * 10 + 2)[1] = -1;
            break;
          }
          iVar11 = iVar11 + 1;
          pcVar8 = pcVar8 + 10;
        } while (iVar11 != 8);
        setPopupType(0);
        uVar3 = 0x1b;
        goto LAB_0003aa1e;
      }
      if (-5 < iVar6) {
        if (iVar6 == -4) {
LAB_0003a8de:
          pbVar7 = *(byte **)(iVar12 + DAT_0003aa34);
          bVar4 = *pbVar7 + 1;
          if ('\x02' < (char)*pbVar7) {
            bVar4 = 0;
          }
          goto LAB_0003a8f0;
        }
        if (iVar6 != -3) {
          return;
        }
        goto LAB_0003a8cc;
      }
      if (iVar6 != -0x10) {
        return;
      }
      goto LAB_0003aa08;
    }
    if (iVar6 == 0x34) {
LAB_0003a8cc:
      pbVar7 = *(byte **)(iVar12 + DAT_0003aa34);
      bVar1 = *pbVar7;
      bVar4 = bVar1 - 1;
      if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) {
        bVar4 = 3;
      }
LAB_0003a8f0:
      *pbVar7 = bVar4;
      return;
    }
    if (0x34 < iVar6) {
      if (iVar6 != 0x35) {
        if (iVar6 != 0x36) {
          return;
        }
        goto LAB_0003a8de;
      }
      goto LAB_0003a8f4;
    }
    if (iVar6 != 0x31) {
      return;
    }
    **(byte **)(iVar12 + DAT_0003aa38) = **(byte **)(iVar12 + DAT_0003aa38) ^ 1;
  }
  uVar3 = 0x1c;
LAB_0003aa1e:
  play(uVar3,0);
  return;
}

