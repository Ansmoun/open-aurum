// GL_DrawSubImage @ 0007da80

void GL_DrawSubImage(undefined4 param_1,int param_2,undefined4 param_3,int param_4,
                    undefined4 *param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                    char param_9)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  int local_20;
  undefined4 local_1c [2];
  
  iVar9 = DAT_0007db80;
  local_20 = param_2;
  local_1c[0] = param_1;
  GRP_SetAlign(local_1c,&local_20,param_3,param_4,param_8);
  iVar9 = iVar9 + 0x7daaa;
  local_20 = (**(int **)(iVar9 + DAT_0007db84) - param_4) - local_20;
  glPushMatrix();
  glEnable(DAT_0007db88);
  glEnable(DAT_0007db8c);
  glBindTexture(DAT_0007db88,*param_5);
  puVar8 = *(undefined4 **)(iVar9 + DAT_0007db90);
  iVar1 = __aeabi_fcmpge(*puVar8,0x3f800000);
  if (iVar1 == 0) {
    uVar3 = 1;
    uVar2 = DAT_0007db94;
    if (param_9 != '\0') goto LAB_0007daf2;
  }
  else {
    uVar2 = 1;
  }
  uVar3 = DAT_0007db98;
LAB_0007daf2:
  glBlendFunc(uVar2,uVar3);
  glColor4f(0x3f800000,0x3f800000,0x3f800000,*puVar8);
  uVar2 = __floatsisf(local_1c[0]);
  uVar3 = __floatsisf(local_20);
  uVar4 = __floatsisf(param_3);
  uVar5 = __floatsisf(param_4);
  uVar6 = __floatsisf(param_6);
  uVar7 = __floatsisf(param_7);
  GL_DrawTexture(uVar2,uVar3,uVar4,uVar5,param_5,uVar6,uVar7,0x3f800000);
  glDisable(DAT_0007db8c);
  glDisable(DAT_0007db88);
  glPopMatrix();
  glColor4f(**(undefined4 **)(iVar9 + DAT_0007db9c),**(undefined4 **)(iVar9 + DAT_0007dba0),
            **(undefined4 **)(iVar9 + DAT_0007dba4),*puVar8);
  GL_SetAlpha(0xff);
  glBlendFunc(DAT_0007db94,DAT_0007db98);
  return;
}

