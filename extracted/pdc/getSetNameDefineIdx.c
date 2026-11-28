// getSetNameDefineIdx @ 0006c258

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006c276) */
/* WARNING: Removing unreachable block (ram,0x0006c276) */

undefined8 getSetNameDefineIdx(int param_1,int param_2,int param_3)

{
  char cVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int extraout_r1_02;
  int extraout_r1_03;
  int extraout_r1_04;
  int extraout_r1_05;
  char cVar5;
  short sVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  char *pcVar10;
  int iVar11;
  int local_20;
  int local_1c;
  
  iVar3 = isHeroUnit();
  iVar7 = 0;
  iVar9 = DAT_0006c55c + 0x6c272;
  local_20 = param_3;
  switch(param_3) {
  case 0:
  case 1:
    iVar11 = *(int *)(iVar9 + DAT_0006c828);
    iVar7 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar11) + 0x388,0x42);
    piVar8 = *(int **)(iVar9 + DAT_0006c82c);
    *piVar8 = iVar7;
    if (iVar7 == 0) {
      iVar7 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar11) + 0x388,0x42);
      *piVar8 = iVar7;
    }
    if (iVar3 == 0) {
      iVar7 = 0;
      if (param_3 == 0) {
        iVar7 = (int)*(short *)(param_1 + 0xac);
        goto LAB_0006c756;
      }
    }
    else {
      iVar7 = (int)**(char **)(iVar9 + DAT_0006c834);
LAB_0006c756:
      __aeabi_idivmod(iVar7,*piVar8);
      iVar7 = extraout_r1_04;
    }
    iVar7 = (int)*(char *)(*(int *)(iVar11 + *(short *)(param_1 + 4) * 4) + iVar7 + 0x388);
    if (iVar3 == 0) {
      sVar2 = *(short *)(param_1 + 0xac);
      sVar6 = 0;
      if ((int)sVar2 != *piVar8 + -1) {
        sVar6 = sVar2 + 1;
      }
      *(short *)(param_1 + 0xac) = sVar6;
    }
    else {
      cVar1 = **(char **)(iVar9 + DAT_0006c834);
      cVar5 = '\0';
      if ((int)cVar1 != *piVar8 + -1) {
        cVar5 = cVar1 + '\x01';
      }
      **(char **)(iVar9 + DAT_0006c834) = cVar5;
    }
    break;
  case 2:
    iVar3 = *(int *)(iVar9 + DAT_0006c828);
    iVar7 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar3) + 0x490,0x42);
    piVar8 = *(int **)(iVar9 + DAT_0006c82c);
    local_20 = 4;
    *piVar8 = iVar7;
    if (iVar7 == 0) {
      iVar7 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar3) + 0x388,0x42);
      *piVar8 = iVar7;
      local_20 = 0;
    }
    iVar7 = *(int *)(iVar3 + *(short *)(param_1 + 4) * 4);
    __aeabi_idivmod(**(undefined4 **)(iVar9 + DAT_0006c838),*piVar8);
    iVar7 = (int)*(char *)(iVar7 + local_20 * 0x42 + extraout_r1_05 + 0x388);
    break;
  case -1:
    cVar1 = *(char *)(param_1 + 0x96);
    if (cVar1 == '\x04') {
      iVar3 = *(int *)(iVar9 + DAT_0006c560);
      iVar7 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar3) + 0x6a0,0x42);
      piVar8 = *(int **)(iVar9 + DAT_0006c564);
      local_20 = 0xc;
      *piVar8 = iVar7;
      if (iVar7 == 0) {
        iVar7 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar3) + 0x388,0x42);
        *piVar8 = iVar7;
        local_20 = 0;
      }
      iVar3 = *(int *)(iVar3 + *(short *)(param_1 + 4) * 4);
      __aeabi_idivmod((int)*(short *)(param_1 + 0xac),*piVar8);
      iVar3 = iVar3 + local_20 * 0x42;
      iVar7 = extraout_r1_00;
