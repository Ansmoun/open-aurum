// useSlot @ 0005f450

undefined8 useSlot(int param_1,int param_2)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = DAT_0005f584 + 0x5f45c;
  iVar4 = *(int *)(iVar6 + DAT_0005f588);
  iVar5 = iVar4 + param_2 * 10;
  if (*(char *)(param_1 + 0x96) == '\x04') goto LAB_0005f580;
  if (param_2 == 9) {
    if (**(char **)(iVar6 + DAT_0005f58c) == '\0') {
      **(char **)(iVar6 + DAT_0005f58c) = '\x01';
    }
    goto LAB_0005f580;
  }
  iVar7 = (int)*(short *)(iVar5 + 2);
  if ((iVar7 < 0) || (0 < *(short *)(iVar5 + 6))) goto LAB_0005f580;
  cVar1 = *(char *)(param_2 * 10 + iVar4);
  if (cVar1 == '\x03') {
LAB_0005f548:
    iVar5 = checkCanUseSkillMap();
    if ((iVar5 != 0) && (iVar5 = useSkill(param_1,iVar7), iVar5 != 0)) {
      sVar2 = *(short *)(*(int *)(iVar6 + DAT_0005f5b4) + iVar7 * 0x1a + 6) * 10;
      iVar5 = iVar4 + param_2 * 10;
      *(short *)(iVar5 + 6) = sVar2;
      *(short *)(iVar5 + 8) = sVar2;
    }
  }
  else {
    if (*(short *)(iVar5 + 4) < 1) goto LAB_0005f580;
    if (cVar1 == '\0') {
      if (*(char *)(iVar7 * 9 + *(int *)(iVar6 + DAT_0005f590)) == '\x18') {
        iVar5 = canISave();
        if (((iVar7 == DAT_0005f594) && (**(short **)(iVar6 + DAT_0005f598) == 0)) || (iVar5 == 0))
        {
          iVar5 = DAT_0005f5ac + 0x5f516;
        }
        else {
          itemUseFirstIdx(*(undefined4 *)(iVar6 + DAT_0005f59c),
                          (int)**(char **)(iVar6 + DAT_0005f5a0),iVar7);
          iVar5 = useItem(iVar7,**(undefined4 **)(iVar6 + DAT_0005f5a4),0xffffffff);
          if (iVar5 != 0) goto LAB_0005f536;
          iVar5 = DAT_0005f5a8 + 0x5f510;
        }
      }
      else {
        uVar3 = itemUseFirstIdx(*(undefined4 *)(iVar6 + DAT_0005f59c),
                                (int)**(char **)(iVar6 + DAT_0005f5a0),iVar7);
        iVar5 = useItem(iVar7,param_1,uVar3);
        if (iVar5 != 0) {
LAB_0005f536:
          setQuickSlotSameGroupTypeCooltime(param_2);
          goto LAB_0005f57a;
        }
        iVar5 = DAT_0005f5b0 + 0x5f544;
      }
      setSimpleInfo(iVar5);
    }
    else if (cVar1 == '\x03') goto LAB_0005f548;
  }
LAB_0005f57a:
  resetSlotSum(param_2);
LAB_0005f580:
  return CONCAT44(iVar4,param_1);
}

