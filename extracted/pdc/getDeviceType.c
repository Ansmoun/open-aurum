// getDeviceType @ 0007c0b0

int getDeviceType(void)

{
  return (int)**(char **)(getDeviceType + DAT_0007c0c0 + 6);
}

