// drawSimpleText @ 000722ac

undefined8
drawSimpleText(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
              undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = param_2;
  uVar2 = param_3;
  GL_SetColor(param_7);
  GL_DrawMultiString(param_1,param_2,param_3,param_6,param_4,uVar1,uVar2);
  return CONCAT44(uVar1,param_4);
}

