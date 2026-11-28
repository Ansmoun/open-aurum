// NET_InitNetwork @ 0007e3f4

undefined4 NET_InitNetwork(void)

{
  undefined4 *__s;
  
  __s = (undefined4 *)getNetworkP();
  memset(__s,0,DAT_0007e418);
  *__s = 0xffffffff;
  *(undefined1 *)(__s + 1) = 0;
  *(undefined1 *)((int)__s + 5) = 0;
  *(undefined1 *)((int)__s + 6) = 0;
  return 1;
}

