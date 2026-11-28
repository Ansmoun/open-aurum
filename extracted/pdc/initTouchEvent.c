// initTouchEvent @ 00032e50

void initTouchEvent(void)

{
  updateTouchPressCounter();
  if (*(char *)(*(int *)(DAT_00032e68 + 0x32e5c) + 0x10) == '\0') {
    *(undefined1 *)(*(int *)(DAT_00032e68 + 0x32e5c) + 0x10) = 1;
  }
  return;
}

