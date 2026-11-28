// GL_SetClip @ 0007cce8

void GL_SetClip(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = DAT_0007cd80 + 0x7ccf6;
  iVar7 = **(int **)(iVar5 + DAT_0007cd84);
  uVar3 = **(undefined4 **)(iVar5 + DAT_0007cd88);
  uVar1 = __divsi3(iVar7 * param_1,uVar3);
  piVar6 = *(int **)(iVar5 + DAT_0007cd8c);
  iVar8 = *piVar6;
  uVar4 = **(undefined4 **)(iVar5 + DAT_0007cd90);
  iVar2 = __divsi3(iVar8 * param_2,uVar4);
  uVar3 = __divsi3(iVar7 * param_3,uVar3);
  iVar7 = __divsi3(iVar8 * param_4,uVar4);
  glEnable(DAT_0007cd94);
  glScissor(uVar1,(*piVar6 - iVar2) - iVar7,uVar3,iVar7);
  if (**(int **)(iVar5 + DAT_0007cd98) <= param_3) {
    if (**(int **)(iVar5 + DAT_0007cd9c) <= param_4) {
      glDisable(DAT_0007cd94);
    }
  }
  return;
}