LAB_0006c5d8:
      iVar3 = iVar3 + iVar7;
LAB_0006c5da:
      pcVar10 = (char *)(iVar3 + 0x388);
LAB_0006c5e0:
      iVar7 = (int)*pcVar10;
      break;
    }
    if (cVar1 < '\x05') {
      local_20 = *(int *)(iVar9 + DAT_0006c560);
      piVar8 = *(int **)(iVar9 + DAT_0006c564);
      if (cVar1 == '\x01') {
LAB_0006c35a:
        iVar7 = param_2 + 4;
        iVar3 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                   iVar7 * 0x42 + 0x388,0x42);
        *piVar8 = iVar3;
        if (iVar3 == 0) {
          iVar7 = *(int *)(local_20 + *(short *)(param_1 + 4) * 4);
LAB_0006c408:
          iVar3 = getArrayDataLength(iVar7 + 0x490,0x42);
          iVar7 = 4;
          *piVar8 = iVar3;
        }
LAB_0006c412:
        if (*piVar8 == 0) {
          iVar7 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                     param_2 * 0x42 + 0x388);
          *piVar8 = iVar7;
          iVar7 = param_2;
        }
        if (*piVar8 == 0) {
          iVar7 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) + 0x388,0x42);
          *piVar8 = iVar7;
          iVar7 = 0;
        }
        iVar3 = *(int *)(local_20 + *(short *)(param_1 + 4) * 4);
        __aeabi_idivmod((int)*(short *)(param_1 + 0xac),*piVar8);
        iVar7 = (int)*(char *)(iVar3 + iVar7 * 0x42 + extraout_r1 + 0x388);
        break;
      }
      if (cVar1 < '\x02') {
        if (cVar1 == '\0') {
LAB_0006c2e2:
          iVar7 = *(int *)(iVar9 + DAT_0006c560);
          iVar3 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar7) +
                                     param_2 * 0x42 + 0x388,0x42);
          piVar8 = *(int **)(iVar9 + DAT_0006c564);
          *piVar8 = iVar3;
          local_20 = param_2;
          if (iVar3 == 0) {
            local_1c = 0;
LAB_0006c51c:
            iVar3 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar7) + 0x388,0x42);
            *piVar8 = iVar3;
            local_20 = local_1c;
          }
