// clearAllUiEffects @ 0005b4b4

void clearAllUiEffects(void)

{
  initDamagePrint();
  clearMissile();
  setShake(0,0);
  releaseAllEffectObjects();
  releaseAllSkillObjects();
  return;
}

