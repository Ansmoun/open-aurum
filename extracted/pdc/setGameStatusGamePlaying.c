// setGameStatusGamePlaying @ 0005a8c4

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005a8f4) */
/* WARNING: Removing unreachable block (ram,0x0005a8f4) */

void setGameStatusGamePlaying
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  char cVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  char *pcVar6;
  undefined4 uVar7;
  char *pcVar8;
  char cVar9;
  int iVar10;
  
  iVar10 = DAT_0005a9e4 + 0x5a8d0;
  pcVar6 = *(char **)(iVar10 + DAT_0005a9ec);
  cVar3 = *pcVar6;
  pcVar8 = *(char **)(iVar10 + DAT_0005a9f0);
  cVar9 = *pcVar8;
LAB_0005a8e2:
  if ((cVar3 != '\0') && (cVar3 != '\x02')) {
    cVar9 = cVar3;
  }
  switch(param_1) {
  case 0:
    *pcVar8 = cVar9;
    iVar1 = DAT_0005aa04;
    *pcVar6 = '\0';
    **(undefined1 **)(iVar10 + iVar1) = 8;
    **(undefined1 **)(iVar10 + DAT_0005aa08) = 0;
    BGM_StopMusic();
    stop();
    **(undefined4 **)(iVar10 + DAT_0005aa0c) = 0xffffffff;
    uVar4 = getRandom(0x42);
    **(undefined1 **)(iVar10 + DAT_0005aa10) = uVar4;
    setGameReadyStatus(2);
    return;
  case 1:
    *pcVar8 = cVar9;
    iVar1 = DAT_0005a9f4;
    *pcVar6 = '\x01';
    **(undefined1 **)(iVar10 + iVar1) = 8;
    **(undefined1 **)(iVar10 + DAT_0005a9f8) = 0;
    **(undefined4 **)(iVar10 + DAT_0005a9fc) = 1;
    **(undefined1 **)(iVar10 + DAT_0005aa00) = 0;
    GL_SetFontType();
    return;
  case 2:
    *pcVar6 = '\x02';
    *pcVar8 = cVar9;
    loadDialogBuffer();
    return;
  default:
    *pcVar6 = (char)param_1;
    goto LAB_0005a974;
  case 5:
    *pcVar8 = cVar9;
    iVar1 = DAT_0005aa14;
    *pcVar6 = '\x05';
    uVar5 = 0xc;
    **(undefined4 **)(iVar10 + iVar1) = 0x1e;
    uVar7 = 0;
    break;
  case 10:
    cVar3 = '\n';
    if (**(int **)(iVar10 + DAT_0005a9e8) == 3) goto LAB_0005a8e0;
    *pcVar6 = '\n';
LAB_0005a974:
    *pcVar8 = cVar9;
    return;
  case 0xb:
    *pcVar8 = cVar9;
    iVar1 = DAT_0005aa18;
    *pcVar6 = '\v';
    iVar2 = DAT_0005aa1c;
    **(undefined4 **)(iVar10 + iVar1) = 0;
    iVar10 = *(int *)(iVar10 + DAT_0005aa20);
    createImage(iVar10,iVar2 + 0x5a9a2,0,DAT_0005aa20,param_4);
    createImage(iVar10 + 4,DAT_0005aa24 + 0x5a9b0);
    uVar5 = 9;
    uVar7 = 1;
    break;
  case 0xc:
    *pcVar8 = cVar9;
    iVar1 = DAT_0005aa28;
    *pcVar6 = '\f';
    **(undefined1 **)(iVar10 + iVar1) = 0;
    **(undefined1 **)(iVar10 + DAT_0005aa2c) = 0;
    **(undefined4 **)(iVar10 + DAT_0005aa18) = 0;
    return;
  }
  play(uVar5,uVar7);
  return;
LAB_0005a8e0:
  param_1 = 1;
  goto LAB_0005a8e2;
}

