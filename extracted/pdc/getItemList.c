// getItemList @ 000743b4

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007440e) */
/* WARNING: Removing unreachable block (ram,0x0007440e) */

undefined8 getItemList(short *param_1,char *param_2)

{
  void *pvVar1;
  int *piVar2;
  ushort *puVar3;
  short *psVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  char cVar8;
  char *pcVar9;
  short *local_20;
  char *local_1c;
  
  iVar7 = DAT_0007467c;
  freeTmpItemInven();
  iVar7 = iVar7 + 0x743c4;
  **(undefined1 **)(iVar7 + DAT_00074680) = 0;
  iVar5 = DAT_00074688;
  pcVar9 = *(char **)(iVar7 + DAT_00074684);
  *pcVar9 = '\0';
  pcVar6 = *(char **)(iVar7 + iVar5);
  *pcVar6 = 'p';
  pvVar1 = malloc(0x70);
  **(undefined4 **)(iVar7 + DAT_0007468c) = pvVar1;
  piVar2 = *(int **)(iVar7 + DAT_00074690);
  *piVar2 = (int)pvVar1;
  for (iVar5 = 0; (char)iVar5 < *pcVar6; iVar5 = iVar5 + 1) {
    *(undefined1 *)(*piVar2 + iVar5) = 0xff;
  }
  local_20 = param_1;
  local_1c = param_2;
  switch(param_1) {
  case (short *)0x0:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      local_20 = *(short **)(iVar7 + DAT_0007469c);
      if (*(char *)(*psVar4 * 9 + (int)local_20) == '\x0e') {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0x1:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      local_20 = *(short **)(iVar7 + DAT_0007469c);
      if (*(char *)(*psVar4 * 9 + (int)local_20) == '\v') {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0x2:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      local_20 = *(short **)(iVar7 + DAT_0007469c);
      if (*(byte *)(*psVar4 * 9 + (int)local_20) - 0xf < 2) {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0x3:
    cVar8 = '\0';
    local_1c = *(char **)(iVar7 + DAT_00074698);
    local_20 = *(short **)(iVar7 + DAT_00074694);
    if (**(char **)(iVar7 + DAT_000746a4) == '\x02') {
      for (; cVar8 < *local_1c; cVar8 = cVar8 + '\x01') {
        iVar5 = getWeaponItemType((int)*local_20);
        if ((iVar5 == 0) && (*(byte *)(*local_20 * 9 + *(int *)(iVar7 + DAT_0007469c)) - 7 < 2)) {
          *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
          *pcVar9 = *pcVar9 + '\x01';
        }
        local_20 = local_20 + 0x35;
      }
    }
    else {
      for (; cVar8 < *local_1c; cVar8 = cVar8 + '\x01') {
        iVar5 = getWeaponItemType((int)*local_20);
        if ((iVar5 == 0) && (1 < *(byte *)(*local_20 * 9 + *(int *)(iVar7 + DAT_0007469c)) - 7)) {
          *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
          *pcVar9 = *pcVar9 + '\x01';
        }
        local_20 = local_20 + 0x35;
      }
    }
    break;
  case (short *)0x4:
    cVar8 = **(char **)(iVar7 + DAT_00074964);
    if (cVar8 == '\0') {
      local_20 = *(short **)(iVar7 + DAT_00074968);
      psVar4 = *(short **)(iVar7 + DAT_0007496c);
      for (cVar8 = '\0'; cVar8 < (char)*local_20; cVar8 = cVar8 + '\x01') {
        iVar5 = *(int *)(iVar7 + DAT_00074974);
        if (*(char *)(*(int *)(iVar7 + DAT_00074970) + 0x42) < '\x01') {
          if (*(char *)(iVar5 + *psVar4 * 9) == '\t') goto LAB_000746fc;
        }
        else if ((*(byte *)(iVar5 + *psVar4 * 9) < 10) &&
                ((1 << (uint)*(byte *)(iVar5 + *psVar4 * 9) & DAT_00074978) != 0)) {
LAB_000746fc:
          *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
          *pcVar9 = *pcVar9 + '\x01';
        }
        psVar4 = psVar4 + 0x35;
      }
    }
    else if (cVar8 == '\x01') {
      local_20 = *(short **)(iVar7 + DAT_00074968);
      psVar4 = *(short **)(iVar7 + DAT_0007496c);
      for (cVar8 = '\0'; cVar8 < (char)*local_20; cVar8 = cVar8 + '\x01') {
        iVar5 = *(int *)(iVar7 + DAT_00074974);
        if (*(char *)(*(int *)(iVar7 + DAT_00074970) + 0x44) < '\x01') {
          if (*(char *)(iVar5 + *psVar4 * 9) == '\t') goto LAB_00074778;
        }
        else if ((*(byte *)(iVar5 + *psVar4 * 9) < 10) &&
                ((1 << (uint)*(byte *)(iVar5 + *psVar4 * 9) & 0x270U) != 0)) {
LAB_00074778:
          *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
          *pcVar9 = *pcVar9 + '\x01';
        }
        psVar4 = psVar4 + 0x35;
      }
    }
    else if (cVar8 == '\x02') {
      psVar4 = *(short **)(iVar7 + DAT_0007496c);
      pcVar6 = *(char **)(iVar7 + DAT_00074968);
      for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
        local_20 = *(short **)(iVar7 + DAT_00074974);
        if (*(char *)(*psVar4 * 9 + (int)local_20) == '\t') {
          *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
          *pcVar9 = *pcVar9 + '\x01';
        }
        psVar4 = psVar4 + 0x35;
      }
    }
    break;
  case (short *)0x5:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      local_20 = *(short **)(iVar7 + DAT_00074974);
      if (*(char *)(*psVar4 * 9 + (int)local_20) == '\r') {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0x6:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      local_20 = *(short **)(iVar7 + DAT_00074974);
      if (*(char *)(*psVar4 * 9 + (int)local_20) == '\n') {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0x7:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      local_20 = *(short **)(iVar7 + DAT_00074974);
      if (*(char *)(*psVar4 * 9 + (int)local_20) == '\f') {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0x8:
    local_20 = *(short **)(iVar7 + DAT_00074694);
    local_1c = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *local_1c; cVar8 = cVar8 + '\x01') {
      iVar5 = checkEquipItem((int)*(char *)(*local_20 * 9 + *(int *)(iVar7 + DAT_0007469c)));
      if (iVar5 != 0) {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      local_20 = local_20 + 0x35;
    }
    break;
  case (short *)0x9:
    pcVar6 = *(char **)(iVar7 + DAT_000746a0);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
      *pcVar9 = *pcVar9 + '\x01';
    }
    break;
  case (short *)0xa:
    local_20 = (short *)0x0;
    local_1c = *(char **)(iVar7 + DAT_00074968);
    for (; (char)local_20 < *local_1c; local_20 = (short *)((int)local_20 + 1)) {
      iVar5 = checkBlockSocketItem((int)local_20 * 0x6a + *(int *)(iVar7 + DAT_0007496c));
      if (iVar5 != 0) {
        *(char *)(*piVar2 + (int)*pcVar9) = (char)local_20;
        *pcVar9 = *pcVar9 + '\x01';
      }
    }
    break;
  case (short *)0xb:
    local_20 = (short *)0x0;
    local_1c = *(char **)(iVar7 + DAT_00074968);
    for (; (char)local_20 < *local_1c; local_20 = (short *)((int)local_20 + 1)) {
      iVar5 = checkEmptySocketItem((int)local_20 * 0x6a + *(int *)(iVar7 + DAT_0007496c));
      if (iVar5 != 0) {
        *(char *)(*piVar2 + (int)*pcVar9) = (char)local_20;
        *pcVar9 = *pcVar9 + '\x01';
      }
    }
    break;
  case (short *)0xc:
    local_20 = (short *)0x0;
    local_1c = *(char **)(iVar7 + DAT_00074a14);
    for (; (char)local_20 < *local_1c; local_20 = (short *)((int)local_20 + 1)) {
      iVar5 = getCrystalSocketCount((int)local_20 * 0x6a + *(int *)(iVar7 + DAT_0007496c));
      if (0 < iVar5) {
        *(char *)(*piVar2 + (int)*pcVar9) = (char)local_20;
        *pcVar9 = *pcVar9 + '\x01';
      }
    }
    break;
  case (short *)0xd:
    psVar4 = *(short **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      if (((char)psVar4[6] < '\x0f') &&
         (local_20 = *(short **)(iVar7 + DAT_00074a18),
         *(byte *)((int)local_20 + *psVar4 * 9) < 0x11)) {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      psVar4 = psVar4 + 0x35;
    }
    break;
  case (short *)0xe:
    puVar3 = *(ushort **)(iVar7 + DAT_00074694);
    pcVar6 = *(char **)(iVar7 + DAT_00074698);
    for (cVar8 = '\0'; cVar8 < *pcVar6; cVar8 = cVar8 + '\x01') {
      if (((uint)*puVar3 + DAT_00074a1c & 0xffff) < 2) {
        *(char *)(*piVar2 + (int)*pcVar9) = cVar8;
        *pcVar9 = *pcVar9 + '\x01';
      }
      puVar3 = puVar3 + 0x35;
    }
  }
  return CONCAT44(local_1c,local_20);
}

