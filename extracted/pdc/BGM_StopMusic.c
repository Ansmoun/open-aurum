// BGM_StopMusic @ 0007c124

void BGM_StopMusic(void)

{
  BGM_SetSoundNumber(0xffffffff);
  JNI_StopBGMSound();
  return;
}

