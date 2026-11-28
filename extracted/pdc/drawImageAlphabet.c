// drawImageAlphabet @ 00070998

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000709d0) */
/* WARNING: Removing unreachable block (ram,0x000709d0) */

void drawImageAlphabet(char *param_1,int param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 param_5,undefined1 param_6,undefined4 param_7,int param_8)

{
  int iVar1;
  undefined4 uVar2;
  size_t sVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  int local_3c;
  undefined4 local_20;
  int local_1c [2];
  
  local_20 = param_3;
  local_1c[0] = param_2;
  iVar1 = GRP_GetScale();
  uVar2 = GRP_GetAlpha();
  sVar3 = strlen(param_1);
  iVar8 = DAT_00070a9c + 0x709cc;
  switch(param_7) {
  case 0:
    uVar10 = *(undefined4 *)(*(int *)(iVar8 + DAT_00070aa0) + 0x28);
    goto LAB_000709e6;
  case 1:
    uVar10 = *(undefined4 *)(*(int *)(iVar8 + DAT_00070aa0) + 0x2c);
LAB_000709e6:
    uVar7 = 0xe;
    iVar9 = 0xc;
    break;
  case 2:
    uVar7 = 8;
    iVar9 = 8;
    uVar10 = *(undefined4 *)(*(int *)(iVar8 + DAT_00070aa0) + 0x48);
    break;
  case 3:
    uVar7 = 0xb;
    iVar9 = 8;
    uVar10 = *(undefined4 *)(*(int *)(iVar8 + DAT_00070aa4) + 0x34);
    break;
  default:
    uVar7 = 0;
    iVar9 = 0;
    uVar10 = 0;
  }
  iVar8 = __divsi3(param_8 * iVar1,10);
  iVar4 = __divsi3(iVar9 * iVar1,10);
  iVar4 = iVar9 + iVar4 + param_8 + iVar8;
  GRP_SetAlign(local_1c,&local_20,sVar3 * iVar4 - (param_8 + iVar8),uVar7,param_4);
  local_3c = 0;
  for (iVar8 = 0; iVar8 < (int)sVar3; iVar8 = iVar8 + 1) {
    GRP_SetAlpha(uVar2);
    GRP_SetScale(iVar1);
    iVar5 = 0;
    if (iVar8 != 0) {
      iVar5 = iVar4;
    }
    local_3c = local_3c + iVar5;
    uVar6 = (byte)param_1[iVar8] - 0x41 & 0xff;
    if (uVar6 < 0x1a) {
      GRP_DrawSubImageEX(local_3c + local_1c[0],local_20,iVar9,uVar7,uVar10,iVar9 * uVar6,0,0,
                         param_5,param_6);
    }
  }
  return;
}

