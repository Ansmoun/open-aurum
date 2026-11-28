// drawImageNumber @ 0007084c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00070884) */
/* WARNING: Removing unreachable block (ram,0x00070884) */

void drawImageNumber(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                    undefined4 param_5,undefined1 param_6,undefined4 param_7,int param_8)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r1;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 uVar11;
  int local_48;
  undefined4 local_44;
  undefined4 local_20;
  int local_1c [2];
  
  local_20 = param_3;
  local_1c[0] = param_2;
  iVar2 = GRP_GetScale();
  uVar3 = GRP_GetAlpha();
  iVar4 = getNumberWidthCount(param_1);
  iVar7 = DAT_0007098c + 0x70880;
  switch(param_7) {
  case 0:
    iVar6 = 8;
    uVar8 = 9;
    uVar9 = *(undefined4 *)(*(int *)(iVar7 + DAT_00070990) + 0x3c);
    break;
  default:
    uVar8 = 0;
    iVar6 = 0;
    uVar9 = 0;
    break;
  case 3:
    iVar6 = 0xe;
    uVar8 = 0x11;
    uVar9 = *(undefined4 *)(*(int *)(iVar7 + DAT_00070994) + 4);
    break;
  case 5:
    iVar6 = 4;
    uVar8 = 7;
    uVar9 = *(undefined4 *)(*(int *)(iVar7 + DAT_00070994) + 0x30);
    break;
  case 6:
    iVar6 = 0x15;
    uVar8 = 0x14;
    uVar9 = *(undefined4 *)(*(int *)(iVar7 + DAT_00070994) + 8);
    break;
  case 7:
    iVar6 = 5;
    uVar8 = 7;
    uVar9 = *(undefined4 *)(*(int *)(iVar7 + DAT_00070994) + 0x2c);
    break;
  case 8:
    iVar6 = 6;
    uVar8 = 7;
    uVar9 = *(undefined4 *)(*(int *)(iVar7 + DAT_00070994) + 0x28);
  }
  iVar7 = __divsi3(param_8 * iVar2,10);
  param_8 = param_8 + iVar7;
  iVar7 = __divsi3(iVar6 * iVar2,10);
  iVar10 = iVar4 * (iVar6 + iVar7 + param_8) - param_8;
  GRP_SetAlign(local_1c,&local_20,iVar10,uVar8,param_4);
  local_1c[0] = local_1c[0] + iVar10;
  local_48 = 0;
  local_44 = param_1;
  for (iVar10 = 0; iVar10 < iVar4; iVar10 = iVar10 + 1) {
    GRP_SetAlpha(uVar3);
    GRP_SetScale(iVar2);
    uVar1 = local_20;
    iVar5 = param_8;
    if (iVar10 == 0) {
      iVar5 = 0;
    }
    local_48 = local_48 + iVar6 + iVar7 + iVar5;
    iVar5 = local_1c[0] - local_48;
    uVar11 = uVar9;
    __aeabi_idivmod(local_44,10,local_48,local_20,uVar9);
    GRP_DrawSubImageEX(iVar5,uVar1,iVar6,uVar8,uVar11,iVar6 * extraout_r1,0,0,param_5,param_6);
    local_44 = __divsi3(local_44,10);
  }
  return;
}

