// NET_CloseSocket1 @ 0007b2a0

void NET_CloseSocket1(int param_1)

{
  char cVar1;
  undefined1 *puVar2;
  
  puVar2 = *(undefined1 **)(DAT_0007b2d8 + 0x7b2aa);
  *puVar2 = 0;
  if (param_1 != 0) {
    puVar2[1] = 0;
    return;
  }
  cVar1 = puVar2[1];
  if (cVar1 != '\x02') {
    if (cVar1 == '\x03') {
      setNetPopupDisConnect();
      goto LAB_0007b2d2;
    }
    if (cVar1 != '\x01') goto LAB_0007b2d2;
  }
  setNetPopupFailConnect();
LAB_0007b2d2:
  puVar2[1] = 0;
  return;
}

