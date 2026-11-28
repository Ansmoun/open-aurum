// setLoadType @ 00032884

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003289c) */
/* WARNING: Removing unreachable block (ram,0x0003289c) */

void setLoadType(undefined4 param_1)

{
  undefined4 uVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  int iVar4;
  
  iVar4 = DAT_0003291c + 0x32890;
  **(undefined1 **)(iVar4 + DAT_00032920) = 0;
  **(undefined4 **)(iVar4 + DAT_00032924) = param_1;
  switch(param_1) {
  case 0:
    uVar2 = 8;
    puVar3 = *(undefined1 **)(iVar4 + DAT_00032928);
    break;
  case 1:
    **(undefined1 **)(iVar4 + DAT_0003292c) = 1;
    freeOpenImgs();
    initGamePlaying();
    setGamePlayStatus(2);
    setGameStatusGamePlaying(0);
    uVar1 = 0;
    **(undefined1 **)(iVar4 + DAT_00032928) = 7;
    goto LAB_00032900;
  case 2:
    **(undefined1 **)(iVar4 + DAT_0003292c) = 1;
    freeOpenImgs();
    initGamePlaying();
    clearFieldAllUnit(1);
    clearAllUiEffects();
    freeObject();
    setGamePlayStatus(2);
    setGameStatusGamePlaying(0);
    uVar1 = 1;
LAB_00032900:
    setGameReadyStatus(uVar1);
    **(undefined1 **)(iVar4 + DAT_00032930) = 1;
    return;
  case 3:
    uVar2 = 6;
    puVar3 = *(undefined1 **)(iVar4 + DAT_00032928);
    break;
  default:
    goto switchD_0003289c_default;
  }
  *puVar3 = uVar2;
switchD_0003289c_default:
  setGamePlayStatus(3);
  return;
}

