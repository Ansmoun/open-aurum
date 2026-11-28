// returnUnitToPool @ 00056d64

void returnUnitToPool(undefined4 param_1)

{
  freeMyHead();
  freeMyBody(param_1);
  freeMyHelmet(param_1);
  freeMySword(param_1);
  freeMyShield(param_1);
  freeMyArmor(param_1);
  freeMyRighthand(param_1);
  freeMyLefthand(param_1);
  freeMyBoots(param_1);
  freeMyEtclayer(param_1);
  freeMyAnim(param_1);
  clearMyField(param_1);
  **(undefined4 **)(DAT_00056dbc + 0x56db6) = 0;
  return;
}

