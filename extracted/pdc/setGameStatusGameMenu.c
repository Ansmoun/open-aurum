// setGameStatusGameMenu @ 00039eac

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00039ed2) */
/* WARNING: Removing unreachable block (ram,0x00039ed2) */

undefined8 setGameStatusGameMenu(int param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  short *psVar7;
  undefined4 uVar8;
  int iVar9;
  
  iVar9 = DAT_0003a0e4 + 0x39eb8;
  **(int **)(iVar9 + DAT_0003a0e8) = param_1;
  **(undefined4 **)(iVar9 + DAT_0003a0ec) = 0xffffffff;
  **(undefined1 **)(iVar9 + DAT_0003a0f0) = 0xff;
  iVar3 = DAT_0003a118;
  switch(param_1) {
  case 1:
    uVar2 = *(undefined4 *)(iVar9 + DAT_0003a0f4);
    iVar3 = DAT_0003a0f8 + 0x39f0e;
    goto LAB_00039f2c;
  case 3:
    createImage(*(undefined4 *)(iVar9 + DAT_0003a0f4),DAT_0003a0fc + 0x39f18);
    **(undefined2 **)(iVar9 + DAT_0003a100) = 0;
    break;
  case 4:
    uVar2 = *(undefined4 *)(iVar9 + DAT_0003a0f4);
    iVar3 = DAT_0003a104 + 0x39f2e;
LAB_00039f2c:
    createImage(uVar2,iVar3);
    **(undefined2 **)(iVar9 + DAT_0003a100) = 0;
    setLogoStatus();
    break;
  case 6:
    setPopupType(0);
    GRP_SetScaleType(0);
    if (**(char **)(iVar9 + DAT_0003a108) != '\0') {
      BGM_StopMusic();
      play(0,1);
    }
    **(undefined1 **)(iVar9 + DAT_0003a10c) = 0;
    setProcessTime();
    break;
  case 7:
    puVar5 = *(undefined1 **)(iVar9 + DAT_0003a10c);
    *puVar5 = 0;
    psVar7 = *(short **)(iVar9 + DAT_0003a110);
    if (((-1 < *psVar7) || (-1 < psVar7[1])) || (-1 < psVar7[2])) {
      *puVar5 = 1;
    }
    **(undefined1 **)(iVar9 + DAT_0003a114) = 0;
    pcVar1 = (char *)getStartDataP();
    if (*pcVar1 == '\0') {
      puVar5 = (undefined1 *)getStartDataP();
      *puVar5 = 1;
      connectNetwork(0);
    }
    break;
  case 8:
  case 9:
  case 10:
  case 0xb:
    puVar5 = *(undefined1 **)(iVar9 + DAT_0003a10c);
    *puVar5 = 0;
    **(undefined1 **)(iVar9 + iVar3) = 0;
    if (param_1 == 9) {
      *puVar5 = **(undefined1 **)(iVar9 + DAT_0003a11c);
    }
    **(undefined1 **)(iVar9 + DAT_0003a120) = 1;
    break;
  case 0xc:
    setBoxUIInfo(**(int **)(iVar9 + DAT_0003a124) + -0x8c,**(int **)(iVar9 + DAT_0003a128) + -0x78,
                 0x118,0xf0,param_1,param_2,param_3);
    uVar2 = getBoxUIInfo();
    uVar8 = 5;
    param_1 = 5;
    uVar4 = 0xdc;
    uVar6 = 0x1c;
    goto LAB_0003a054;
  case 0x10:
    setBoxUIInfo(**(int **)(iVar9 + DAT_0003a124) + -0x67,**(int **)(iVar9 + DAT_0003a128) + -0x54,
                 0xcf,0xc2,param_1,param_2,param_3);
    uVar2 = getBoxUIInfo();
    param_1 = 8;
    uVar4 = 0x93;
    uVar6 = 0x20;
    uVar8 = 3;
    goto LAB_0003a0b2;
  case 0x13:
    setBoxUIInfo(**(int **)(iVar9 + DAT_0003a124) + -0x67,**(int **)(iVar9 + DAT_0003a128) + -0x54,
                 0xcf,0xc2,param_1,param_2,param_3);
    uVar2 = getBoxUIInfo();
    param_1 = 7;
    uVar4 = 0xc1;
    uVar6 = 0x10;
    uVar8 = 4;
LAB_0003a054:
    setButtonUIInfoByBoxInfo(uVar2,uVar4,uVar6,uVar8);
    setMyRankingInfo();
    break;
  case 0x14:
    setSelectIndex(0);
    setBoxUIInfo(**(int **)(iVar9 + DAT_0003a124) + -0x67,**(int **)(iVar9 + DAT_0003a128) + -0x54,
                 0xcf,0xc2);
    uVar2 = getBoxUIInfo();
    param_1 = 3;
    uVar4 = 0xc1;
    uVar6 = 0xe;
    uVar8 = 7;
    goto LAB_0003a0b2;
  case 0x15:
  case 0x16:
    setBoxUIInfo(**(int **)(iVar9 + DAT_0003a124) + -0x67,**(int **)(iVar9 + DAT_0003a128) + -0x54,
                 0xcf,0xc2,param_1,param_2,param_3);
    uVar2 = getBoxUIInfo();
    param_1 = 0x25;
    uVar4 = 0xa7;
    uVar6 = 0x34;
    uVar8 = 2;
LAB_0003a0b2:
    setButtonUIInfoByBoxInfo(uVar2,uVar4,uVar6,uVar8);
    break;
  case 0x17:
    **(undefined1 **)(iVar9 + DAT_0003a12c) = 0;
    **(undefined1 **)(iVar9 + DAT_0003a130) = 0;
    loadDialogHeadImg();
    iVar3 = addNewUnit(0,0);
    **(int **)(iVar9 + DAT_0003a134) = iVar3;
    *(undefined1 *)(iVar3 + 0xc9) = 0;
    *(undefined1 *)(iVar3 + 0x82) = 0;
  }
  return CONCAT44(param_2,param_1);
}

