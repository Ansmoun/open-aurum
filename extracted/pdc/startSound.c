// startSound @ 00068a94

void startSound(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = getAudioChanelType();
  if (iVar1 == 0) {
    iVar1 = JNI_IsPlayingBGMSound();
    if (iVar1 == 0) {
      BGM_ReleaseResource();
      BGM_LoadResource(param_1);
      BGM_PlayMusic(param_2 != 0);
    }
  }
  else {
    SND_PlaySound(param_1,param_2 != 0);
  }
  return;
}

