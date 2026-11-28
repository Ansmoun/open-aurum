// GL_DrawTextureEX @ 0007d288

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007d774) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007d368) */
/* WARNING: Removing unreachable block (ram,0x0007d774) */
/* WARNING: Removing unreachable block (ram,0x0007d368) */

void GL_DrawTextureEX(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     undefined4 *param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                     int param_9)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 local_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  uVar1 = GL_GetFlipType();
  uVar2 = __floatunsisf(param_5[1]);
  uVar3 = __divsf3(param_6,uVar2);
  uVar4 = __addsf3(param_6,param_3);
  uVar2 = __divsf3(uVar4,uVar2);
  uVar4 = __floatunsisf(param_5[2]);
  uVar5 = __divsf3(param_7,uVar4);
  uVar6 = __addsf3(param_7,param_4);
  uVar4 = __divsf3(uVar6,uVar4);
  uVar6 = __mulsf3(param_3,param_8);
  iVar7 = __mulsf3(uVar6,0x3f000000);
  uVar6 = __mulsf3(param_4,param_8);
  iVar8 = __mulsf3(uVar6,0x3f000000);
  local_34 = iVar8 + -0x80000000;
  local_38 = iVar7 + -0x80000000;
  local_58 = uVar3;
  local_54 = uVar4;
  local_50 = uVar2;
  local_4c = uVar4;
  local_48 = uVar3;
  local_44 = uVar5;
  local_40 = uVar2;
  local_3c = uVar5;
  local_30 = iVar7;
  local_2c = local_34;
  local_28 = local_38;
  local_24 = iVar8;
  local_20 = iVar7;
  local_1c = iVar8;
  glEnableClientState(DAT_0007d6b8);
  glEnableClientState(DAT_0007d6bc);
  glVertexPointer(2,DAT_0007d6c0,0,&local_38);
  iVar9 = DAT_0007d6c4;
  glTexCoordPointer(2,DAT_0007d6c0,0,&local_58);
  iVar9 = iVar9 + 0x7d362;
  switch(param_9) {
  case 1:
  case 4:
  case 5:
    uVar5 = **(undefined4 **)(iVar9 + DAT_0007d74c);
    uVar2 = **(undefined4 **)(iVar9 + DAT_0007d740);
    uVar3 = **(undefined4 **)(iVar9 + DAT_0007d744);
    uVar4 = **(undefined4 **)(iVar9 + DAT_0007d748);
    break;
  case 2:
    local_68 = *(undefined4 *)(DAT_0007d6c8 + 0x7d386);
    local_64 = *(undefined4 *)(DAT_0007d6c8 + 0x7d38a);
    local_60 = *(undefined4 *)(DAT_0007d6c8 + 0x7d38e);
    local_5c = *(undefined4 *)(DAT_0007d6c8 + 0x7d392);
    glTexEnvi(0x2300,0x2200,DAT_0007d6cc);
    glTexEnvi(0x2300,DAT_0007d6d0,DAT_0007d6d4);
    glTexEnvi(0x2300,DAT_0007d6d8,DAT_0007d6dc);
    glTexEnvi(0x2300,DAT_0007d6e0,DAT_0007d6e4);
    glTexEnvi(0x2300,DAT_0007d6e8,DAT_0007d6e4);
    glTexEnvi(0x2300,DAT_0007d6ec,DAT_0007d6f0);
    glTexEnvi(0x2300,DAT_0007d6f4,DAT_0007d6dc);
    glTexEnvfv(0x2300,DAT_0007d6f8,&local_68);
    glActiveTexture(DAT_0007d6fc);
    glEnable(DAT_0007d700);
    glBindTexture(DAT_0007d700,*param_5);
    glTexEnvi(0x2300,0x2200,DAT_0007d6cc);
    glTexEnvi(0x2300,DAT_0007d6d0,DAT_0007d704);
    glTexEnvi(0x2300,DAT_0007d6d8,DAT_0007d708);
    glTexEnvi(0x2300,DAT_0007d6e0,DAT_0007d70c);
    glTexEnvi(0x2300,DAT_0007d6ec,DAT_0007d6f0);
    glTexEnvi(0x2300,DAT_0007d6f4,DAT_0007d708);
    uVar5 = 0x3f000000;
    uVar2 = DAT_0007d710;
    uVar3 = DAT_0007d714;
    uVar4 = DAT_0007d718;
    break;
  case 3:
    local_88 = *(undefined4 *)(DAT_0007d71c + 0x7d466);
    uStack_84 = *(undefined4 *)(DAT_0007d71c + 0x7d46a);
    uStack_80 = *(undefined4 *)(DAT_0007d71c + 0x7d46e);
    local_7c = *(undefined4 *)(DAT_0007d71c + 0x7d472);
    local_78 = *(undefined4 *)(DAT_0007d71c + 0x7d476);
    uStack_74 = *(undefined4 *)(DAT_0007d71c + 0x7d47a);
    uStack_70 = *(undefined4 *)(DAT_0007d71c + 0x7d47e);
    local_6c = *(undefined4 *)(DAT_0007d71c + 0x7d482);
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0x3f800000;
    glTexEnvi(0x2300,0x2200,DAT_0007d6cc);
    glTexEnvi(0x2300,DAT_0007d6d0,DAT_0007d6d4);
    glTexEnvi(0x2300,DAT_0007d6d8,DAT_0007d6dc);
    glTexEnvi(0x2300,DAT_0007d6e0,DAT_0007d6e4);
    glTexEnvi(0x2300,DAT_0007d6e8,DAT_0007d6e4);
    glTexEnvi(0x2300,DAT_0007d6ec,DAT_0007d6f0);
    glTexEnvi(0x2300,DAT_0007d6f4,DAT_0007d6dc);
    glTexEnvfv(0x2300,DAT_0007d6f8,&local_88);
    glActiveTexture(DAT_0007d6fc);
    glEnable(DAT_0007d700);
    glBindTexture(DAT_0007d700,*param_5);
    glTexEnvi(0x2300,0x2200,DAT_0007d6cc);
    glTexEnvi(0x2300,DAT_0007d6d0,DAT_0007d704);
    glTexEnvi(0x2300,DAT_0007d6d8,DAT_0007d708);
    glTexEnvi(0x2300,DAT_0007d6e0,DAT_0007d70c);
    glTexEnvi(0x2300,DAT_0007d6ec,DAT_0007d6f0);
    glTexEnvi(0x2300,DAT_0007d6f4,DAT_0007d708);
    glColor4f(DAT_0007d710,DAT_0007d714,DAT_0007d718,0x3f000000);
    glActiveTexture(DAT_0007d720);
    glEnable(DAT_0007d700);
    glBindTexture(DAT_0007d700,*param_5);
    glTexEnvi(0x2300,0x2200,DAT_0007d6cc);
    glTexEnvi(0x2300,DAT_0007d6d0,0x2100);
    glTexEnvi(0x2300,DAT_0007d6ec,DAT_0007d6f0);
    glTexEnvfv(0x2300,DAT_0007d6f8,&local_78);
    glTexEnvi(0x2300,DAT_0007d6d8,DAT_0007d6e4);
    glTexEnvi(0x2300,DAT_0007d724,0x300);
    glTexEnvi(0x2300,DAT_0007d6f4,DAT_0007d708);
    glTexEnvi(0x2300,DAT_0007d728,DAT_0007d72c);
    glTexEnvi(0x2300,DAT_0007d6e0,DAT_0007d708);
    glTexEnvi(0x2300,DAT_0007d730,0x300);
    glActiveTexture(DAT_0007d734);
    glEnable(DAT_0007d700);
    glBindTexture(DAT_0007d700,*param_5);
    glTexEnvi(0x2300,0x2200,DAT_0007d6cc);
    glTexEnvi(0x2300,DAT_0007d6d0,DAT_0007d6d4);
    glTexEnvi(0x2300,DAT_0007d6ec,DAT_0007d6f0);
    glTexEnvfv(0x2300,DAT_0007d6f8,&local_68);
    glTexEnvi(0x2300,DAT_0007d6d8,DAT_0007d6dc);
    glTexEnvi(0x2300,DAT_0007d724,0x300);
    glTexEnvi(0x2300,DAT_0007d6f4,DAT_0007d708);
    glTexEnvi(0x2300,DAT_0007d728,DAT_0007d72c);
    glTexEnvi(0x2300,DAT_0007d6e0,DAT_0007d708);
    glTexEnvi(0x2300,DAT_0007d730,0x300);
    glTexEnvi(0x2300,DAT_0007d6e8,DAT_0007d6e4);
    glTexEnvi(0x2300,DAT_0007d738,DAT_0007d73c);
    goto switchD_0007d368_default;
  case 6:
  case 7:
    glBlendFunc(DAT_0007d934,1);
  case 0:
    uVar5 = **(undefined4 **)(iVar9 + DAT_0007d938);
    uVar2 = 0x3f800000;
    uVar3 = 0x3f800000;
    uVar4 = 0x3f800000;
    break;
  default:
    goto switchD_0007d368_default;
  }
  glColor4f(uVar2,uVar3,uVar4,uVar5);
