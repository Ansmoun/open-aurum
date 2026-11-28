// checkHaveEvent @ 00034640

bool checkHaveEvent(int param_1)

{
  return *(int *)(param_1 + DAT_00034650) != *(int *)(param_1 + DAT_00034654);
}

