// stuffPocketKey @ 00042658

void stuffPocketKey(void)

{
  undefined4 *puVar1;
  byte bVar2;
  char cVar3;
  undefined4 uVar4;
  char cVar5;
  int iVar6;
  short *psVar7;
  undefined4 in_r3;
  undefined1 *puVar8;
  char *pcVar9;
  
  puVar8 = (undefined1 *)(DAT_000427f0 + 0x42662);
  bVar2 = **(byte **)(puVar8 + DAT_000427f4);
  if (**(char **)(puVar8 + DAT_000427f8) == '\0') {
    return;
  }
  iVar6 = **(int **)(puVar8 + DAT_000427fc);
  if (iVar6 == -1) {
LAB_000426c8:
    if (-1 < ((int)((uint)bVar2 << 0x18) >> 0x1f) - ((int)((uint)bVar2 << 0x18) >> 0x18)) {
      return;
    }
    if (**(short **)(puVar8 + DAT_00042800) != 0) {
      return;
    }
    pcVar9 = *(char **)(puVar8 + DAT_00042804);
    cVar3 = *pcVar9;
    if (cVar3 == '\0') {
      *pcVar9 = bVar2 - 1;
      return;
    }
    cVar5 = '\0';
    if ('\x04' < cVar3) {
      cVar5 = cVar3 + -5;
    }
LAB_00042776:
    *pcVar9 = cVar5;
  }
  else {
    if (iVar6 < 0) {
      if (iVar6 != -4) {
        if (iVar6 < -3) {
          if (iVar6 == -0x10) goto LAB_000427d4;
          if (iVar6 != -5) {
            return;
          }
LAB_000427ae:
          psVar7 = (short *)((int)((uint)bVar2 << 0x18) >> 0x18);
          if ((((int)((uint)bVar2 << 0x18) >> 0x1f) - (int)psVar7 < 0) &&
             (psVar7 = *(short **)(puVar8 + DAT_00042800), *psVar7 == 0)) {
            *psVar7 = 1;
            puVar8 = *(undefined1 **)(puVar8 + DAT_00042808);
            psVar7 = (short *)0x0;
            *puVar8 = 0;
          }
          uVar4 = 0x1b;
LAB_000427e8:
          play(uVar4,0,psVar7,puVar8,in_r3);
          return;
        }
        if (iVar6 != -3) {
          if (iVar6 != -2) {
            return;
          }
LAB_00042704:
          iVar6 = (int)((uint)bVar2 << 0x18) >> 0x18;
          if (-1 < ((int)((uint)bVar2 << 0x18) >> 0x1f) - iVar6) {
            return;
          }
          if (**(short **)(puVar8 + DAT_00042800) != 0) {
            return;
          }
          iVar6 = iVar6 + -1;
          pcVar9 = *(char **)(puVar8 + DAT_00042804);
          cVar3 = *pcVar9;
          if (cVar3 == iVar6) {
            *pcVar9 = '\0';
            return;
          }
          cVar5 = bVar2 - 1;
          if (cVar3 + 4 < iVar6) {
            cVar5 = cVar3 + '\x05';
          }
          *pcVar9 = cVar5;
          return;
        }
        goto LAB_00042748;
      }
    }
    else {
      if (iVar6 == 0x34) {
LAB_00042748:
        if (-1 < ((int)((uint)bVar2 << 0x18) >> 0x1f) - ((int)((uint)bVar2 << 0x18) >> 0x18)) {
          return;
        }
        if (**(short **)(puVar8 + DAT_00042800) != 0) {
          return;
        }
        pcVar9 = *(char **)(puVar8 + DAT_00042804);
        cVar5 = *pcVar9 + -1;
        if (*pcVar9 == '\0') {
          cVar5 = bVar2 - 1;
        }
        goto LAB_00042776;
      }
      if (iVar6 < 0x35) {
        if (iVar6 == 0x30) {
LAB_000427d4:
          puVar1 = (undefined4 *)(puVar8 + DAT_00042800);
          psVar7 = (short *)(int)*(short *)*puVar1;
          if (psVar7 == (short *)0x0) {
            puVar8 = *(undefined1 **)(puVar8 + DAT_0004280c);
            *puVar8 = (char)*(short *)*puVar1;
          }
          uVar4 = 0x1c;
          goto LAB_000427e8;
        }
        if (iVar6 != 0x32) {
          return;
        }
        goto LAB_000426c8;
      }
      if (iVar6 != 0x36) {
        if (0x35 < iVar6) {
          if (iVar6 != 0x38) {
            return;
          }
          goto LAB_00042704;
        }
        goto LAB_000427ae;
      }
    }
    iVar6 = (int)((uint)bVar2 << 0x18) >> 0x18;
    if ((((int)((uint)bVar2 << 0x18) >> 0x1f) - iVar6 < 0) &&
       (**(short **)(puVar8 + DAT_00042800) == 0)) {
      cVar3 = **(char **)(puVar8 + DAT_00042804);
      cVar5 = '\0';
      if ((int)cVar3 != iVar6 + -1) {
        cVar5 = cVar3 + '\x01';
      }
      **(char **)(puVar8 + DAT_00042804) = cVar5;
    }
  }
  return;
}

