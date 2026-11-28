// BGM_GetSoundNumber @ 0007c168

undefined4 BGM_GetSoundNumber(void)

{
  return **(undefined4 **)(BGM_GetSoundNumber + DAT_0007c174 + 6);
}

