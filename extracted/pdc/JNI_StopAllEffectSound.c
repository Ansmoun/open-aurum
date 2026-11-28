// JNI_StopAllEffectSound @ 0002c69c

void JNI_StopAllEffectSound(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_r3;
  undefined4 *puVar4;
  
  iVar1 = DAT_0002c6f0;
  piVar2 = *(int **)(DAT_0002c6f0 + 0x2c6a4);
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c6f4 + 0x2c6b2);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0,*(code **)(*piVar2 + 0x10),in_r3);
    iVar3 = *(int *)(iVar1 + 0x2c6a8);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c6f8 + 0x2c6ce,DAT_0002c6fc + 0x2c6d0);
      **(int **)(DAT_0002c700 + 0x2c6da) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c6a8),iVar3);
      }
    }
  }
  return;
}

