// readyTouchPress @ 00032d60

bool readyTouchPress(void)

{
  return *(char *)(*(int *)(readyTouchPress + DAT_00032d70 + 6) + 0x10) != '\0';
}

