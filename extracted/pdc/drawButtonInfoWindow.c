// drawButtonInfoWindow @ 00039b9c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00039c04) */
/* WARNING: Removing unreachable block (ram,0x00039c04) */

void drawButtonInfoWindow(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int local_38 [4];
  int local_28 [5];
  
  memset(local_38,0,0x10);
  memset(local_28,0,0x10);
  iVar6 = 0xac;
  if (param_3 != 0) {
    iVar6 = 0xe0;
  }
  drawGameUIBox(param_1,param_2,0x118,iVar6,0,0);
  iVar1 = getActionPopupType();
  if (-1 < iVar1) {
    iVar4 = *(int *)(DAT_00039cdc + 0x39bea);
    iVar2 = (int)*(char *)(iVar1 * 4 + iVar4);
    if (0 < iVar2) {
      if (iVar2 - 1U < 4) {
        iVar6 = param_2 + iVar6;
        switch(iVar2) {
        case 1:
          local_38[0] = param_1 + 100;
          local_28[0] = iVar6 + -0x22;
          break;
        case 2:
          local_38[0] = param_1 + 0x32;
          local_28[0] = iVar6 + -0x22;
          local_38[1] = param_1 + 0x96;
          local_28[1] = iVar6 + -0x22;
          break;
        case 3:
          local_38[0] = param_1 + 0x11;
          local_28[0] = iVar6 + -0x22;
          local_38[1] = param_1 + 100;
          local_28[1] = local_28[0];
          local_38[2] = param_1 + 0xb7;
          local_28[2] = local_28[0];
          break;
        case 4:
          local_38[0] = param_1 + 0x32;
          local_28[0] = iVar6 + -0x3f;
          local_38[1] = param_1 + 0x96;
          local_28[1] = iVar6 + -0x3f;
          local_38[2] = param_1 + 0x32;
          local_28[2] = iVar6 + -0x22;
          local_38[3] = param_1 + 0x96;
          local_28[3] = iVar6 + -0x22;
        }
      }
      piVar7 = local_38;
      iVar6 = 0;
      iVar8 = *(int *)(DAT_00039ce0 + 0x39c6a);
      do {
        iVar5 = *piVar7;
        piVar7 = piVar7 + 1;
        iVar3 = local_28[iVar6];
        GRP_DrawImage(*(undefined4 *)(iVar8 + 0xc0),iVar5,iVar3,0,0);
        GRP_SetColor(DAT_00039ce4);
        iVar6 = iVar6 + 1;
        GL_DrawString(*(char *)(iVar4 + iVar1 * 4 + iVar6) * 0x20 + *(int *)(DAT_00039ce8 + 0x39ca2)
                      ,iVar5 + 0x28,iVar3 + 0xc,4);
      } while (iVar6 < iVar2);
      if (param_3 != 0) {
        GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_00039cec + 0x39cc6) + 0x44),param_1 + 0xff,
                      param_2 + 8,0,1);
      }
    }
  }
  return;
}

