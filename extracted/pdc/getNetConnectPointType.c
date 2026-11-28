// getNetConnectPointType @ 0007b08c

int getNetConnectPointType(void)

{
  return (int)*(char *)(*(int *)(getNetConnectPointType + DAT_0007b09c + 6) + 2);
}

