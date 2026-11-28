// getSortIndex @ 000730d4

int getSortIndex(uint param_1)

{
  if (**(char **)(getSortIndex + DAT_000730f0 + 6) != '\0') {
    param_1 = (uint)*(ushort *)(param_1 * 2 + *(int *)(DAT_000730f4 + 0x730e8));
  }
  return (int)(short)param_1;
}

