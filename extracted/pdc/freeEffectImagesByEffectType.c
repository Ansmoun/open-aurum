// freeEffectImagesByEffectType @ 00076f60

void freeEffectImagesByEffectType(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int local_38 [8];
  int iStack_18;
  
  iVar10 = DAT_00077020;
  memset(local_38,0,0x20);
  iVar10 = iVar10 + 0x76f78;
  iVar4 = *(int *)(iVar10 + DAT_00077024);
  iVar11 = param_1 * 0x20 + iVar4;
  iVar2 = 0;
  do {
    iVar7 = iVar2 + 4;
    *(undefined4 *)((int)local_38 + iVar2) = *(undefined4 *)(iVar11 + iVar2);
    iVar2 = iVar7;
  } while (iVar7 != 0x20);
  iVar2 = 0;
  iVar7 = **(int **)(iVar10 + DAT_00077028);
  puVar1 = *(undefined4 **)(iVar10 + DAT_0007702c);
  do {
    if (iVar7 <= iVar2) {
      piVar8 = local_38;
      do {
        iVar2 = *piVar8;
        piVar8 = piVar8 + 1;
        if (-1 < iVar2) {
          iVar2 = iVar2 * 4;
          iVar4 = *(int *)(iVar10 + DAT_00077030);
          if (*(int *)(iVar2 + iVar4) != 0) {
            GL_DestroyTexture();
            *(undefined4 *)(iVar2 + iVar4) = 0;
          }
        }
      } while (piVar8 != &iStack_18);
      **(undefined4 **)(iVar10 + DAT_00077034) = 0;
      return;
    }
    piVar8 = (int *)*puVar1;
    puVar1 = puVar1 + 1;
    iVar5 = *piVar8;
    if (iVar5 == param_1) {
      return;
    }
    iVar9 = 0;
    do {
      iVar6 = 0;
      do {
        iVar3 = *(int *)(iVar11 + iVar6);
        if (iVar3 < 0) break;
        if (*(int *)(iVar4 + iVar5 * 0x20 + iVar9) == iVar3) {
          *(undefined4 *)((int)local_38 + iVar9) = 0xffffffff;
        }
        iVar6 = iVar6 + 4;
      } while (iVar6 != 0x20);
      iVar9 = iVar9 + 4;
    } while (iVar9 != 0x20);
    iVar2 = iVar2 + 1;
  } while( true );
}

