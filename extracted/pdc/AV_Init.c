// AV_Init @ 0007c144

void AV_Init(void)

{
  int iVar1;
  int iVar2;
  
  BGM_SetSoundNumber(0xffffffff);
  iVar2 = 0;
  do {
    iVar1 = getAudioChanelType(iVar2);
    if (iVar1 != 0) {
      JNI_loadEffectSound(iVar2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 0x20);
  return;
}

