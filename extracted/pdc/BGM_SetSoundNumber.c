// BGM_SetSoundNumber @ 0007c114

void BGM_SetSoundNumber(undefined4 param_1)

{
  **(undefined4 **)(BGM_SetSoundNumber + DAT_0007c120 + 6) = param_1;
  return;
}

