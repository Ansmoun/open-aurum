// GL_DrawShadowImage @ 0007e020

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007e0cc) */
/* WARNING: Removing unreachable block (ram,0x0007e0cc) */

void GL_DrawShadowImage(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6,undefined4 param_7,char param_8)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  int local_20;
  undefined4 local_1c [2];
  
  local_20 = param_2;
  local_1c[0] = param_1;
  uVar1 = GL_GetScale();
  uVar2 = __floatsisf(param_3);
  uVar3 = __floatsisf(param_4);
  __mulsf3(uVar3,uVar1);
  iVar4 = __fixsfsi();
  __mulsf3(uVar2,uVar1);
  uVar1 = __fixsfsi();
  iVar9 = DAT_0007e158;
  GRP_SetAlign(local_1c,&local_20,uVar1,iVar4,param_6);
  iVar9 = iVar9 + 0x7e078;
  local_20 = (**(int **)(iVar9 + DAT_0007e15c) - iVar4) - local_20;
  glPushMatrix();
  glEnable(DAT_0007e160);
  glEnable(DAT_0007e164);
  puVar8 = *(undefined4 **)(iVar9 + DAT_0007e168);
  iVar4 = __aeabi_fcmpge(*puVar8,0x3f800000);
  if (iVar4 == 0) {
    uVar5 = 1;
    uVar1 = DAT_0007e16c;
    if (param_8 == '\0') goto LAB_0007e0b2;
  }
  else {
    uVar1 = 1;
LAB_0007e0b2:
    uVar5 = DAT_0007e170;
  }
  glBlendFunc(uVar1,uVar5);
  puVar11 = *(undefined4 **)(iVar9 + DAT_0007e174);
  puVar12 = *(undefined4 **)(iVar9 + DAT_0007e178);
  puVar10 = *(undefined4 **)(iVar9 + DAT_0007e17c);
  switch(param_7) {
  case 1:
  case 2:
  case 4:
  case 5:
    uVar1 = *puVar11;
    uVar5 = *puVar12;
    uVar6 = *puVar10;
    uVar7 = *puVar8;
    break;
  case 6:
  case 7:
    glBlendFunc(DAT_0007e16c,1);
  case 0:
  case 3:
    uVar7 = *puVar8;
    uVar1 = 0x3f800000;
    uVar5 = 0x3f800000;
    uVar6 = 0x3f800000;
    break;
  default:
    goto switchD_0007e0cc_default;
  }
  glColor4f(uVar1,uVar5,uVar6,uVar7);
switchD_0007e0cc_default:
  uVar1 = __floatsisf(local_1c[0]);
  uVar5 = __floatsisf(local_20);
  GL_DrawShadowTexture(uVar1,uVar5,uVar2,uVar3,param_5);
  glDisable(DAT_0007e164);
  glDisable(DAT_0007e160);
  glPopMatrix();
  glColor4f(*puVar11,*puVar12,*puVar10,*puVar8);
  GL_SetAlpha(0xff);
  GL_SetRotate(0);
  GL_SetScale(0x3f800000);
  GL_SetFlipType(0);
  glBlendFunc(DAT_0007e16c,DAT_0007e170);
  return;
}

