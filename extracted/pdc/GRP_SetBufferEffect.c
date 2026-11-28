// GRP_SetBufferEffect @ 00079788

void GRP_SetBufferEffect(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        ,undefined1 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8
                        ,undefined4 param_9)

{
  undefined1 *puVar1;
  
  puVar1 = *(undefined1 **)(DAT_000797b0 + 0x79794);
  *(undefined4 *)(puVar1 + 0x20) = param_4;
  *puVar1 = param_5;
  *(undefined4 *)(puVar1 + 0x14) = param_1;
  *(undefined4 *)(puVar1 + 4) = param_6;
  *(undefined4 *)(puVar1 + 0x18) = param_2;
  *(undefined4 *)(puVar1 + 0x1c) = param_3;
  *(undefined4 *)(puVar1 + 8) = param_7;
  *(undefined4 *)(puVar1 + 0xc) = param_8;
  *(undefined4 *)(puVar1 + 0x10) = param_9;
  return;
}

