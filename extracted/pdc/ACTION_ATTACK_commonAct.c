// ACTION_ATTACK_commonAct @ 00064070

void ACTION_ATTACK_commonAct(char *param_1)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  byte *pbVar7;
  uint uVar8;
  char *pcVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  iVar10 = DAT_00064224 + 0x64084;
  if ((*(short *)(param_1 + 0xa6) == 0) &&
     (*param_1 == *(char *)**(undefined4 **)(iVar10 + DAT_00064228))) {
    if (-1 < **(short **)(iVar10 + DAT_0006422c)) {
      bVar2 = *(byte *)((**(char **)(iVar10 + DAT_00064238) * 5 +
                        (int)**(char **)(iVar10 + DAT_00064234)) * 0x58 +
                        (int)**(short **)(iVar10 + DAT_0006422c) + *(int *)(iVar10 + DAT_00064230));
      uVar8 = (uint)bVar2;
      pbVar7 = *(byte **)(iVar10 + DAT_0006423c);
      *pbVar7 = bVar2;
      if (uVar8 == 0) {
        **(byte **)(iVar10 + DAT_0006424c) = bVar2;
      }
      else {
        if (uVar8 == 0 || (int)(uVar8 * 0x1000000) < 0) {
          cVar4 = getRotateDirection((int)param_1[0x97],4);
        }
        else {
          cVar4 = param_1[0x97];
        }
        iVar11 = DAT_00064248;
        pcVar9 = *(char **)(iVar10 + DAT_00064240);
        if (*pcVar9 == '\0') {
          **(char **)(iVar10 + DAT_00064244) = cVar4;
          *pcVar9 = '\x01';
          pcVar9 = *(char **)(iVar10 + DAT_0006424c);
          cVar1 = *pcVar9;
          iVar12 = cVar1 * 2;
          *(undefined2 *)(iVar12 + *(int *)(iVar10 + iVar11)) = *(undefined2 *)(param_1 + 0x92);
          *(undefined2 *)(iVar12 + *(int *)(iVar10 + DAT_00064250)) =
               *(undefined2 *)(param_1 + 0x94);
          if (cVar1 < 9) {
            *pcVar9 = cVar1 + '\x01';
          }
        }
        bVar2 = *pbVar7;
        bVar3 = (char)bVar2 >> 7;
        moveMapSword(param_1,(int)cVar4,(int)(char)(bVar2 + bVar3 ^ bVar3));
      }
      hitWeaponAttack();
      updateCombo();
      uVar5 = cPtO((int)*(short *)(param_1 + 0x92));
      uVar6 = cPtO((int)*(short *)(param_1 + 0x94));
      putEvent(*(undefined4 *)(iVar10 + DAT_00064254),2,0,uVar5,uVar6);
    }
  }
  else {
    uVar8 = 0;
    if (*(short *)(param_1 + 0xa0) == 1) {
      uVar8 = *(short *)(param_1 + 0xa2) * 0x1e0 + *(int *)(iVar10 + DAT_00064258);
      uVar8 = uVar8 & -(uint)(*(char *)(uVar8 + 0x96) != '\x04');
    }
    iVar11 = *(int *)(iVar10 + DAT_0006425c);
    iVar10 = (int)*(short *)(iVar11 + *(short *)(param_1 + 2) * 0x1a + 2);
    if (iVar10 == 1) {
      putMissile(0xffffffff,1,uVar8,param_1,0);
    }
    else {
      hitSwordAttack(param_1,iVar10,uVar8);
    }
    *(undefined2 *)(param_1 + 0xae) =
         *(undefined2 *)(iVar11 + *(short *)(param_1 + 2) * 0x1a + 0x10);
    if (param_1[0x96] != '\x04') {
      setUnitStatus(param_1,0);
    }
  }
  return;
}

