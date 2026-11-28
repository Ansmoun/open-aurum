// drawGameUIActiveBox @ 000717a4

void drawGameUIActiveBox(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        ,undefined4 param_5,int param_6)

{
  undefined4 *puVar1;
  undefined4 local_18;
  undefined4 local_14 [2];
  
  local_18 = param_2;
  local_14[0] = param_1;
  GRP_SetAlign(local_14,&local_18,param_3,param_4,param_5);
  puVar1 = *(undefined4 **)(DAT_0007180c + 0x717c8);
  *(undefined1 *)(puVar1 + 8) = 1;
  puVar1[9] = 0xff;
  puVar1[2] = 0x1e;
  puVar1[3] = 0x1e;
  puVar1[4] = 10;
  puVar1[5] = 10;
  puVar1[6] = 10;
  puVar1[7] = 10;
  puVar1[10] = 0;
  if (param_6 == 0xc) {
    *puVar1 = 0x32;
    puVar1[1] = 0;
  }
  drawGameUIBase4EdgeBox
            (local_14[0],local_18,param_3,param_4,
             *(undefined4 *)(*(int *)(DAT_00071810 + 0x717f8) + 8),puVar1);
  return;
}

