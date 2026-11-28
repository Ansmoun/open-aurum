// setItemSelectIndex @ 000382f8

void setItemSelectIndex(int param_1)

{
  **(undefined2 **)(setItemSelectIndex + DAT_00038318 + 6) = (short)param_1;
  if (**(int **)(DAT_0003831c + 0x38306) != 0) {
    **(short **)(DAT_00038320 + 0x38314) =
         (short)*(char *)(**(int **)(DAT_0003831c + 0x38306) + param_1);
  }
  return;
}

