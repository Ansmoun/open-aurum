// gamePlayingPressTouch @ 0006053c

void gamePlayingPressTouch(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int *piVar10;
  int local_30;
  
  iVar2 = getViewType();
  iVar7 = DAT_00060800 + 0x60554;
  if (**(int **)(iVar7 + DAT_00060804) != 2) {
    return;
  }
  if (**(char **)(iVar7 + DAT_00060808) != '\x01') {
    return;
  }
  piVar10 = *(int **)(iVar7 + DAT_0006080c);
  if (*(char *)(*piVar10 + 0x96) == '\v') {
    return;
  }
  **(undefined1 **)(iVar7 + DAT_00060810) = 1;
  **(undefined1 **)(iVar7 + DAT_00060814) = 0;
  piVar6 = *(int **)(iVar7 + DAT_00060818);
  if (param_3 == 0) {
    piVar8 = *(int **)(iVar7 + DAT_0006081c);
    iVar3 = closePointToRect(param_1,param_2,*piVar8 + -0xea,*piVar6 + -0x34,0x2a,0x32);
    if (iVar3 != 0) {
      **(byte **)(iVar7 + DAT_00060820) = **(byte **)(iVar7 + DAT_00060820) ^ 1;
      play(0x1e,0);
      return;
    }
    iVar3 = closePointToRect(param_1,param_2,*piVar8 + -0xaa,*piVar6 + -0x34,0x39,0x34);
    if (iVar3 == 0) {
      iVar3 = closePointToRect(param_1,param_2,*piVar8 + -0x95,*piVar6 + -0x6b,0x2a,0x2f);
      if (iVar3 == 0) {
        iVar3 = closePointToRect(param_1,param_2,*piVar8 + -0x6b,*piVar6 + -0x95,0x2f,0x2a);
        if (iVar3 == 0) {
          iVar3 = closePointToRect(param_1,param_2,*piVar8 + -0x34,*piVar6 + -0xaa,0x34,0x2f);
          if (iVar3 == 0) {
            iVar3 = closePointToRect(param_1,param_2,*piVar8 + -0x34,*piVar6 + -0xde,0x34,0x2a);
            if (iVar3 != 0) {
              iVar3 = 9;
              iVar2 = *piVar10;
              goto LAB_000606aa;
            }
            goto LAB_000606b0;
          }
          iVar2 = *piVar10;
          iVar3 = 0xc0;
          bVar4 = **(byte **)(iVar7 + DAT_00060820);
        }
        else {
          iVar2 = *piVar10;
          iVar3 = 0x80;
          bVar4 = **(byte **)(iVar7 + DAT_00060820);
        }
        iVar3 = iVar3 << 0x12;
      }
      else {
        iVar2 = *piVar10;
        iVar3 = 0x1000000;
        bVar4 = **(byte **)(iVar7 + DAT_00060820);
      }
      iVar3 = (uint)bVar4 * 0x4000000 + iVar3;
    }
    else {
      iVar2 = *piVar10;
      iVar3 = (uint)**(byte **)(iVar7 + DAT_00060820) << 0x1a;
    }
    iVar3 = iVar3 >> 0x18;
LAB_000606aa:
    useSlot(iVar2,iVar3);
    return;
  }
LAB_000606b0:
  if (iVar2 == 2) {
    iVar2 = param_2;
    local_30 = param_1;
  }
  else {
    iVar2 = *piVar6 - param_1;
    local_30 = param_2;
  }
  iVar9 = *piVar6 + -0x47;
  iVar3 = withinRange(0x47,iVar9,local_30,iVar2);
  if (DAT_00060824 < iVar3) {
LAB_0006074e:
    iVar2 = withinRange(**(int **)(iVar7 + DAT_0006081c) + -0x29,*piVar6 + -0x29,local_30,iVar2);
    if (0x640 < iVar2) {
      return;
    }
    if (param_3 == 0) {
      bVar4 = **(byte **)(iVar7 + DAT_0006082c) + 1;
      **(byte **)(iVar7 + DAT_0006082c) = bVar4;
      **(undefined1 **)(iVar7 + DAT_00060830) = 0;
      if (0 < (int)((uint)bVar4 * 0x1000000)) {
        **(undefined1 **)(iVar7 + DAT_00060834) = 2;
        **(undefined4 **)(iVar7 + DAT_00060838) = 0xfffffffb;
        **(undefined1 **)(iVar7 + DAT_0006083c) = 1;
      }
    }
    if (**(char **)(iVar7 + DAT_00060840) != '\x02') {
      return;
    }
    if (**(char **)(iVar7 + DAT_00060844) == '\b') {
      return;
    }
    **(char **)(iVar7 + DAT_00060844) = '\b';
    **(undefined1 **)(iVar7 + DAT_00060848) = 8;
    return;
  }
  if (local_30 < 0x48) {
    if (iVar2 < iVar9) {
      iVar3 = 4;
      if (iVar9 - iVar2 < 0x47 - local_30) {
        iVar3 = 2;
      }
    }
    else {
      iVar3 = ((((int)(0x47U - local_30) >> 0x1f) - (iVar2 - iVar9 >> 0x1f)) +
              (uint)((uint)(iVar2 - iVar9) <= 0x47U - local_30)) * 2;
    }
  }
  else {
    if (iVar2 < iVar9) {
      iVar9 = iVar9 - iVar2;
      iVar3 = 4;
    }
    else {
      iVar9 = iVar2 - iVar9;
      iVar3 = 0;
    }
    if (iVar9 < local_30 + -0x47) {
      iVar3 = 6;
    }
  }
  pcVar5 = *(char **)(iVar7 + DAT_00060828);
  if (param_3 == 0) {
    iVar9 = *piVar10;
  }
  else {
    iVar9 = *piVar10;
    if (*(char *)(iVar9 + 0x96) != '\x02') goto LAB_000607dc;
    if (*pcVar5 == iVar3) goto LAB_0006074e;
  }
  setUnitStatus(iVar9,0);
LAB_000607dc:
  cVar1 = (char)iVar3;
  **(char **)(iVar7 + DAT_00060844) = cVar1;
  **(char **)(iVar7 + DAT_00060848) = cVar1;
  **(char **)(iVar7 + DAT_0006084c) = cVar1;
  **(undefined1 **)(iVar7 + DAT_00060850) = 1;
  *pcVar5 = cVar1;
  return;
}

