// JNI_GetANSIMultiTextHeight @ 0002bd00

undefined4
JNI_GetANSIMultiTextHeight(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  size_t sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 local_30;
  
  iVar1 = DAT_0002bdc4;
  piVar2 = *(int **)(DAT_0002bdc4 + 0x2bd0c);
  if (piVar2 == (int *)0x0) {
    __android_log_print(4,DAT_0002bdc8 + 0x2bd20,DAT_0002bdcc + 0x2bd22,param_1);
  }
  else {
    puVar7 = *(undefined4 **)(DAT_0002bdd0 + 0x2bd32);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar7,0);
    iVar6 = *(int *)(iVar1 + 0x2bd10);
    if (iVar6 != 0) {
      iVar6 = (**(code **)(*(int *)*puVar7 + 0x1c4))
                        ((int *)*puVar7,iVar6,DAT_0002bdd4 + 0x2bd50,DAT_0002bdd8 + 0x2bd52);
      piVar2 = *(int **)(DAT_0002bddc + 0x2bd58);
      *piVar2 = iVar6;
      if (iVar6 == 0) {
        return local_30;
      }
      sVar3 = strlen(param_1);
      uVar4 = (**(code **)(*(int *)*puVar7 + 0x2c0))((int *)*puVar7,sVar3);
      (**(code **)(*(int *)*puVar7 + 0x340))((int *)*puVar7,uVar4,0,sVar3,param_1);
      uVar5 = (**(code **)(*(int *)*puVar7 + 0x204))
                        ((int *)*puVar7,*(undefined4 *)(iVar1 + 0x2bd10),*piVar2,uVar4,param_2,
                         param_3,param_4);
      (**(code **)(*(int *)*puVar7 + 0x5c))((int *)*puVar7,uVar4);
      return uVar5;
    }
  }
  return 0xffffffff;
}

