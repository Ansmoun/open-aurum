// GL_SetCurrentBuffer @ 0007e1f0

void GL_SetCurrentBuffer(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  
  iVar3 = DAT_0007e260;
  iVar5 = DAT_0007e258 + 0x7e1fc;
  piVar6 = *(int **)(iVar5 + DAT_0007e25c);
  *piVar6 = param_2;
  iVar4 = DAT_0007e264;
  piVar7 = *(int **)(iVar5 + iVar3);
  *piVar7 = param_3;
  **(int **)(iVar5 + iVar4) = param_2 >> 1;
  **(int **)(iVar5 + DAT_0007e268) = param_3 >> 1;
  if (param_1 == 1) {
    iVar3 = DAT_0007e278;
  }
  else {
    if (param_1 != 2) {
      if (param_1 != 0) {
        return;
      }
      glBindFramebufferOES(DAT_0007e26c,0);
      iVar1 = *piVar6;
      iVar2 = *piVar7;
      iVar3 = **(int **)(iVar5 + DAT_0007e270);
      iVar4 = **(int **)(iVar5 + DAT_0007e274);
      goto LAB_0007e252;
    }
    iVar3 = DAT_0007e27c;
  }
  glBindFramebufferOES(DAT_0007e26c,**(undefined4 **)(iVar5 + iVar3));
  iVar1 = *piVar6;
  iVar2 = *piVar7;
  iVar3 = iVar1;
  iVar4 = iVar2;
LAB_0007e252:
  GL_Init(iVar1,iVar2,iVar3,iVar4);
  return;
}

