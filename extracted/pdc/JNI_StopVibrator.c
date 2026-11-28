// JNI_StopVibrator @ 0002c9d8

void JNI_StopVibrator(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_r3;
  undefined4 *puVar4;
  
  iVar1 = DAT_0002ca2c;
  piVar2 = *(int **)(DAT_0002ca2c + 0x2c9e0);
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002ca30 + 0x2c9ee);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0,*(code **)(*piVar2 + 0x10),in_r3);
    iVar3 = *(int *)(iVar1 + 0x2c9e4);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002ca34 + 0x2ca0a,DAT_0002ca38 + 0x2ca0c);
      **(int **)(DAT_0002ca3c + 0x2ca16) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c9e4),iVar3);
      }
    }
  }
  return;
}

