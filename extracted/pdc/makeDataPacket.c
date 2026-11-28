// makeDataPacket @ 00030914

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00030924) */
/* WARNING: Removing unreachable block (ram,0x00030924) */

undefined8 makeDataPacket(undefined4 param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  size_t sVar3;
  void *pvVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int local_1c;
  
  iVar8 = DAT_00030c8c + 0x30920;
  local_1c = param_2;
  switch(param_1) {
  case 1:
    iVar5 = getNetworkStruct();
    iVar8 = iVar5 + 0x10;
    UTIL_IntToByte(1,iVar8,0);
    UTIL_IntToByte(param_2,iVar8,4);
    UTIL_IntToByte(0,iVar8,8);
    UTIL_IntToByte(0,iVar8,0xc);
    if (param_2 != 0) goto switchD_00030924_default;
    break;
  case 2:
    iVar5 = getNetworkStruct();
    iVar9 = iVar5 + 0x10;
    UTIL_IntToByte(2,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 1) goto switchD_00030924_default;
    pcVar2 = (char *)getPhoneNumber();
    sVar3 = strlen(pcVar2);
    UTIL_IntToByte(sVar3,iVar9,0x14);
    pvVar4 = (void *)getPhoneNumber();
    memcpy((void *)(iVar5 + 0x28),pvVar4,sVar3);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030c90),iVar9,sVar3 + 0x18);
    iVar5 = sVar3 + 0x24;
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030c94),iVar9,sVar3 + 0x1c);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030c98),iVar9,sVar3 + 0x20);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030c9c),iVar9,iVar5);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030ca0),iVar9,sVar3 + 0x28);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030ca4),iVar9,sVar3 + 0x2c);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030ca8),iVar9,sVar3 + 0x30);
    UTIL_IntToByte(**(undefined4 **)(iVar8 + DAT_00030cac),iVar9,sVar3 + 0x34);
    goto LAB_00030f48;
  case 3:
    local_1c = getNetworkStruct();
    iVar9 = local_1c + 0x10;
    UTIL_IntToByte(3,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 == 1) {
      iVar5 = setSendSaveData();
      piVar10 = *(int **)(iVar8 + DAT_00030cb4);
      *piVar10 = iVar5;
      UTIL_IntToByte(iVar5,iVar9,8);
      iVar5 = ((int)(((uint)(iVar5 >> 0x1f) >> 0x16) + iVar5) >> 10) * 0x14 + iVar5;
      iVar5 = (int)(((uint)(iVar5 >> 0x1f) >> 0x16) + iVar5) >> 10;
      **(int **)(iVar8 + DAT_00030cb0) = iVar5;
      UTIL_IntToByte(iVar5,iVar9,0xc);
      iVar9 = *piVar10;
      **(undefined4 **)(iVar8 + DAT_00030cb8) = 0;
      *(undefined4 *)(local_1c + DAT_00030cbc) = 0;
    }
    else {
      if (param_2 != 2) {
        if (param_2 == 0) {
          **(undefined4 **)(iVar8 + DAT_00030cb0) = 0;
        }
        goto switchD_00030924_default;
      }
      piVar10 = *(int **)(iVar8 + DAT_00030cb4);
      UTIL_IntToByte(*piVar10,iVar9,8);
      iVar5 = **(int **)(iVar8 + DAT_00030cb8) + 1;
      **(int **)(iVar8 + DAT_00030cb8) = iVar5;
      UTIL_IntToByte(**(int **)(iVar8 + DAT_00030cb0) - iVar5,iVar9,0xc);
      iVar9 = *piVar10;
    }
    makeWriteDataBuffer(iVar9);
    goto switchD_00030924_default;
  case 4:
    iVar9 = getNetworkStruct();
    iVar9 = iVar9 + 0x10;
    UTIL_IntToByte(4,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 == 4) {
      **(undefined4 **)(iVar8 + DAT_00030cb0) = 0;
      goto switchD_00030924_default;
    }
    if (param_2 != 5) goto switchD_00030924_default;
    uVar7 = 0xc;
    iVar5 = **(int **)(iVar8 + DAT_00030cb0) - **(int **)(iVar8 + DAT_00030cb8);
    goto LAB_00030f4a;
  case 5:
    iVar5 = getNetworkStruct();
    iVar8 = iVar5 + 0x10;
    UTIL_IntToByte(5,iVar8,0);
    UTIL_IntToByte(param_2,iVar8,4);
    UTIL_IntToByte(0,iVar8,8);
    UTIL_IntToByte(0,iVar8,0xc);
    if ((param_2 == 1) || (param_2 == 2)) {
      FUN_0002f01c(iVar5);
      goto switchD_00030924_default;
    }
    if (param_2 != 0) goto switchD_00030924_default;
    break;
  case 6:
    iVar5 = getNetworkStruct();
    iVar9 = iVar5 + 0x10;
    UTIL_IntToByte(6,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 0) {
      if (param_2 != 1) goto switchD_00030924_default;
      iVar8 = getGetGiftListStruct();
      UTIL_IntToByte(*(undefined4 *)(iVar8 + 4),iVar9,0x14);
      iVar5 = 4;
      goto LAB_00030f48;
    }
    break;
  case 7:
    iVar9 = getNetworkStruct();
    iVar9 = iVar9 + 0x10;
    UTIL_IntToByte(7,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 1) goto switchD_00030924_default;
    iVar8 = getGetGiftListStruct();
    iVar5 = getSelectIndex();
    UTIL_IntToByte(*(undefined4 *)(iVar8 + (iVar5 + 10) * 4 + 4),iVar9,0x14);
    iVar5 = 4;
    goto LAB_00030f48;
  case 8:
    iVar5 = getNetworkStruct();
    uVar7 = 8;
    goto LAB_00030d44;
  case 9:
    iVar8 = getNetworkStruct();
    uVar7 = 9;
    goto LAB_00030d8a;
  case 10:
    iVar5 = getNetworkStruct();
    iVar9 = iVar5 + 0x10;
    UTIL_IntToByte(10,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 0) {
      if (param_2 != 1) goto switchD_00030924_default;
      pcVar2 = (char *)getPhoneNumber();
      sVar3 = strlen(pcVar2);
      UTIL_IntToByte(sVar3,iVar9,0x14);
      pvVar4 = (void *)getPhoneNumber();
      memcpy((void *)(iVar5 + 0x28),pvVar4,sVar3);
      iVar8 = isThisTouchPhone();
      UTIL_IntToByte(iVar8 != 0,iVar9,sVar3 + 0x18);
      iVar5 = sVar3 + 8;
      goto LAB_00030f48;
    }
    break;
  case 0xb:
    iVar5 = getNetworkStruct();
    uVar7 = 0xb;
