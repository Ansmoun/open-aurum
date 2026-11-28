// initPopupInfo @ 0003cb30

void initPopupInfo(void)

{
  memset(*(void **)(DAT_0003cb80 + 0x3cb3c),0,0x38);
  memset(*(void **)(DAT_0003cb84 + 0x3cb4a),0,0x28c);
  memset(*(void **)(DAT_0003cb88 + 0x3cb5a),0,0x18);
  memset(*(void **)(DAT_0003cb8c + 0x3cb68),0,0x24);
  setPopupType(0);
  setProcessingType(0);
  setPopupNextStepType(0);
  return;
}

