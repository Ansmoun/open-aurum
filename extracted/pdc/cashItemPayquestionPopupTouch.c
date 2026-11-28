// cashItemPayquestionPopupTouch @ 000303b4

undefined8 cashItemPayquestionPopupTouch(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  byte *pbVar5;
  undefined4 local_18;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getPopupArea();
  iVar3 = readyTouchPress();
  local_18 = param_1;
  local_14 = param_2;
  if (iVar3 != 0) goto LAB_00030422;
  local_18 = *(undefined4 *)(iVar2 + 0x30);
  local_14 = *(undefined4 *)(iVar2 + 0x34);
  iVar3 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 0x20),
                           *(undefined4 *)(iVar2 + 0x24));
  if (iVar3 == 0) {
    local_18 = *(undefined4 *)(iVar2 + 0x30);
    local_14 = *(undefined4 *)(iVar2 + 0x34);
    iVar2 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 0x28),
                             *(undefined4 *)(iVar2 + 0x2c));
    if (iVar2 == 0) goto LAB_00030422;
    pbVar5 = *(byte **)(DAT_00030428 + 0x3040c);
    bVar4 = *pbVar5;
    if (bVar4 != 1) goto LAB_0003041c;
  }
  else {
    pbVar5 = *(byte **)(DAT_00030424 + 0x303e8);
    bVar4 = *pbVar5;
    if (bVar4 != 0) {
LAB_0003041c:
      *pbVar5 = bVar4 ^ 1;
      goto LAB_00030422;
    }
  }
  pressTouchKeyEvent(0xfffffffb);
LAB_00030422:
  return CONCAT44(local_14,local_18);
}

