// getCharSetType @ 0006b19c

int getCharSetType(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  char cVar4;
  int iVar5;
  char cVar6;
  int iVar7;
  
  cVar6 = -1;
  iVar2 = DAT_0006b324 + 0x6b1a8;
  iVar1 = (int)*(short *)(*(int *)(iVar2 + DAT_0006b328) + 0x13e);
  if (-1 < iVar1) {
    cVar6 = *(char *)(iVar1 * 9 + *(int *)(iVar2 + DAT_0006b32c));
  }
  iVar1 = (int)*(short *)(*(int *)(iVar2 + DAT_0006b328) + 0x1a8);
  cVar4 = -1;
  if (-1 < iVar1) {
    cVar4 = *(char *)(iVar1 * 9 + *(int *)(iVar2 + DAT_0006b32c));
  }
  iVar7 = (int)cVar6;
  iVar1 = getItemWeaponStyle(iVar7);
  pcVar3 = *(char **)(iVar2 + DAT_0006b330);
  if ((iVar1 == -1) && (iVar1 = getItemWeaponStyle((int)cVar4), iVar1 == -1)) {
    cVar6 = *pcVar3;
    if (cVar6 == '\x01') {
LAB_0006b264:
      cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 5);
      goto LAB_0006b2fa;
    }
    if (cVar6 == '\x02') {
LAB_0006b226:
      cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 0xc);
      goto LAB_0006b2fa;
    }
LAB_0006b258:
    if (cVar6 == '\0') {
      cVar6 = **(char **)(iVar2 + DAT_0006b334);
      goto LAB_0006b2fa;
    }
  }
  else {
    iVar1 = getItemWeaponStyle(iVar7);
    if (iVar1 == 2) {
      cVar6 = *pcVar3;
      if (cVar6 == '\x01') {
        cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 7);
        goto LAB_0006b2fa;
      }
      if (cVar6 == '\x02') goto LAB_0006b226;
      if (cVar6 == '\0') {
        cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 2);
        goto LAB_0006b2fa;
      }
    }
    else {
      iVar5 = (int)cVar4;
      iVar1 = getItemWeaponStyle(iVar5);
      if (iVar1 == 3) {
LAB_0006b24a:
        cVar6 = *pcVar3;
        if (cVar6 == '\x01') goto LAB_0006b264;
        if (cVar6 == '\x02') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 10);
          goto LAB_0006b2fa;
        }
        goto LAB_0006b258;
      }
      iVar1 = getItemWeaponStyle(iVar7);
      if (iVar1 == 0) {
        if (iVar5 == -1) goto LAB_0006b24a;
      }
      else if (iVar5 == -1) {
        cVar6 = *pcVar3;
        if (cVar6 == '\x01') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 6);
          goto LAB_0006b2fa;
        }
        if (cVar6 == '\x02') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 0xb);
          goto LAB_0006b2fa;
        }
        if (cVar6 == '\0') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 1);
          goto LAB_0006b2fa;
        }
        goto LAB_0006b2f8;
      }
      iVar1 = getItemWeaponStyle(iVar7);
      if ((iVar1 == 1) || (iVar1 = getItemWeaponStyle(iVar5), iVar1 == 1)) {
        cVar6 = *pcVar3;
        if (cVar6 == '\x01') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 9);
          goto LAB_0006b2fa;
        }
        if (cVar6 == '\x02') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 0xe);
          goto LAB_0006b2fa;
        }
        if (cVar6 == '\0') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 4);
          goto LAB_0006b2fa;
        }
      }
      else {
        cVar6 = *pcVar3;
        if (cVar6 == '\x01') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 8);
          goto LAB_0006b2fa;
        }
        if (cVar6 == '\x02') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 0xd);
          goto LAB_0006b2fa;
        }
        if (cVar6 == '\0') {
          cVar6 = *(char *)(*(int *)(iVar2 + DAT_0006b334) + 3);
          goto LAB_0006b2fa;
        }
      }
    }
  }
LAB_0006b2f8:
  cVar6 = -1;
LAB_0006b2fa:
  return (int)cVar6;
}