LAB_00030d44:
    iVar9 = iVar5 + 0x10;
    UTIL_IntToByte(uVar7,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 0) {
      if (param_2 != 1) goto switchD_00030924_default;
      iVar5 = 0;
      goto LAB_00030f48;
    }
    break;
  case 0xc:
    iVar8 = getNetworkStruct();
    uVar7 = 0xc;
LAB_00030d8a:
    iVar9 = iVar8 + 0x10;
    UTIL_IntToByte(uVar7,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 1) goto switchD_00030924_default;
    uVar7 = getSelectIndex();
    UTIL_IntToByte(uVar7,iVar9,0x14);
    iVar5 = getCashItemListTempStruct();
    iVar1 = getSelectIndex();
    UTIL_IntToByte(*(undefined4 *)(iVar1 * 4 + iVar5),iVar9,0x18);
    pcVar2 = (char *)getPhoneNumber();
    sVar3 = strlen(pcVar2);
    UTIL_IntToByte(sVar3,iVar9,0x1c);
    pvVar4 = (void *)getPhoneNumber();
    memcpy((void *)(iVar8 + 0x30),pvVar4,sVar3);
    iVar8 = isThisTouchPhone();
    UTIL_IntToByte(iVar8 != 0,iVar9,sVar3 + 0x20);
    iVar5 = sVar3 + 0x10;
    goto LAB_00030f48;
  case 0xd:
    iVar5 = getNetworkStruct();
    iVar9 = iVar5 + 0x10;
    UTIL_IntToByte(0xd,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 0) {
      if (param_2 != 1) goto switchD_00030924_default;
      *(undefined1 *)(iVar5 + 0x24) = **(undefined1 **)(iVar8 + DAT_00030f64);
      iVar5 = 1;
      goto LAB_00030f48;
    }
    break;
  case 0xe:
    iVar1 = getNetworkStruct();
    iVar9 = iVar1 + 0x10;
    UTIL_IntToByte(0xe,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 1) goto switchD_00030924_default;
    pcVar2 = (char *)getPhoneNumber();
    sVar3 = strlen(pcVar2);
    UTIL_IntToByte(sVar3,iVar9,0x14);
    pvVar4 = (void *)getPhoneNumber();
    memcpy((void *)(iVar1 + 0x28),pvVar4,sVar3);
    iVar5 = isThisTouchPhone();
    UTIL_IntToByte(iVar5 != 0,iVar9,sVar3 + 0x18);
    iVar5 = getCashDungeonTempStruct();
    *(undefined1 *)(iVar1 + sVar3 + 0x2c) = *(undefined1 *)(iVar5 + 4);
    iVar5 = sVar3 + 10;
    *(undefined1 *)(iVar1 + sVar3 + 0x2d) = **(undefined1 **)(iVar8 + DAT_00030f64);
    goto LAB_00030f48;
  case 0xf:
    iVar8 = getNetworkStruct();
    iVar9 = iVar8 + 0x10;
    UTIL_IntToByte(0xf,iVar9,0);
    UTIL_IntToByte(param_2,iVar9,4);
    UTIL_IntToByte(0,iVar9,8);
    UTIL_IntToByte(0,iVar9,0xc);
    if (param_2 != 1) goto switchD_00030924_default;
    pcVar2 = (char *)getPhoneNumber();
    sVar3 = strlen(pcVar2);
    UTIL_IntToByte(sVar3,iVar9,0x14);
    pvVar4 = (void *)getPhoneNumber();
    memcpy((void *)(iVar8 + 0x28),pvVar4,sVar3);
    iVar5 = sVar3 + 4;
LAB_00030f48:
    uVar7 = 8;
LAB_00030f4a:
    UTIL_IntToByte(iVar5,iVar9,uVar7);
  default:
    goto switchD_00030924_default;
  }
  FUN_0002d108(iVar5);
switchD_00030924_default:
  puVar6 = (undefined1 *)getNetworkStruct();
  *puVar6 = 2;
  setNetNoTouchTime();
  setNetEmptyPacketSendTime();
  setDeadServerTime();
  return CONCAT44(local_1c,param_1);
}

