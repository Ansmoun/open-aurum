// freeEffectImage @ 00076d70

void freeEffectImage(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int local_38 [8];
  int iStack_18;
  
  iVar11 = DAT_00076e68 + 0x76d7c;
  iVar1 = getWeaponEffectDataIndex();
  if (-1 < iVar1) {
    iVar7 = 0;
    do {
      iVar4 = (int)*(short *)(iVar1 * 0x52 + *(int *)(iVar11 + DAT_00076e6c) + iVar7);
      if (iVar4 < 0) break;
      if (iVar4 == *param_1) {
        return;
      }
      iVar7 = iVar7 + 2;
    } while (iVar7 != 0x52);
  }
  memset(local_38,0,0x20);
  iVar7 = *param_1;
  iVar4 = *(int *)(iVar11 + DAT_00076e70);
  iVar12 = iVar7 * 0x20 + iVar4;
  iVar1 = 0;
  do {
    iVar8 = iVar1 + 4;
    *(undefined4 *)((int)local_38 + iVar1) = *(undefined4 *)(iVar12 + iVar1);
    iVar1 = iVar8;
  } while (iVar8 != 0x20);
  iVar1 = 0;
  iVar8 = **(int **)(iVar11 + DAT_00076e74);
  puVar2 = *(undefined4 **)(iVar11 + DAT_00076e78);
  do {
    if (iVar8 <= iVar1) {
      piVar9 = local_38;
      do {
        iVar1 = *piVar9;
        piVar9 = piVar9 + 1;
        if (-1 < iVar1) {
          iVar1 = iVar1 * 4;
          iVar7 = *(int *)(iVar11 + DAT_00076e7c);
          if (*(int *)(iVar1 + iVar7) != 0) {
            GL_DestroyTexture();
            *(undefined4 *)(iVar1 + iVar7) = 0;
          }
        }
      } while (piVar9 != &iStack_18);
      **(undefined4 **)(iVar11 + DAT_00076e80) = 0;
      return;
    }
    piVar9 = (int *)*puVar2;
    puVar2 = puVar2 + 1;
    iVar5 = *piVar9;
    if (piVar9[2] != param_1[2]) {
      if (iVar5 == iVar7) {
        return;
      }
      iVar10 = 0;
      do {
        iVar6 = 0;
        do {
          iVar3 = *(int *)(iVar12 + iVar6);
          if (iVar3 < 0) break;
          if (*(int *)(iVar4 + iVar5 * 0x20 + iVar10) == iVar3) {
            *(undefined4 *)((int)local_38 + iVar10) = 0xffffffff;
          }
          iVar6 = iVar6 + 4;
        } while (iVar6 != 0x20);
        iVar10 = iVar10 + 4;
      } while (iVar10 != 0x20);
    }
    iVar1 = iVar1 + 1;
  } while( true );
}

