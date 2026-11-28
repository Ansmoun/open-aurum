// resetCardEffect @ 000576de

void resetCardEffect(int param_1)

{
  if (*(char *)(param_1 + 0xd4) == '\"') {
    setUnitStatus(param_1,0);
    *(undefined1 *)(param_1 + 0xc9) = 0;
  }
  *(undefined1 *)(param_1 + 0xd4) = 0xff;
  *(undefined2 *)(param_1 + 0xd6) = 0xffff;
  *(undefined1 *)(param_1 + 0xd5) = 0xff;
  return;
}

