// stop @ 00068b48

void stop(void)

{
  SND_StopSound();
  if (**(char **)(DAT_00068b60 + 0x68b54) != '\0') {
    **(char **)(DAT_00068b60 + 0x68b54) = '\0';
  }
  return;
}

