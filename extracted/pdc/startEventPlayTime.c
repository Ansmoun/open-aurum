// startEventPlayTime @ 000361a8

void startEventPlayTime(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined8 uVar2;
  
  puVar1 = *(undefined1 **)(DAT_000361c4 + 0x361b4);
  *puVar1 = 1;
  *(undefined4 *)(puVar1 + 4) = param_1;
  uVar2 = getCurrentMilliseconds();
  *(undefined4 *)(puVar1 + 0x10) = param_1;
  *(undefined8 *)(puVar1 + 8) = uVar2;
  return;
}

