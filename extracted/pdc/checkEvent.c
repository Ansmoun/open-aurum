// checkEvent @ 00034890

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000348d4) */
/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003493c) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00034b8c) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00034c46) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00034976) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00034bae) */
/* WARNING: Removing unreachable block (ram,0x00034976) */
/* WARNING: Removing unreachable block (ram,0x0003493c) */
/* WARNING: Removing unreachable block (ram,0x00034b8c) */
/* WARNING: Removing unreachable block (ram,0x00034c46) */
/* WARNING: Removing unreachable block (ram,0x000348d4) */
/* WARNING: Removing unreachable block (ram,0x00034bae) */

undefined4 checkEvent(undefined4 param_1,int param_2,int param_3)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  short *psVar11;
  ushort *puVar12;
  int iVar13;
  bool bVar14;
  short *local_30;
  int local_28;
  uint local_24;
  
  iVar10 = DAT_00034b44 + 0x348a0;
  iVar6 = *(int *)(iVar10 + DAT_00034b48);
  param_2 = param_2 * 0x100;
  local_30 = (short *)(param_2 + 0x12 + iVar6);
  local_24 = 0;
  local_28 = 0;
  psVar11 = (short *)(param_2 + 0x1e + iVar6);
  puVar12 = (ushort *)(param_2 + 0x18 + iVar6);
  sVar2 = *(short *)(iVar6 + param_2 + 0xc);
  do {
    if (sVar2 <= local_28) {
      return 1;
    }
    switch(psVar11[-7]) {
    case 3:
      if (*puVar12 < 6) {
        iVar6 = *(int *)(iVar10 + DAT_00034b50);
        iVar13 = *local_30 * 2;
        switch(*puVar12) {
        case 0:
          iVar13 = (int)*(short *)(iVar6 + iVar13);
          sVar4 = *psVar11;
          goto LAB_00034c68;
        case 1:
          iVar13 = (int)*(short *)(iVar6 + iVar13);
          sVar4 = *psVar11;
LAB_00034c6e:
          if (sVar4 == iVar13) {
            return 0;
          }
          break;
        case 2:
          iVar13 = (int)*(short *)(iVar6 + iVar13);
          iVar6 = (int)*psVar11;
          goto switchD_00034bae_caseD_2;
        case 3:
          iVar13 = (int)*(short *)(iVar6 + iVar13);
          iVar6 = (int)*psVar11;
switchD_00034bae_caseD_3:
          if (iVar13 <= iVar6) {
            return 0;
          }
          break;
        case 4:
          iVar13 = (int)*(short *)(iVar6 + iVar13);
          iVar6 = (int)*psVar11;
switchD_00034bae_caseD_4:
          if (iVar6 < iVar13) {
            return 0;
          }
          break;
        case 5:
          iVar13 = (int)*(short *)(iVar6 + iVar13);
          iVar6 = (int)*psVar11;
switchD_00034bae_caseD_5:
          if (iVar6 <= iVar13) {
            return 0;
          }
        }
      }
      break;
    case 4:
      iVar13 = getStatusValue(param_1,(int)*psVar11);
      if (*puVar12 < 6) {
        iVar6 = *(int *)(iVar10 + DAT_00034b4c);
        iVar8 = *local_30 * 2;
        switch(*puVar12) {
        case 0:
          sVar4 = *(short *)(iVar6 + iVar8);
          break;
        case 1:
          sVar4 = *(short *)(iVar6 + iVar8);
          goto LAB_00034c6e;
        case 2:
          iVar6 = (int)*(short *)(iVar6 + iVar8);
          goto switchD_00034bae_caseD_4;
        case 3:
          iVar6 = (int)*(short *)(iVar6 + iVar8);
          goto switchD_00034bae_caseD_5;
        case 4:
          iVar6 = (int)*(short *)(iVar6 + iVar8);
          goto switchD_00034bae_caseD_2;
        case 5:
          iVar6 = (int)*(short *)(iVar6 + iVar8);
          goto switchD_00034bae_caseD_3;
        }
LAB_00034c68:
        if (sVar4 != iVar13) {
          return 0;
        }
      }
      break;
    case 6:
      iVar6 = searchItemFromInven((int)*local_30);
      if (iVar6 != 0) {
        local_24 = (uint)*(ushort *)(iVar6 + 2);
      }
      uVar5 = getStatusValue(param_1,(int)*psVar11);
      uVar7 = (uint)(short)*puVar12;
      if (uVar7 < 6) {
        iVar6 = (int)(short)local_24;
LAB_00034c46:
                    /* WARNING: Could not recover jumptable at 0x00034c46. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar5 = (*(code *)(&UNK_00034c4a + (uint)(byte)(&UNK_00034c4a)[uVar7] * 2))
                          (uVar7,local_24,uVar5,iVar6);
        return uVar5;
      }
      break;
    case 8:
      iVar6 = getStatusValue(param_1,(int)*psVar11);
      switch(*local_30) {
      case 0:
        if ((int)(short)*puVar12 - 2U < 4) {
          iVar13 = **(int **)(iVar10 + DAT_00034d28);
          switch(*puVar12) {
          case 3:
            goto switchD_00034bae_caseD_3;
          case 4:
            goto switchD_00034bae_caseD_4;
          case 5:
            goto switchD_00034bae_caseD_5;
          }
switchD_00034bae_caseD_2:
          if (iVar13 < iVar6) {
            return 0;
          }
        }
        break;
      case 4:
        if (*puVar12 == 2) {
          iVar13 = (int)*(short *)(**(int **)(iVar10 + DAT_00034d2c) + 0x90);
          goto switchD_00034bae_caseD_2;
        }
        if (*puVar12 == 5) {
          iVar13 = (int)*(short *)(**(int **)(iVar10 + DAT_00034d2c) + 0x90);
          goto switchD_00034bae_caseD_5;
        }
        break;
      case 10:
        if (*puVar12 == 0) {
          iVar6 = isRecipeAll();
LAB_00034c10:
          if (iVar6 == 0) {
            return 0;
          }
        }
        else if (*puVar12 == 1) {
          iVar6 = isRecipeAll();
LAB_00034c1c:
          if (iVar6 != 0) {
            return 0;
          }
        }
        break;
      case 0xb:
        if (*puVar12 == 0) {
          iVar6 = isCardAll();
          goto LAB_00034c10;
        }
        if (*puVar12 == 1) {
          iVar6 = isCardAll();
          goto LAB_00034c1c;
        }
      }
      break;
    case 0x11:
      getCurrentTime();
      iVar13 = *(int *)(*(int *)(iVar10 + DAT_00034b54) + 0xc);
      iVar6 = getStatusValue(param_1,(int)*psVar11);
      uVar3 = *puVar12;
      if (uVar3 == 4) {
        if (iVar6 < iVar13) {
          return 0;
        }
      }
      else if (uVar3 == 5) {
        if (iVar6 <= iVar13) {
          return 0;
        }
      }
      else if ((uVar3 == 2) && (iVar13 < iVar6)) {
        return 0;
      }
      break;
    case 0x12:
      sVar4 = *local_30;
      uVar5 = getStatusValue(param_1,(int)*psVar11);
      uVar7 = (uint)(short)*puVar12;
      if (uVar7 < 6) {
        local_24 = *(uint *)(iVar10 + DAT_00034d30);
        iVar6 = *(int *)(local_24 + sVar4 * 4);
        goto LAB_00034c46;
      }
      break;
    case 0x16:
      iVar6 = getStatusValue(param_1,(int)*psVar11);
      bVar14 = iVar6 == 0;
      if (!bVar14) {
        getStatusValue(param_1,(int)*psVar11);
      }
      sVar4 = *local_30;
      if (*puVar12 == 0) {
        iVar6 = DAT_00034d34;
LAB_00034cf6:
        uVar7 = (uint)bVar14;
        uVar9 = (uint)*(byte *)(*(int *)(iVar10 + iVar6) + (int)sVar4);
LAB_00034cfe:
        if (uVar9 != uVar7) {
          return 0;
        }
      }
      break;
    case 0x19:
      iVar6 = getStatusValue(param_1,(int)*psVar11);
      bVar14 = iVar6 == 0;
      if (!bVar14) {
        getStatusValue(param_1,(int)*psVar11);
      }
      sVar4 = *local_30;
      if (*puVar12 == 0) {
        iVar6 = DAT_00034d3c;
        goto LAB_00034cf6;
      }
      break;
    case 0x1a:
      if (*puVar12 == 0) {
        uVar7 = (uint)*local_30;
        uVar9 = (uint)**(char **)(iVar10 + DAT_00034b58);
        goto LAB_00034cfe;
      }
      break;
    case 0x1b:
      iVar6 = getStatusValue(param_1,(int)*psVar11);
      sVar4 = *local_30;
      if (sVar4 == 1) {
        if (param_3 != 0) {
          if (*puVar12 == 2) {
            if ((int)**(char **)(iVar10 + DAT_00034b64) - (int)**(char **)(iVar10 + DAT_00034b68) <
                iVar6) {
              uVar5 = 0xd;
LAB_00034b3c:
              putNewAlert(iVar6,uVar5);
              return 0;
            }
          }
          else if (*puVar12 == 5) {
            cVar1 = **(char **)(iVar10 + DAT_00034b64);
            iVar13 = DAT_00034b68;
LAB_00034b0e:
            if (iVar6 <= (int)cVar1 - (int)**(char **)(iVar10 + iVar13)) {
              return 0;
            }
          }
        }
      }
      else if (sVar4 == 2) {
        if (param_3 != 0) {
          if (*puVar12 == 2) {
            if ((int)**(char **)(iVar10 + DAT_00034b6c) - (int)**(char **)(iVar10 + DAT_00034b70) <
                iVar6) {
              uVar5 = 0xc;
              goto LAB_00034b3c;
            }
          }
          else if (*puVar12 == 5) {
            cVar1 = **(char **)(iVar10 + DAT_00034b6c);
            iVar13 = DAT_00034b70;
            goto LAB_00034b0e;
          }
        }
      }
      else if ((sVar4 == 0) && (param_3 != 0)) {
        if (*puVar12 == 2) {
          if ((int)**(char **)(iVar10 + DAT_00034b5c) - (int)**(char **)(iVar10 + DAT_00034b60) <
              iVar6) {
            putNewAlert(iVar6,6);
            return 0;
          }
        }
        else if ((*puVar12 == 5) &&
                (iVar6 <= (int)**(char **)(iVar10 + DAT_00034b5c) -
                          (int)**(char **)(iVar10 + DAT_00034b60))) {
          return 0;
        }
      }
      break;
    case 0x22:
      if (*puVar12 == 0) {
        if (*local_30 == 0) {
          if (**(char **)(iVar10 + DAT_00034d38) != '\0') {
            return 0;
          }
        }
        else if ((*local_30 == 1) && (**(char **)(iVar10 + DAT_00034d38) == '\0')) {
          return 0;
        }
      }
    }
    psVar11 = psVar11 + 10;
    local_28 = local_28 + 1;
    local_30 = local_30 + 10;
    puVar12 = puVar12 + 10;
  } while( true );
}

