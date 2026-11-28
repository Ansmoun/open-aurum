// drawTextImage @ 000722cc

void drawTextImage(char *param_1,undefined4 param_2,int param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  size_t sVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_38;
  int local_34;
  
  GL_GetFontType();
  uVar2 = GL_GetFontSize();
  piVar5 = *(int **)(DAT_000723bc + 0x722ec);
  if (**(int **)(DAT_000723b8 + 0x722ea) <= *piVar5) {
    GL_DrawDataMultiString(param_1,param_2,param_3,0,param_4);
    return;
  }
  sVar3 = strlen(param_1);
  iVar8 = 0;
  local_34 = 0;
  iVar6 = 0;
  iVar7 = 0;
  do {
    iVar4 = GL_GetSubStringWidth(param_1,iVar7,iVar6 - iVar7,uVar2,1);
    local_38 = 2;
    if ((param_4 < iVar4) || (local_38 = 1, (int)sVar3 <= iVar6)) {
LAB_0007233a:
      if (**(int **)(DAT_000723c0 + 0x72342) <= local_34) {
        GL_DrawDataString(param_1,param_2,param_3 + iVar8 * 0xf,0);
        iVar8 = iVar8 + 1;
      }
      local_34 = local_34 + 1;
      if (*piVar5 <= iVar8) {
        return;
      }
      if (local_38 == 1) {
        return;
      }
      for (; (iVar6 < (int)sVar3 &&
             (((cVar1 = param_1[iVar6], cVar1 == '\n' || (cVar1 == ' ')) || (cVar1 == '|'))));
          iVar6 = iVar6 + 1) {
      }
      iVar7 = iVar6;
    }
    else if ((param_1[iVar6] == '|') || (param_1[iVar6] == '\n')) {
      local_38 = 3;
      goto LAB_0007233a;
    }
    iVar6 = iVar6 + (uint)((byte)(param_1[iVar6] + 0x50U) < 0x19) + 1;
  } while( true );
}

