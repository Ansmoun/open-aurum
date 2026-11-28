// pressTouchKeyEvent @ 00032f88

void pressTouchKeyEvent(undefined4 param_1)

{
  if (**(char **)(pressTouchKeyEvent + DAT_00032fa4 + 6) == '\0') {
    **(char **)(pressTouchKeyEvent + DAT_00032fa4 + 6) = '\x01';
    **(undefined4 **)(DAT_00032fa8 + 0x32f9e) = param_1;
  }
  return;
}

