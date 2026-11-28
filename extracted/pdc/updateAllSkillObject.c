// updateAllSkillObject @ 0007b990

void updateAllSkillObject(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  
  iVar7 = DAT_0007ba5c + 0x7b99c;
  piVar8 = *(int **)(iVar7 + DAT_0007ba60);
  iVar9 = 0;
  iVar5 = *piVar8;
  while( true ) {
    iVar2 = *piVar8;
    if (iVar2 <= iVar9) {
      if (**(char **)(iVar7 + DAT_0007ba68) != '\0') {
        **(char **)(iVar7 + DAT_0007ba68) = '\0';
        puVar3 = *(undefined4 **)(iVar7 + DAT_0007ba64);
        puVar6 = puVar3;
        for (iVar7 = 0; iVar7 < iVar2; iVar7 = iVar7 + 1) {
          if (*(int *)*puVar6 < 0) {
            for (puVar1 = puVar3 + iVar7 + 1; puVar1 != puVar3 + iVar2; puVar1 = puVar1 + 1) {
              piVar4 = (int *)*puVar1;
              if (*(int *)*puVar6 < *piVar4) {
                *puVar1 = (int *)*puVar6;
                *puVar6 = piVar4;
              }
            }
          }
          puVar6 = puVar6 + 1;
        }
        for (iVar7 = 0; iVar7 < iVar5; iVar7 = iVar7 + 1) {
          if (*(int *)*puVar3 < 0) {
            iVar9 = *piVar8;
            *puVar3 = 0;
            *piVar8 = iVar9 + -1;
          }
          puVar3 = puVar3 + 1;
        }
      }
      return;
    }
    puVar6 = *(undefined4 **)(*(int *)(iVar7 + DAT_0007ba64) + iVar9 * 4);
    if (puVar6 == (undefined4 *)0x0) break;
    puVar6[10] = puVar6[10] + 1;
    updateSkill(puVar6);
    iVar2 = DAT_0007ba68;
    if ((int)puVar6[0xb] <= (int)puVar6[10]) {
      *puVar6 = 0xffffffff;
      **(undefined1 **)(iVar7 + iVar2) = 1;
    }
    iVar9 = iVar9 + 1;
  }
  return;
}

