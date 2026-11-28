// searchSwordUnitAttack @ 0005bef0

void searchSwordUnitAttack(undefined4 param_1)

{
  setUnitAttackDirection();
  setUnitStatus(param_1,2);
  setCombo();
  **(undefined1 **)(DAT_0005bf1c + 0x5bf0c) = 0;
  **(undefined4 **)(DAT_0005bf20 + 0x5bf16) = 1;
  return;
}

