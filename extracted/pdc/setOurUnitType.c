// setOurUnitType @ 0006975c

void setOurUnitType(int param_1,undefined2 param_2)

{
  *(undefined1 *)(param_1 + 0x96) = 0;
  *(undefined1 *)(param_1 + 0x97) = 0;
  *(undefined2 *)(param_1 + 2) = param_2;
  *(undefined2 *)(param_1 + 0x90) = 1;
  *(undefined1 *)(param_1 + 0xc9) = 0;
  *(undefined1 *)(param_1 + 0x82) = 0;
  setUnitImageNumber();
  return;
}

