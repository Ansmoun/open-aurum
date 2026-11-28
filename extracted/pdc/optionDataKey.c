// optionDataKey @ 0003d660

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003d6fe) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003d6e4) */
/* WARNING: Removing unreachable block (ram,0x0003d6fe) */
/* WARNING: Removing unreachable block (ram,0x0003d6e4) */

void optionDataKey(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = DAT_0003d7b4 + 0x3d66c;
  if (**(char **)(iVar5 + DAT_0003d7b8) == '\0') {
    return;
  }
  iVar4 = **(int **)(iVar5 + DAT_0003d7bc);
  if (iVar4 == -1) {
LAB_0003d6bc:
    cVar2 = '\x03';
    if (*param_1 != '\0') {
      cVar2 = *param_1 + -1;
    }
LAB_0003d6d6:
    *param_1 = cVar2;
    return;
  }
  if (iVar4 < 0) {
    if (iVar4 < -3) {
      if (iVar4 < -5) {
        if (iVar4 != -0x10) {
          return;
        }
        param_3 = 0xfffffff4;
LAB_0003d778:
        if (**(int **)(iVar5 + DAT_0003d7e0) == 1) {
          setGameStatusGameMenu(7);
          *param_1 = '\x02';
        }
        else if (**(int **)(iVar5 + DAT_0003d7e0) == 4) {
          changeInGameMenu(7,0,param_3,4,param_4);
          **(undefined1 **)(iVar5 + DAT_0003d7e4) = 1;
        }
        saveOption();
        iVar4 = 0x1c;
LAB_0003d7aa:
        uVar1 = 0;
LAB_0003d7ac:
        play(iVar4,uVar1);
        return;
      }
LAB_0003d6f4:
      switch(*param_1) {
      case '\0':
        goto switchD_0003d6fe_caseD_0;
      case '\x01':
        goto switchD_0003d6fe_caseD_1;
      case '\x02':
        bVar3 = **(byte **)(iVar5 + DAT_0003d7c0) ^ 1;
        **(byte **)(iVar5 + DAT_0003d7c0) = bVar3;
        if (bVar3 == 0) {
          BGM_StopMusic();
          return;
        }
        iVar4 = 0;
        if (**(char **)(iVar5 + DAT_0003d7d0) == '\t') {
          iVar4 = (int)*(short *)(*(int *)(iVar5 + DAT_0003d7d4) +
                                  **(short **)(iVar5 + DAT_0003d7d8) * 0x24 + 0x12);
        }
        uVar1 = 1;
        goto LAB_0003d7ac;
      case '\x03':
        iVar4 = 0x1b;
        bVar3 = **(byte **)(iVar5 + DAT_0003d7c4) ^ 1;
        **(byte **)(iVar5 + DAT_0003d7c4) = bVar3;
        if (bVar3 == 0) {
          return;
        }
        goto LAB_0003d7aa;
      case '\x04':
        iVar4 = DAT_0003d7dc;
        goto LAB_0003d76e;
      default:
        return;
      }
    }
    if (iVar4 != -3) {
      if (iVar4 != -2) {
        return;
      }
LAB_0003d6c8:
      cVar2 = '\0';
      if (*param_1 != '\x03') {
        cVar2 = *param_1 + '\x01';
      }
      goto LAB_0003d6d6;
    }
  }
  else if (iVar4 != 0x34) {
    if (0x34 < iVar4) {
      if (iVar4 < 0x37) goto LAB_0003d6f4;
      if (iVar4 != 0x38) {
        return;
      }
      goto LAB_0003d6c8;
    }
    if (iVar4 == 0x30) goto LAB_0003d778;
    if (iVar4 != 0x32) {
      return;
    }
    goto LAB_0003d6bc;
  }
  switch(*param_1) {
  case '\0':
switchD_0003d6fe_caseD_0:
    **(byte **)(iVar5 + DAT_0003d7c8) = **(byte **)(iVar5 + DAT_0003d7c8) ^ 1;
    vib(500);
    return;
  case '\x01':
switchD_0003d6fe_caseD_1:
    iVar4 = DAT_0003d7cc;
    break;
  case '\x02':
    iVar4 = DAT_0003d7c0;
    break;
  case '\x03':
    iVar4 = DAT_0003d7c4;
    break;
  default:
    return;
  }
LAB_0003d76e:
  **(byte **)(iVar5 + iVar4) = **(byte **)(iVar5 + iVar4) ^ 1;
  return;
}

