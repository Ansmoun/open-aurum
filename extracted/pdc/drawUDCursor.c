// drawUDCursor @ 00070c10

longlong drawUDCursor(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6)

{
  GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_00070c3c + 0x70c1e) + 0x18),param_1 + param_3 + -0x14,
                param_2 + (param_4 >> 1) + param_6 * (param_4 + param_5));
  return (ulonglong)param_2 << 0x20;
}

