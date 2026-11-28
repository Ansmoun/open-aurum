// createEffectObject @ 00076c64

undefined8
createEffectObject(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4,
                  undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int *piVar6;
  
  iVar1 = DAT_00076ce0;
  iVar2 = 0;
  piVar6 = (int *)(*(int *)(DAT_00076cdc + 0x76c70) + 8);
  do {
    if (*piVar6 < 0) {
      puVar5 = (undefined4 *)(*(int *)(DAT_00076cdc + 0x76c70) + iVar2 * 0x2c);
      puVar5[2] = iVar2;
      uVar4 = 0xffffffff;
      iVar2 = **(int **)(iVar1 + 0x76c8a);
      if (-1 < iVar2) {
        iVar3 = *(int *)(DAT_00076ce4 + 0x76cac);
        **(int **)(iVar1 + 0x76c8a) = iVar2 + 1;
        *(undefined4 **)(iVar2 * 4 + iVar3) = puVar5;
        uVar4 = 0xffffffff;
        if (iVar2 + 1 < 0x21) {
          *(undefined1 *)((int)puVar5 + 5) = param_4;
          *(undefined1 *)(puVar5 + 1) = param_3;
          *puVar5 = param_5;
          puVar5[3] = param_1;
          puVar5[4] = param_2;
          puVar5[9] = 0xffffffff;
          puVar5[10] = param_6;
          loadEffectImage(puVar5);
          uVar4 = puVar5[2];
        }
      }
      goto LAB_00076cd8;
    }
    iVar2 = iVar2 + 1;
    piVar6 = piVar6 + 0xb;
  } while (iVar2 != 0x20);
  uVar4 = 0xffffffff;
LAB_00076cd8:
  return CONCAT44(param_1,uVar4);
}

