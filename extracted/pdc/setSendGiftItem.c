// setSendGiftItem @ 0002efe4

void setSendGiftItem(int param_1,int param_2)

{
  void *__s;
  
  __s = *(void **)(DAT_0002f00c + 0x2eff0);
  memset(__s,0,0x6a);
  memcpy(__s,(void *)(param_1 + param_2 * 0x6a),0x6a);
  return;
}

