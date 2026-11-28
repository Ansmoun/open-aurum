// netInputPhoneNumberPopupTouch @ 00037d10

void netInputPhoneNumberPopupTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 local_48 [4];
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  puVar1 = (undefined4 *)getTouchEvent();
  local_48[0] = *(undefined4 *)(DAT_00037dbc + 0x37d22);
  local_48[1] = *(undefined4 *)(DAT_00037dbc + 0x37d26);
  local_48[2] = *(undefined4 *)(DAT_00037dbc + 0x37d2a);
  local_48[3] = *(undefined4 *)(DAT_00037dbc + 0x37d2e);
  uStack_38 = *(undefined4 *)(DAT_00037dbc + 0x37d32);
  uStack_34 = *(undefined4 *)(DAT_00037dbc + 0x37d36);
  local_30 = *(undefined4 *)(DAT_00037dbc + 0x37d3a);
  uStack_2c = *(undefined4 *)(DAT_00037dbc + 0x37d3e);
  uStack_28 = *(undefined4 *)(DAT_00037dbc + 0x37d42);
  local_24 = *(undefined4 *)(DAT_00037dbc + 0x37d46);
  uStack_20 = *(undefined4 *)(DAT_00037dbc + 0x37d4a);
  uStack_1c = *(undefined4 *)(DAT_00037dbc + 0x37d4e);
  iVar5 = **(int **)(DAT_00037dc0 + 0x37d38);
  iVar6 = **(int **)(DAT_00037dc4 + 0x37d40);
  iVar2 = readyTouchPress(local_24,uStack_2c,DAT_00037dbc + 0x37d52);
  if (iVar2 == 0) {
    uVar4 = 0;
    do {
      iVar2 = closePointToRect(*puVar1,puVar1[1],iVar5 + -0x43 + (uVar4 & 3) * 0x23,
                               iVar6 + 0x2b + ((int)uVar4 >> 2) * 0x19,0x1e,0x14);
      if (iVar2 != 0) {
        setPressNumberButton(uVar4);
        uVar3 = local_48[uVar4];
        goto LAB_00037db2;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 != 0xc);
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_00037dc8 + 0x37d9e) + -0x1f,0,0x1f,
                             0x1f);
    if (iVar2 != 0) {
      uVar3 = 0xfffffffb;
LAB_00037db2:
      pressTouchKeyEvent(uVar3);
    }
  }
  return;
}

