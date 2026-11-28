// abort @ 0002b034

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void abort(void)

{
  (*(code *)PTR_abort_00089ff4)();
  return;
}

