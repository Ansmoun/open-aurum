// inGameMenuSelectKey @ 0004b5c8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0004b698) */
/* WARNING: Removing unreachable block (ram,0x0004b698) */

undefined8 inGameMenuSelectKey(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte bVar3;
  char cVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  undefined8 uVar8;
  
  iVar7 = DAT_0004b7a4 + 0x4b5d2;
  if (**(char **)(iVar7 + DAT_0004b7a8) == '\0') goto LAB_0004b7a0;
  iVar5 = **(int **)(iVar7 + DAT_0004b7ac);
  if (iVar5 == -1) {
LAB_0004b62a:
    pbVar2 = *(byte **)(iVar7 + DAT_0004b7b0);
    bVar1 = *pbVar2;
    bVar3 = bVar1 - 3;
    *pbVar2 = bVar3;
    bVar1 = bVar1 + 6;
    if (-1 < (int)((uint)bVar3 << 0x18)) goto LAB_0004b7a0;
LAB_0004b65c:
    *pbVar2 = bVar1;
  }
  else {
    if (iVar5 < 0) {
      if (iVar5 != -4) {
        if (iVar5 < -3) {
          if (iVar5 == -0x10) {
            setGamePlayStatus(2);
            goto LAB_0004b7a0;
          }
          if (iVar5 != -5) goto LAB_0004b7a0;
          goto LAB_0004b68a;
        }
        if (iVar5 == -3) goto LAB_0004b660;
        if (iVar5 != -2) goto LAB_0004b7a0;
LAB_0004b642:
        pbVar2 = *(byte **)(iVar7 + DAT_0004b7b0);
        bVar1 = *pbVar2;
        bVar3 = bVar1 + 3;
        *pbVar2 = bVar3;
        if ((char)bVar3 < '\t') goto LAB_0004b7a0;
        bVar1 = bVar1 - 6;
        goto LAB_0004b65c;
      }
LAB_0004b672:
      pcVar6 = *(char **)(iVar7 + DAT_0004b7b0);
      cVar4 = '\0';
      if (*pcVar6 != '\b') {
        cVar4 = *pcVar6 + '\x01';
      }
    }
    else {
      if (iVar5 == 0x35) {
LAB_0004b68a:
        if ((uint)(int)**(char **)(iVar7 + DAT_0004b7b0) < 9) {
                    /* WARNING: Could not recover jumptable at 0x0004b698. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          uVar8 = (*(code *)(&switchD_0004b698::switchdataD_0004b69c +
                            (uint)(&switchD_0004b698::switchdataD_0004b69c)
                                  [**(char **)(iVar7 + DAT_0004b7b0)] * 2))();
          return uVar8;
        }
        changeInGameMenu((int)**(char **)(iVar7 + DAT_0004b7b4),1);
        goto LAB_0004b7a0;
      }
      if (0x35 < iVar5) {
        if (iVar5 != 0x36) {
          if (iVar5 != 0x38) goto LAB_0004b7a0;
          goto LAB_0004b642;
        }
        goto LAB_0004b672;
      }
      if (iVar5 == 0x32) goto LAB_0004b62a;
      if (iVar5 != 0x34) goto LAB_0004b7a0;
LAB_0004b660:
      pcVar6 = *(char **)(iVar7 + DAT_0004b7b0);
      cVar4 = '\b';
      if (*pcVar6 != '\0') {
        cVar4 = *pcVar6 + -1;
      }
    }
    *pcVar6 = cVar4;
  }
LAB_0004b7a0:
  return CONCAT44(param_2,param_1);
}

