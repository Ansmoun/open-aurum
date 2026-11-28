// MC_knlFree @ 0007bfc4

void MC_knlFree(void *param_1)

{
  if (param_1 != (void *)0x0) {
    free(param_1);
  }
  return;
}

