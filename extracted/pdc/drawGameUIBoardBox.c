// drawGameUIBoardBox @ 00071814

void drawGameUIBoardBox(undefined4 param_1,int param_2,undefined4 param_3,int param_4,
                       undefined4 param_5,int param_6)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int local_20;
  undefined4 local_1c [2];
  
  puVar2 = (undefined4 *)(DAT_0007189c + 0x7182e);
  local_20 = param_2;
  local_1c[0] = param_1;
  GRP_SetAlign(local_1c,&local_20,param_3,param_4,param_5);
  puVar2 = (undefined4 *)*puVar2;
  *(undefined1 *)(puVar2 + 8) = 0;
  puVar2[9] = 0xff;
  if (param_6 == 0xd) {
    puVar2[2] = 0x1e;
    puVar2[1] = 0;
    uVar1 = DAT_000718a0;
    puVar2[3] = 0x23;
    puVar2[4] = 5;
    puVar2[5] = 5;
    puVar2[6] = 0xd;
    puVar2[7] = 0xd;
    *puVar2 = 0x14;
    puVar2[10] = uVar1;
  }
  drawGameUIBase4EdgeBox
            (local_1c[0],local_20,param_3,param_4,
             *(undefined4 *)(*(int *)(DAT_000718a4 + 0x7186a) + 8),puVar2);
  GRP_SetColor(DAT_000718a8);
  GRP_FillBox(local_1c[0],((param_4 + local_20) - puVar2[5]) + -0xc,param_3,0xc,0,0);
  return;
}

