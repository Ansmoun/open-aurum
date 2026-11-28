// drawButtonInfoWindow2 @ 00039cf0

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00039d42) */
/* WARNING: Removing unreachable block (ram,0x00039d42) */

void drawButtonInfoWindow2(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int local_38 [4];
  int local_28 [5];
  
  memset(local_38,0,0x10);
  memset(local_28,0,0x10);
  iVar7 = 0xac;
  if (param_3 != 0) {
    iVar7 = 0x108;
  }
  iVar1 = getActionPopupType();
  if (-1 < iVar1) {
    iVar4 = *(int *)(DAT_00039df4 + 0x39d28);
    iVar2 = (int)*(char *)(iVar1 * 4 + iVar4);
    if (0 < iVar2) {
      if (iVar2 - 1U < 4) {
        param_2 = param_2 + iVar7;
        switch(iVar2) {
        case 1:
          local_38[0] = param_1 + 0x50;
          local_28[0] = param_2 + -0x22;
          break;
        case 2:
          local_38[0] = param_1 + 0x1e;
          local_28[0] = param_2 + -0x22;
          local_38[1] = param_1 + 0x82;
          local_28[1] = param_2 + -0x22;
          break;
        case 3:
          local_38[0] = param_1 + 0x1e;
          local_28[0] = param_2 + -0x3f;
          local_38[1] = param_1 + 0x82;
          local_28[1] = param_2 + -0x3f;
          local_38[2] = param_1 + 0x1e;
          local_28[2] = param_2 + -0x22;
          break;
        case 4:
          local_38[0] = param_1 + 0x1e;
          local_28[0] = param_2 + -0x3f;
          local_38[1] = param_1 + 0x82;
          local_28[1] = param_2 + -0x3f;
          local_38[2] = param_1 + 0x1e;
          local_28[2] = param_2 + -0x22;
          local_38[3] = param_1 + 0x82;
          local_28[3] = param_2 + -0x22;
        }
      }
      piVar6 = local_38;
      iVar7 = 0;
      iVar8 = *(int *)(DAT_00039df8 + 0x39da6);
      do {
        iVar5 = *piVar6;
        piVar6 = piVar6 + 1;
        iVar3 = local_28[iVar7];
        GRP_DrawImage(*(undefined4 *)(iVar8 + 0xc0),iVar5,iVar3,0,0);
        GRP_SetColor(DAT_00039dfc);
        iVar7 = iVar7 + 1;
        GL_DrawString(*(char *)(iVar4 + iVar1 * 4 + iVar7) * 0x20 + *(int *)(DAT_00039e00 + 0x39dda)
                      ,iVar5 + 0x28,iVar3 + 0xc,4);
      } while (iVar7 < iVar2);
    }
  }
  return;
}

