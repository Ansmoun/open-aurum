// setGameSpeed @ 0005f0a0

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005f0ae) */
/* WARNING: Removing unreachable block (ram,0x0005f0ae) */

void setGameSpeed(int param_1)

{
  undefined2 uVar1;
  
  if (param_1 - 1U < 5) {
    switch(param_1) {
    case 1:
      uVar1 = 0x46;
      break;
    case 2:
      uVar1 = 0x37;
      break;
    case 3:
      uVar1 = 0x28;
      break;
    case 4:
      uVar1 = 0x19;
      break;
    case 5:
      uVar1 = 10;
    }
    **(undefined2 **)(DAT_0005f0d0 + 0x5f0ae) = uVar1;
  }
  return;
}