switchD_0007d368_default:
  switch(uVar1) {
  case 0:
    uVar1 = __addsf3(param_1,iVar7);
    uVar2 = __addsf3(param_2,iVar8);
    glTranslatef(uVar1,uVar2,0);
    break;
  case 1:
    uVar1 = __addsf3(param_1,iVar7);
    uVar2 = __addsf3(param_2,iVar8);
    glTranslatef(uVar1,uVar2,0);
    goto LAB_0007d882;
  case 2:
    uVar1 = __addsf3(param_1,iVar7);
    uVar2 = __addsf3(param_2,iVar8);
    glTranslatef(uVar1,uVar2,0);
    goto LAB_0007d8bc;
  case 3:
    uVar1 = __addsf3(param_1,iVar8);
    uVar2 = __addsf3(param_2,uVar6);
    uVar2 = __subsf3(uVar2,iVar7);
    glTranslatef(uVar1,uVar2,0);
    uVar1 = DAT_0007d93c;
    goto LAB_0007d84c;
  case 4:
    uVar1 = __addsf3(param_1,iVar7);
    uVar2 = __addsf3(param_2,iVar8);
    glTranslatef(uVar1,uVar2,0);
    uVar3 = 0;
    uVar4 = 0;
    uVar2 = 0x3f800000;
    uVar1 = DAT_0007d940;
    goto LAB_0007d8c6;
  case 5:
    uVar1 = __addsf3(param_1,iVar8);
    uVar2 = __addsf3(param_2,uVar6);
    uVar2 = __subsf3(uVar2,iVar7);
    glTranslatef(uVar1,uVar2,0);
    uVar1 = DAT_0007d944;
LAB_0007d84c:
    uVar3 = 0;
    uVar4 = 0;
    uVar2 = DAT_0007d948;
    goto LAB_0007d8c6;
  case 6:
    uVar1 = __addsf3(param_1,iVar8);
    uVar2 = __addsf3(param_2,uVar6);
    uVar2 = __subsf3(uVar2,iVar7);
    glTranslatef(uVar1,uVar2,0);
    glRotatef(DAT_0007d944,0,0,DAT_0007d948);
LAB_0007d882:
    uVar3 = 0;
    uVar4 = 0x3f800000;
    uVar1 = DAT_0007d940;
    uVar2 = 0;
LAB_0007d8c6:
    glRotatef(uVar1,uVar3,uVar4,uVar2);
    break;
  case 7:
    uVar1 = __addsf3(param_1,iVar8);
    uVar2 = __addsf3(param_2,uVar6);
    uVar2 = __subsf3(uVar2,iVar7);
    glTranslatef(uVar1,uVar2,0);
    glRotatef(DAT_0007d944,0,0,DAT_0007d948);
LAB_0007d8bc:
    uVar4 = 0;
    uVar3 = 0x3f800000;
    uVar1 = DAT_0007d940;
    uVar2 = 0;
    goto LAB_0007d8c6;
  }
  glDrawArrays(5,0,4);
  glDisableClientState(DAT_0007d94c);
  glDisableClientState(DAT_0007d950);
  if (param_9 == 2) {
    uVar1 = DAT_0007d954;
  }
  else {
    if (param_9 != 3) {
      if (param_9 != 1) {
        return;
      }
      goto LAB_0007d91e;
    }
    glActiveTexture(DAT_0007d954);
    glDisable(DAT_0007d958);
    glActiveTexture(DAT_0007d95c);
    glDisable(DAT_0007d958);
    uVar1 = DAT_0007d960;
  }
  glActiveTexture(uVar1);
  glDisable(DAT_0007d958);
  glActiveTexture(DAT_0007d964);
LAB_0007d91e:
  glTexEnvi(0x2300,0x2200,0x2100);
  return;
}

