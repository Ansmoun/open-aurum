// hitWeaponAttack @ 0006340c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000634bc) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006366a) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006364a) */
/* WARNING: Removing unreachable block (ram,0x000634bc) */
/* WARNING: Removing unreachable block (ram,0x0006366a) */
/* WARNING: Removing unreachable block (ram,0x0006364a) */
/* WARNING: Removing unreachable block (ram,0x0006360c) */
/* WARNING: Removing unreachable block (ram,0x0006356c) */
/* WARNING: Removing unreachable block (ram,0x00063610) */
/* WARNING: Removing unreachable block (ram,0x000635aa) */
/* WARNING: Removing unreachable block (ram,0x000635ae) */

void hitWeaponAttack(void)

{
  char cVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  short *psVar6;
  char *pcVar7;
  undefined1 *puVar8;
  int iVar9;
  int iVar10;
  char *pcVar11;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c [2];
  
  iVar9 = DAT_00063684 + 0x63418;
  iVar10 = **(int **)(iVar9 + DAT_00063688);
  cVar1 = *(char *)(iVar10 + 0x97);
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c[0] = 0;
  psVar6 = *(short **)(iVar9 + DAT_0006368c);
  if (-1 < *psVar6) {
    pcVar7 = *(char **)(iVar9 + DAT_00063690);
    pcVar11 = *(char **)(iVar9 + DAT_00063694);
    createAttackEffect(iVar10,*pcVar7 * 5 + (int)*pcVar11);
    iVar4 = DAT_0006369c;
    cVar2 = *pcVar11;
    puVar8 = *(undefined1 **)(iVar9 + DAT_00063698);
    *puVar8 = 0;
    uVar3 = (uint)cVar2;
    cVar2 = *(char *)((*pcVar7 * 5 + uVar3) * 0x58 + (int)*psVar6 + *(int *)(iVar9 + iVar4));
    if (-1 < cVar2) {
      if (cVar2 < '\x02') {
        if (cVar2 == '\x01') {
          *puVar8 = 1;
        }
        if (uVar3 < 5) {
                    /* WARNING: Could not recover jumptable at 0x000634bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)(&switchD_000634bc::switchdataD_000634c0 +
                    (uint)(&switchD_000634bc::switchdataD_000634c0)[uVar3] * 2))();
          return;
        }
        local_20 = (int)*(short *)(iVar10 + 0x92);
        local_1c[0] = (int)*(short *)(iVar10 + 0x94);
        setHitNewPos(&local_20,local_1c,&local_28,&local_24,(int)cVar1);
        iVar4 = searchCloseTargetInsideRange(iVar10,local_20,local_1c[0],local_28,local_24,0);
        if (*pcVar11 == '\x02') {
          iVar9 = shootGrenade(iVar4,(int)(char)**(undefined4 **)(iVar9 + DAT_000636c4),0);
          if (iVar9 != 0) {
            setShake(4,4);
          }
        }
        else if (iVar4 != 0) {
          normalHitUnit(iVar10,iVar4);
          flyMeToTheMoon(iVar10,iVar4,0);
        }
        if ((uint)(int)*pcVar11 < 5) {
          switch(&switchD_0006364a::switchdataD_0006364e +
                 (uint)(&switchD_0006364a::switchdataD_0006364e)[*pcVar11] * 2) {
          default:
            uVar5 = 0xd;
            break;
          case (byte *)0x63658:
            uVar5 = 0xe;
            break;
          case (byte *)0x6365c:
            uVar5 = 0xf;
          }
          play(uVar5,0);
        }
      }
      else if ((cVar2 == '\x02') && (uVar3 < 5)) {
                    /* WARNING: Could not recover jumptable at 0x0006366a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)(&switchD_0006366a::switchdataD_0006366e +
                  (uint)(&switchD_0006366a::switchdataD_0006366e)[uVar3] * 2))();
        return;
      }
    }
  }
  return;
}

