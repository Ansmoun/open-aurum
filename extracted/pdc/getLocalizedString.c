// getLocalizedString @ 0002cc74

int getLocalizedString(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  char *__src;
  size_t __n;
  int iVar3;
  int iVar4;
  int *piVar5;
  char *__dest;
  int iVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int *piVar9;
  
  iVar6 = DAT_0002cd88;
  piVar5 = *(int **)(DAT_0002cd88 + 0x2cc80);
  if (piVar5 == (int *)0x0) {
    __android_log_print(4,DAT_0002cd8c + 0x2cc8e,DAT_0002cd90 + 0x2cc90,param_1);
    iVar4 = 0;
  }
  else {
    puVar7 = *(undefined4 **)(DAT_0002cd94 + 0x2cca2);
    (**(code **)(*piVar5 + 0x10))(piVar5,puVar7,0);
    iVar3 = *(int *)(iVar6 + 0x2cc84);
    iVar4 = 0;
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar7 + 0x1c4))
                        ((int *)*puVar7,iVar3,DAT_0002cd98 + 0x2ccc2,DAT_0002cd9c + 0x2ccc4);
      piVar5 = *(int **)(DAT_0002cda0 + 0x2ccce);
      iVar4 = *(int *)(DAT_0002cda4 + 0x2ccd0);
      puVar8 = (undefined4 *)(DAT_0002cda8 + 0x2ccd6);
      *piVar5 = iVar3;
      piVar9 = (int *)*puVar8;
      if (iVar3 != 0) {
        uVar1 = (**(code **)(*(int *)*puVar7 + 0x29c))((int *)*puVar7,param_1);
        uVar2 = (**(code **)(*(int *)*puVar7 + 0x1c8))
                          ((int *)*puVar7,*(undefined4 *)(iVar6 + 0x2cc84),*piVar5,uVar1);
        iVar6 = 0;
        (**(code **)(*(int *)*puVar7 + 0x5c))((int *)*puVar7,uVar1);
        __src = (char *)(**(code **)(*(int *)*puVar7 + 0x2e0))((int *)*puVar7,uVar2,0);
        __n = (**(code **)(*(int *)*puVar7 + 0x2ac))((int *)*puVar7,uVar2);
        if (*piVar9 < 7) {
          iVar6 = *piVar9 + 1;
        }
        *piVar9 = iVar6;
        __dest = (char *)(iVar4 + iVar6 * 0x800);
        memset(__dest,0,0x800);
        strncpy(__dest,__src,__n);
        piVar5 = (int *)*puVar7;
        *(undefined1 *)(iVar4 + iVar6 * 0x800 + __n) = 0;
        (**(code **)(*piVar5 + 0x300))(piVar5,uVar2,__src,2);
        (**(code **)(*(int *)*puVar7 + 0x5c))((int *)*puVar7,uVar2);
      }
      iVar4 = iVar4 + *piVar9 * 0x800;
    }
  }
  return iVar4;
}

