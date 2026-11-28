// updateEventPlayTime @ 0003771c

undefined8 updateEventPlayTime(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  char *pcVar5;
  undefined8 uVar6;
  undefined4 local_10;
  
  pcVar5 = *(char **)(DAT_0003777c + 0x37724);
  local_10 = param_1;
  if (*pcVar5 != '\0') {
    uVar6 = getCurrentMilliseconds();
    uVar1 = (int)((ulonglong)uVar6 >> 0x20) - *(int *)(pcVar5 + 0xc);
    uVar2 = (uint)((uint)uVar6 < *(uint *)(pcVar5 + 8));
    if ((0 < (int)(uVar1 - uVar2)) ||
       ((uVar1 == uVar2 && (DAT_00037780 < (uint)uVar6 - *(uint *)(pcVar5 + 8))))) {
      uVar6 = getCurrentMilliseconds();
      iVar4 = *(int *)(pcVar5 + 4);
      *(undefined8 *)(pcVar5 + 8) = uVar6;
      *(int *)(pcVar5 + 4) = iVar4 + -1;
      if (iVar4 + -1 < 1) {
        local_10 = 0;
        putEvent(*(undefined4 *)(DAT_00037784 + 0x3775e),2,0x10,0x12);
        endEvenPlayTime();
        puVar3 = (undefined1 *)getCashDungeonPlayStruct();
        iVar4 = DAT_00037788;
        *puVar3 = 0;
        **(undefined2 **)(iVar4 + 0x37778) = 0;
      }
    }
  }
  return CONCAT44(param_2,local_10);
}

