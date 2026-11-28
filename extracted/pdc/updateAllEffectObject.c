// updateAllEffectObject @ 00077060

void updateAllEffectObject(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  
  iVar6 = DAT_00077148 + 0x7706c;
  iVar7 = 0;
  piVar8 = *(int **)(iVar6 + DAT_0007714c);
  while( true ) {
    iVar2 = *piVar8;
    if (iVar2 <= iVar7) {
      if (**(char **)(iVar6 + DAT_00077154) != '\0') {
        iVar7 = 0;
        **(char **)(iVar6 + DAT_00077154) = '\0';
        piVar5 = *(int **)(iVar6 + DAT_00077150);
        piVar1 = piVar5;
        while (iVar7 < iVar2) {
          iVar7 = iVar7 + 1;
          for (piVar3 = piVar5 + iVar7; piVar3 != piVar5 + iVar2; piVar3 = piVar3 + 1) {
            iVar6 = *piVar3;
            if (*(int *)(*piVar1 + 8) < *(int *)(iVar6 + 8)) {
              *piVar3 = *piVar1;
              *piVar1 = iVar6;
            }
          }
          piVar1 = piVar1 + 1;
        }
        iVar6 = 0;
        piVar1 = piVar5;
        while ((iVar6 < iVar2 && (iVar7 = *piVar1, piVar1 = piVar1 + 1, -1 < *(int *)(iVar7 + 8))))
        {
          iVar6 = iVar6 + 1;
        }
        *piVar8 = iVar6;
        iVar7 = 0;
        piVar8 = piVar5;
        while (iVar7 < iVar6) {
          iVar7 = iVar7 + 1;
          for (piVar1 = piVar5 + iVar7; piVar1 != piVar5 + iVar6; piVar1 = piVar1 + 1) {
            iVar2 = *piVar1;
            if (*(int *)(iVar2 + 8) < *(int *)(*piVar8 + 8)) {
              *piVar1 = *piVar8;
              *piVar8 = iVar2;
            }
          }
          piVar8 = piVar8 + 1;
        }
      }
      return;
    }
    iVar2 = *(int *)(*(int *)(iVar6 + DAT_00077150) + iVar7 * 4);
    if (iVar2 == 0) break;
    iVar4 = *(int *)(iVar2 + 0x24) + 1;
    *(int *)(iVar2 + 0x24) = iVar4;
    if (*(int *)(iVar2 + 0x28) <= iVar4) {
      freeEffectImage(iVar2);
      iVar4 = DAT_00077154;
      *(undefined4 *)(iVar2 + 8) = 0xffffffff;
      **(undefined1 **)(iVar6 + iVar4) = 1;
    }
    iVar7 = iVar7 + 1;
  }
  return;
}

