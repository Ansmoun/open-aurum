// gamePlayingKeyReleased @ 00057274

void gamePlayingKeyReleased(void)

{
  if (**(char **)(gamePlayingKeyReleased + DAT_00057298 + 6) == '\x01') {
    **(undefined1 **)(DAT_0005729c + 0x5728a) = 1;
  }
  **(undefined1 **)(DAT_000572a0 + 0x57294) = 8;
  return;
}