LAB_0006c536:
          iVar7 = *(int *)(iVar7 + *(short *)(param_1 + 4) * 4);
          __aeabi_idivmod((int)*(short *)(param_1 + 0xac),*piVar8);
          pcVar10 = (char *)(iVar7 + local_20 * 0x42 + extraout_r1_01 + 0x388);
          goto LAB_0006c5e0;
        }
      }
      else {
        if (cVar1 == '\x02') {
          iVar7 = param_2 + 8;
          iVar3 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                     iVar7 * 0x42 + 0x388,0x42);
          *piVar8 = iVar3;
          if (iVar3 == 0) {
            iVar3 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) + 0x598,0x42
                                      );
            iVar7 = 8;
            *piVar8 = iVar3;
          }
          if (*piVar8 == 0) {
            iVar7 = param_2 + 4;
            iVar3 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                       iVar7 * 0x42 + 0x388);
            *piVar8 = iVar3;
          }
          if (*piVar8 == 0) {
            iVar7 = *(int *)(local_20 + *(short *)(param_1 + 4) * 4);
            goto LAB_0006c408;
          }
          goto LAB_0006c412;
        }
        if (cVar1 == '\x03') goto LAB_0006c35a;
      }
    }
    else {
      if (cVar1 == '\f') {
        iVar3 = getBossSkillReadyMotionAnimNumber(param_1,(int)*(short *)(param_1 + 0xac));
LAB_0006c6a6:
        iVar7 = 0;
        if (iVar3 < 0) break;
        param_2 = param_2 + 0x10;
        iVar7 = *(int *)(*(short *)(param_1 + 4) * 4 + *(int *)(iVar9 + DAT_0006c828));
LAB_0006c346:
        iVar7 = (int)*(char *)(iVar7 + param_2 * 0x42 + iVar3 + 0x388);
        break;
      }
      if (cVar1 < '\r') {
        if (cVar1 == '\x05') {
          local_20 = *(int *)(iVar9 + DAT_0006c828);
          piVar8 = *(int **)(iVar9 + DAT_0006c82c);
          if (iVar3 != 0) {
            iVar7 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                       param_2 * 0x42 + 0x388,0x42);
            *piVar8 = iVar7;
            local_1c = param_2;
            if (iVar7 == 0) {
              iVar7 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) + 0x388,
                                         0x42);
              *piVar8 = iVar7;
              local_1c = 0;
            }
            iVar3 = *(int *)(local_20 + *(short *)(param_1 + 4) * 4);
            __aeabi_idivmod((int)*(short *)(param_1 + 0xac),*piVar8);
            iVar3 = iVar3 + local_1c * 0x42;
            iVar7 = extraout_r1_02;
            goto LAB_0006c5d8;
          }
          iVar7 = param_2 + 0xc;
          iVar3 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                     iVar7 * 0x42 + 0x388,0x42);
          *piVar8 = iVar3;
          if (iVar3 == 0) {
            iVar3 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) + 0x6a0,0x42
                                      );
            iVar7 = 0xc;
            *piVar8 = iVar3;
          }
          if (*piVar8 == 0) {
            iVar7 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) +
                                       param_2 * 0x42 + 0x388);
            *piVar8 = iVar7;
            iVar7 = param_2;
          }
          if (*piVar8 == 0) {
            iVar7 = getArrayDataLength(*(int *)(local_20 + *(short *)(param_1 + 4) * 4) + 0x388,0x42
                                      );
            *piVar8 = iVar7;
            iVar7 = 0;
          }
          iVar3 = *(short *)(param_1 + 4) * 4;
          if (1 < *(short *)(param_1 + 0xac)) {
            pcVar10 = (char *)(*(int *)(local_20 + iVar3) + iVar7 * 0x42 + *piVar8 + DAT_0006c830);
            goto LAB_0006c5e0;
          }
          iVar3 = *(int *)(local_20 + iVar3) + iVar7 * 0x42;
          goto LAB_0006c5da;
        }
        if (cVar1 == '\v') {
          if (iVar3 != 0) {
            iVar3 = getHeroSkillMotionAnimNumber();
            goto LAB_0006c6a6;
          }
          iVar3 = getBossSkillMotionAnimNumber(param_1,(int)*(short *)(param_1 + 0xac));
          if (iVar3 < 0) {
            iVar7 = 0;
            break;
          }
          param_2 = param_2 + 8;
          iVar7 = *(int *)(*(short *)(param_1 + 4) * 4 + *(int *)(iVar9 + DAT_0006c560));
          goto LAB_0006c346;
        }
      }
      else {
        if (cVar1 == '\x0e') {
          local_20 = param_2 + 0xc;
          iVar7 = *(int *)(iVar9 + DAT_0006c560);
          local_1c = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar7) +
                                        local_20 * 0x42 + 0x388,0x42);
          piVar8 = *(int **)(iVar9 + DAT_0006c564);
          *piVar8 = local_1c;
          if (local_1c == 0) goto LAB_0006c51c;
          goto LAB_0006c536;
        }
        if (cVar1 == '-') goto LAB_0006c2e2;
      }
    }
    iVar7 = *(int *)(iVar9 + DAT_0006c828);
    uVar4 = getArrayDataLength(*(int *)(*(short *)(param_1 + 4) * 4 + iVar7) + 0x388,0x42);
    **(undefined4 **)(iVar9 + DAT_0006c82c) = uVar4;
    iVar7 = *(int *)(*(short *)(param_1 + 4) * 4 + iVar7);
    __aeabi_idivmod((int)*(short *)(param_1 + 0xac),uVar4);
    iVar7 = (int)*(char *)(iVar7 + extraout_r1_03 + 0x388);
  }
  return CONCAT44(local_20,iVar7);
}

