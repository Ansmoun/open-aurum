// drawGameUIDialogueBox @ 000718ac

void drawGameUIDialogueBox
               (int param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
               int param_6,int param_7)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 local_20;
  int local_1c [2];
  
  puVar4 = (undefined4 *)(DAT_00071958 + 0x718c6);
  local_20 = param_2;
  local_1c[0] = param_1;
  GRP_SetAlign(local_1c,&local_20,param_3,param_4,param_5);
  puVar4 = (undefined4 *)*puVar4;
  *(undefined1 *)(puVar4 + 8) = 0;
  puVar4[9] = 0xff;
  if (param_6 == 0xe) {
    puVar4[2] = 0x14;
    puVar4[3] = 0x30;
    *puVar4 = 0;
    puVar4[1] = 0;
    uVar1 = DAT_0007195c;
    puVar4[4] = 7;
    puVar4[5] = 0x18;
    puVar4[6] = 6;
    puVar4[10] = uVar1;
    puVar4[7] = 0x10;
    puVar4[9] = 0xcc;
  }
  if (param_7 == 1) {
    iVar2 = __divsi3(param_3 * 0x1e,100);
    iVar2 = iVar2 + 0x2a;
  }
  else {
    if (param_7 != 2) {
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00071932;
    }
    iVar2 = __divsi3(param_3 * 0x46,100);
    iVar2 = iVar2 + -0x2a;
  }
  iVar3 = 0x17;
LAB_00071932:
  drawGameUIBaseDialogueBox
            (local_1c[0],local_20,param_3,param_4,
             *(undefined4 *)(*(int *)(DAT_00071960 + 0x7193a) + 8),puVar4,
             (local_1c[0] + iVar2) - (iVar3 >> 1),iVar3);
  return;
}

