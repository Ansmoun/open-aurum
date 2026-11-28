// createSkillEffect @ 00066b5c

void createSkillEffect(int param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  byte bVar11;
  byte bVar12;
  
  iVar10 = DAT_00066c7c;
  iVar3 = *(int *)(param_1 + 4);
  bVar1 = *(byte *)(param_1 + 0xc);
  bVar11 = *(byte *)(param_1 + 0x30);
  createSkillScreenEffect(param_1,param_2);
  iVar10 = iVar10 + 0x66b82;
  if ((iVar3 == 3) || (iVar3 == 0x14)) {
    bVar11 = 0;
  }
  iVar9 = 0;
  iVar4 = iVar3 * 0x28;
  iVar7 = iVar4 + *(int *)(iVar10 + DAT_00066c80);
  do {
    iVar8 = (int)*(char *)(iVar7 + iVar9);
    if (iVar8 < 0) {
      return;
    }
    if (iVar8 == param_2) {
      iVar8 = (int)*(short *)(iVar3 * 0x50 + *(int *)(iVar10 + DAT_00066c84) + iVar9 * 2);
      if ('\0' < *(char *)(param_1 + 0xd)) {
        iVar5 = skipMakeEffect(iVar3,iVar8);
        if (iVar5 != 0) goto LAB_00066c66;
      }
      if (iVar8 == 0x7b) {
        if (-1 < (int)((uint)bVar1 << 0x1f)) goto LAB_00066bea;
      }
      else if ((iVar8 != 0x7c) || ((int)((uint)bVar1 << 0x1f) < 0)) {
LAB_00066bea:
        iVar5 = iVar4 + *(int *)(iVar10 + DAT_00066c88);
        if (*(char *)(iVar5 + iVar9) < '\x02') {
          iVar6 = (int)*(short *)(iVar3 * 0x12 + *(int *)(iVar10 + DAT_00066c8c)) -
                  (int)*(char *)(iVar7 + iVar9);
        }
        else {
          iVar6 = getEffectTotalFrame(iVar8);
        }
        iVar8 = createEffectObject(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),
                                   *(undefined1 *)(iVar4 + *(int *)(iVar10 + DAT_00066c90) + iVar9),
                                   (int)(char)bVar1,iVar8,iVar6);
        if (iVar8 < 0) {
          return;
        }
        bVar2 = *(byte *)(iVar5 + iVar9);
        bVar12 = bVar2 & 1;
        if ((bVar2 & 1) == 0) {
          *(int *)(param_1 + ((char)bVar11 + 0xc) * 4 + 4) = iVar8;
          if ((char)bVar11 != 9) {
            bVar12 = bVar11 + 1;
          }
          *(byte *)(param_1 + 0x30) = bVar12;
          bVar11 = bVar12;
        }
      }
    }
LAB_00066c66:
    iVar9 = iVar9 + 1;
    if (iVar9 == 0x28) {
      return;
    }
  } while( true );
}

