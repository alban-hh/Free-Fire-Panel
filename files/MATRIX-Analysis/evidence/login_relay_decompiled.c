//==== 180124040

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180124040(undefined8 *param_1,undefined8 *param_2)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined **ppuVar9;
  undefined1 *puVar10;
  undefined1 auStack_b8 [32];
  undefined1 *puStack_98;
  longlong lStack_90;
  undefined8 *puStack_88;
  undefined *puStack_80;
  undefined1 *puStack_78;
  undefined *puStack_70;
  undefined8 uStack_68;
  undefined *puStack_60;
  undefined8 uStack_58;
  undefined *apuStack_50 [2];
  
  apuStack_50[0] = (undefined *)(_DAT_18054d2c0 ^ (ulonglong)auStack_b8);
  puStack_78 = (undefined1 *)*param_2;
  puStack_70 = &UNK_1803f19f0;
  ppuVar9 = &puStack_70;
  puStack_60 = &UNK_1803f1a00;
  lVar5 = param_2[1];
  uStack_68 = 10;
  uStack_58 = 0xc;
  puVar6 = puStack_78 + lVar5;
  puStack_98 = puVar6;
  lStack_90 = lVar5;
  puStack_88 = param_1;
  do {
    puStack_80 = ppuVar9[1];
    if ((longlong)puStack_80 <= lVar5) {
      puVar2 = *ppuVar9;
      lVar5 = -(longlong)puStack_80;
      puVar7 = puVar2;
      puVar8 = puStack_78;
      puVar10 = puStack_78;
      if (puVar2 == puVar2 + (longlong)puStack_80) {
LAB_180124124:
        if (puVar8 != puVar6) {
          *puStack_88 = puVar2;
          puStack_88[1] = puStack_80;
          *(undefined1 *)(puStack_88 + 2) = 1;
          goto LAB_180124166;
        }
      }
      else {
        while( true ) {
          while( true ) {
            uVar1 = *puVar7;
            iVar3 = FUN_1803cc8f0(*puVar10);
            iVar4 = FUN_1803cc8f0(uVar1);
            if (iVar3 != iVar4) break;
            if (puVar7 + 1 == puVar2 + (longlong)puStack_80) {
              puVar6 = puStack_98;
              goto LAB_180124124;
            }
            puVar7 = puVar7 + 1;
            puVar10 = puVar10 + 1;
          }
          if (puVar8 == puVar6 + lVar5) break;
          puVar8 = puVar8 + 1;
          puVar7 = puVar2;
          puVar10 = puVar8;
        }
        puVar6 = puStack_98;
      }
      lVar5 = lStack_90;
    }
    ppuVar9 = ppuVar9 + 2;
  } while (ppuVar9 != apuStack_50);
  *(undefined1 *)(puStack_88 + 2) = 0;
LAB_180124166:
  FUN_1803be810((ulonglong)apuStack_50[0] ^ (ulonglong)auStack_b8);
  return;
}


//==== 180124190

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180124190(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  ushort *puVar1;
  longlong *plVar2;
  int *piVar3;
  short sVar4;
  ushort uVar5;
  undefined4 *puVar6;
  undefined8 uVar7;
  code *pcVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  byte bVar11;
  undefined2 uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  undefined4 uVar16;
  int iVar17;
  ulonglong *puVar18;
  longlong *plVar19;
  undefined8 uVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 *puVar24;
  undefined8 uVar25;
  longlong lVar26;
  longlong *plVar27;
  undefined1 *puVar28;
  undefined1 *puVar29;
  ulonglong uVar30;
  ulonglong uVar31;
  ulonglong uVar32;
  undefined8 *puVar33;
  undefined1 *puVar34;
  undefined1 *puVar35;
  undefined1 *puVar36;
  undefined1 *puVar37;
  undefined8 ****ppppuVar38;
  undefined *puVar39;
  undefined8 ****ppppuVar40;
  uint uVar41;
  undefined8 ****ppppuVar42;
  bool bVar43;
  undefined8 uStack_6b0;
  undefined1 auStack_6a8 [8];
  undefined1 auStack_6a0 [24];
  undefined *apuStack_688 [4];
  undefined1 auStack_668 [4];
  uint uStack_664;
  longlong alStack_660 [3];
  undefined8 auStack_648 [4];
  longlong alStack_628 [17];
  undefined8 ****ppppuStack_5a0;
  longlong lStack_598;
  undefined8 *puStack_590;
  ulonglong auStack_588 [10];
  undefined8 uStack_538;
  undefined8 uStack_530;
  undefined8 uStack_528;
  ulonglong uStack_520;
  undefined8 uStack_518;
  ulonglong uStack_510;
  undefined1 auStack_508 [4];
  undefined4 uStack_504;
  longlong alStack_500 [3];
  longlong alStack_4e8 [2];
  byte abStack_4d8 [16];
  undefined8 ****appppuStack_4c8 [2];
  ulonglong auStack_4b8 [5];
  uint auStack_490 [2];
  longlong alStack_488 [6];
  undefined8 uStack_458;
  longlong alStack_450 [9];
  undefined4 auStack_408 [2];
  longlong alStack_400 [3];
  longlong alStack_3e8 [15];
  undefined1 uStack_370;
  undefined4 uStack_36f;
  undefined2 uStack_36b;
  undefined1 uStack_369;
  longlong alStack_368 [5];
  undefined4 uStack_340;
  undefined2 auStack_33c [2];
  int aiStack_338 [2];
  longlong alStack_330 [3];
  longlong alStack_318 [7];
  undefined4 auStack_2e0 [2];
  longlong alStack_2d8 [5];
  undefined2 uStack_2b0;
  undefined1 auStack_2ae [62];
  longlong alStack_270 [8];
  longlong alStack_230 [11];
  undefined4 uStack_1d4;
  longlong alStack_1d0 [52];
  ulonglong uStack_30;
  
  puVar36 = auStack_6a8;
  puVar37 = auStack_6a8;
  puVar34 = auStack_6a8;
  puVar35 = auStack_6a8;
  uStack_30 = _DAT_18054d2c0 ^ (ulonglong)auStack_6a8;
  uVar41 = 0;
  uStack_664 = 0;
  appppuStack_4c8[1] = (undefined8 ****)0x0;
  auStack_4b8[0] = 0;
  auStack_4b8[1] = 0xf;
  appppuStack_4c8[0] = (undefined8 ****)0x0;
  uStack_538 = *(undefined8 **)(param_2 + 0x48);
  alStack_628[0xe] = param_2;
  alStack_628[0x10] = param_1;
  auStack_588[1] = param_1;
  alStack_4e8[0] = param_3;
  for (puVar23 = *(undefined8 **)(param_2 + 0x40); puVar33 = (undefined8 *)0x0,
      puVar23 != uStack_538; puVar23 = puVar23 + 8) {
    if ((undefined8 *)puVar23[2] == (undefined8 *)0x7fffffffffffffff) goto LAB_180125dd5;
    if ((ulonglong)puVar23[3] < 0x10) {
      puVar33 = puVar23;
    }
    else {
      puVar33 = (undefined8 *)*puVar23;
    }
    apuStack_688[2] = (undefined *)0x1;
    apuStack_688[1] = &UNK_1803f1ab0;
    apuStack_688[0] = (undefined *)puVar23[2];
    FUN_18011bd80(alStack_628 + 8,auStack_668[0],puVar23,puVar33);
    uStack_664 = uVar41 | 4;
    plVar19 = puVar23 + 4;
    if (0xf < (ulonglong)puVar23[7]) {
      plVar19 = (longlong *)*plVar19;
    }
    puVar18 = (ulonglong *)FUN_18010f800(alStack_628 + 8,plVar19,puVar23[6]);
    uStack_528 = *puVar18;
    uStack_520 = puVar18[1];
    uStack_518 = puVar18[2];
    uStack_510 = puVar18[3];
    puVar18[2] = 0;
    puVar18[3] = 0xf;
    *(undefined1 *)puVar18 = 0;
    uStack_664 = uVar41 | 0xc;
    plVar19 = (longlong *)FUN_18010f800(&uStack_528,&UNK_1803f1aac,1);
    ppppuVar42 = (undefined8 ****)*plVar19;
    lStack_598 = plVar19[1];
    puVar33 = (undefined8 *)plVar19[2];
    alStack_660[1] = plVar19[3];
    plVar19[2] = 0;
    plVar19[3] = 0xf;
    *(undefined1 *)plVar19 = 0;
    uVar41 = 0xe;
    uStack_664 = 0xe;
    ppppuVar40 = &ppppuStack_5a0;
    if (0xf < (ulonglong)alStack_660[1]) {
      ppppuVar40 = ppppuVar42;
    }
    alStack_660[0] = auStack_4b8[0];
    ppppuStack_5a0 = ppppuVar42;
    puStack_590 = puVar33;
    auStack_588[0] = alStack_660[1];
    if ((undefined8 *)(auStack_4b8[1] - auStack_4b8[0]) < puVar33) {
      apuStack_688[0] = (undefined *)puVar33;
      FUN_18010ffe0(appppuStack_4c8,puVar33,auStack_668[0]);
      uVar31 = auStack_588[0];
      ppppuVar42 = ppppuStack_5a0;
    }
    else {
      ppppuVar38 = appppuStack_4c8;
      if (0xf < auStack_4b8[1]) {
        ppppuVar38 = appppuStack_4c8[0];
      }
      lVar26 = auStack_4b8[0] + (longlong)ppppuVar38;
      auStack_4b8[0] = auStack_4b8[0] + (longlong)puVar33;
      FUN_1803e87f0(lVar26,ppppuVar40,puVar33);
      *(undefined1 *)((longlong)ppppuVar38 + (longlong)puVar33 + alStack_660[0]) = 0;
      uVar31 = alStack_660[1];
    }
    if (0xf < uVar31) {
      uVar30 = uVar31 + 1;
      ppppuVar40 = ppppuVar42;
      if (uVar30 < 0x1000) {
LAB_18012442c:
        func_0x0001803be378(ppppuVar40,uVar30);
        goto LAB_180124435;
      }
      ppppuVar40 = (undefined8 ****)ppppuVar42[-1];
      if ((ulonglong)((longlong)ppppuVar42 + (-8 - (longlong)ppppuVar40)) < 0x20) {
        uVar30 = uVar31 + 0x28;
        goto LAB_18012442c;
      }
      pcVar8 = (code *)swi(0x29);
      (*pcVar8)(5);
      puVar34 = auStack_6a0;
LAB_1801244ee:
      pcVar8 = (code *)swi(0x29);
      (*pcVar8)(5);
      puVar35 = puVar34 + 8;
LAB_1801244f5:
      pcVar8 = (code *)swi(0x29);
      (*pcVar8)(5);
      puVar36 = puVar35 + 8;
      break;
    }
LAB_180124435:
    if (0xf < uStack_510) {
      uVar30 = uStack_510 + 1;
      uVar31 = uStack_528;
      if (0xfff < uVar30) {
        uVar31 = *(ulonglong *)(uStack_528 - 8);
        if (0x1f < (uStack_528 - uVar31) - 8) goto LAB_1801244ee;
        uVar30 = uStack_510 + 0x28;
      }
      func_0x0001803be378(uVar31,uVar30);
    }
    puVar33 = (undefined8 *)0x0;
    uStack_518 = 0;
    uStack_510 = 0xf;
    uStack_528 = uStack_528 & 0xffffffffffffff00;
    if (0xf < (ulonglong)alStack_628[0xb]) {
      uVar31 = alStack_628[0xb] + 1;
      lVar26 = alStack_628[8];
      if (0xfff < uVar31) {
        lVar26 = *(longlong *)(alStack_628[8] + -8);
        if (0x1f < (alStack_628[8] - lVar26) - 8U) goto LAB_1801244f5;
        uVar31 = alStack_628[0xb] + 0x28;
      }
      func_0x0001803be378(lVar26,uVar31);
    }
  }
  *(undefined8 *)(puVar36 + 0x280) = 0;
  *(undefined8 *)(puVar36 + 0x288) = 0;
  *(undefined8 *)(puVar36 + 0x290) = 0;
  *(undefined8 *)(puVar36 + 0x298) = 0;
  *(undefined8 *)(puVar36 + -8) = 0x18012451c;
  FUN_18011ea80(puVar36 + 0x280);
  *(undefined8 *)(puVar36 + 0x2e0) = 0;
  *(undefined8 *)(puVar36 + 0x2e8) = 0;
  *(undefined8 *)(puVar36 + 0x2f0) = 0;
  *(undefined8 *)(puVar36 + 0x2f8) = 0;
  *(undefined8 *)(puVar36 + 0x300) = 0;
  *(undefined8 *)(puVar36 + 0x308) = 0;
  *(undefined8 *)(puVar36 + 0x310) = 0;
  *(undefined8 *)(puVar36 + 0x318) = 0;
  *(undefined8 *)(puVar36 + 800) = 0;
  *(undefined8 *)(puVar36 + 0x328) = 0;
  *(undefined1 **)(puVar36 + 0x170) = puVar36 + 0x2e0;
  *(undefined8 *)(puVar36 + -8) = 0x18012456d;
  uVar20 = FUN_18011ad10(*(undefined8 *)(puVar36 + 0x288),puVar36 + 0x280);
  *(undefined8 *)(puVar36 + 0x2e0) = uVar20;
  *(undefined8 *)(puVar36 + 0x2e8) = 0;
  *(undefined8 *)(puVar36 + 0x2f0) = 0;
  *(undefined **)(puVar36 + 800) = &UNK_1803f4088;
  *(undefined **)(puVar36 + 0x310) = &UNK_1803f45e8;
  *(undefined1 **)(puVar36 + 0x300) = puVar36 + 0x280;
  *(undefined1 **)(puVar36 + 0x318) = puVar36 + 0x2f8;
  *(undefined **)(puVar36 + 0x328) = &UNK_1803f3c80;
  *(undefined8 *)(puVar36 + -8) = 0x1801245e3;
  FUN_18011a830(puVar36 + 0x2e8,0,puVar36[0x40]);
  *(undefined8 *)(puVar36 + 0xa0) = 0;
  *(undefined8 *)(puVar36 + 0xa8) = 0;
  *(undefined8 *)(puVar36 + 0xb0) = 0;
  *(undefined8 *)(puVar36 + 0xb8) = 0;
  *(undefined8 **)(puVar36 + 0xa8) = puVar33;
  *(undefined8 *)(puVar36 + -8) = 0x18012460c;
  FUN_18011c560(puVar36 + 0xb0);
  *(undefined8 *)(puVar36 + -8) = 0x180124612;
  FUN_1801de4d0();
  *(undefined8 *)(puVar36 + -8) = 0x180124617;
  uVar20 = func_0x00018015eb90();
  *(undefined8 *)(puVar36 + -8) = 0x18012461f;
  lVar26 = FUN_180158bc0(uVar20);
  *(longlong *)(puVar36 + 0xa8) = lVar26;
  if (lVar26 == 0) {
LAB_180124727:
    *(undefined8 *)(puVar36 + -8) = 0x18012472c;
    uVar15 = FUN_1801de600();
    *(undefined8 **)(puVar36 + 0x1a0) = puVar33;
    if ((int)uVar15 < 0) {
      uVar15 = uVar15 & 0x7fffffff;
      if (_DAT_180546208 + 0x4d54ee85da812030U < 2) {
        bVar11 = uVar15 != 0;
        *(undefined **)(puVar36 + 0x1a8) = &DAT_180546200;
      }
      else {
        pcVar8 = *(code **)(_DAT_180546200 + 0x30);
        *(undefined8 *)(puVar36 + -8) = 0x18012476e;
        bVar11 = (*pcVar8)(&DAT_180546200,uVar15);
        *(undefined **)(puVar36 + 0x1a8) = &DAT_180546200;
      }
    }
    else {
      if (_DAT_1805462e8 + 0x4d54ee85da812030U < 2) {
        bVar11 = uVar15 != 0;
      }
      else {
        pcVar8 = *(code **)(_DAT_1805462e0 + 0x30);
        *(undefined8 *)(puVar36 + -8) = 0x1801247bb;
        bVar11 = (*pcVar8)(&DAT_1805462e0,uVar15);
      }
      *(undefined **)(puVar36 + 0x1a8) = &DAT_1805462e0;
    }
    uVar31 = (ulonglong)bVar11 + 2;
    *(uint *)(puVar36 + 0x1a0) = uVar15;
    *(ulonglong *)(puVar36 + 0x1b0) = uVar31;
    *(undefined **)(puVar36 + 0x180) = &UNK_1803efcc0;
    *(undefined **)(puVar36 + 0x188) = &UNK_1803efc60;
    *(undefined4 *)(puVar36 + 400) = 0x16f;
    *(undefined4 *)(puVar36 + 0x194) = 0x1a;
    if (((uVar31 & 1) == 0) || ((uVar31 == 1 && (uVar15 == 0)))) goto LAB_180124674;
LAB_180125ddb:
    *(undefined8 *)(puVar36 + -8) = 0x180125df7;
    FUN_18012a6d0(puVar36 + 0x1a0,&UNK_1803efd30,puVar36 + 0x180);
LAB_180125df8:
    *(undefined8 *)(puVar36 + -8) = 0x180125e14;
    FUN_18012a6d0(puVar36 + 0x1a0,&UNK_1803efdd8,puVar36 + 0x180);
LAB_180125e14:
    *(undefined8 *)(puVar36 + -8) = 0x180125e28;
    FUN_18011f1b0(puVar36 + 0x138,&UNK_1803f1ac8);
    *(undefined8 *)(puVar36 + -8) = 0x180125e3c;
    FUN_1803bf3a8(puVar36 + 0x138,&UNK_180543bf8);
LAB_180125e3d:
    *(undefined8 *)(puVar36 + -8) = 0x180125e51;
    FUN_18011f1b0(puVar36 + 0x150,&UNK_1803f1af8);
    *(undefined8 *)(puVar36 + -8) = 0x180125e65;
    FUN_1803bf3a8(puVar36 + 0x150,&UNK_180543bf8);
LAB_180125e65:
    *(undefined8 *)(puVar36 + -8) = 0x180125e81;
    FUN_18012a6d0(puVar36 + 0x1a0,&UNK_1803f2788,puVar36 + 0x180);
LAB_180125e82:
    *(undefined4 *)(puVar36 + 0x20) = 9;
    *(undefined8 *)(puVar36 + -8) = 0x180125eab;
    uVar20 = func_0x00018011f340(puVar36 + 0x1a0,&UNK_1803f2e80,0x3ef,&UNK_1803f2d60);
    *(undefined8 *)(puVar36 + -8) = 0x180125ec3;
    uVar25 = FUN_18011f3c0(puVar36 + 0xc0,puVar36 + 0x180);
    *(undefined8 *)(puVar36 + -8) = 0x180125ecf;
    FUN_18011aa40(uVar25,uVar20);
LAB_180125ed0:
    *(undefined4 *)(puVar36 + 0x20) = 9;
    *(undefined8 *)(puVar36 + -8) = 0x180125ef9;
    uVar20 = func_0x00018011f340(puVar36 + 0x1a0,&UNK_1803f2e80,0x3ef,&UNK_1803f2d60);
    *(undefined8 *)(puVar36 + -8) = 0x180125f11;
    uVar25 = FUN_18011f3c0(puVar36 + 0xc0,puVar36 + 0x180);
    *(undefined8 *)(puVar36 + -8) = 0x180125f1d;
    FUN_18011aa40(uVar25,uVar20);
LAB_180125f1e:
    *(undefined4 *)(puVar36 + 0x20) = 9;
    *(undefined8 *)(puVar36 + -8) = 0x180125f47;
    uVar20 = func_0x00018011f340(puVar36 + 0x1a0,&UNK_1803f2e80,0x3ef,&UNK_1803f2d60);
    *(undefined8 *)(puVar36 + -8) = 0x180125f5f;
    uVar25 = FUN_18011f3c0(puVar36 + 0xc0,puVar36 + 0x180);
    *(undefined8 *)(puVar36 + -8) = 0x180125f6b;
    FUN_18011aa40(uVar25,uVar20);
LAB_180125f6c:
    *(undefined4 *)(puVar36 + 0x20) = 9;
    *(undefined8 *)(puVar36 + -8) = 0x180125f95;
    uVar20 = func_0x00018011f340(puVar36 + 0x180,&UNK_1803f3010,0x168,&UNK_1803f2ef0);
    *(undefined8 *)(puVar36 + -8) = 0x180125fac;
    uVar25 = FUN_18011e9a0(puVar36 + 0x1a0,&UNK_1803f3080);
    *(undefined8 *)(puVar36 + -8) = 0x180125fb8;
    FUN_18011a950(uVar25,uVar20);
  }
  else {
    *(undefined8 *)(puVar36 + -8) = 0x180124646;
    FUN_1801580d0(lVar26,0x7b,0x301,0);
    if (*(longlong *)(puVar36 + 0xa8) == 0) goto LAB_180124727;
LAB_180124674:
    puVar39 = &DAT_180546200;
    *(undefined8 *)(puVar36 + -8) = 0x180124686;
    func_0x000180159500(*(undefined8 *)(puVar36 + 0xa8),0x20000);
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    *(undefined8 **)(puVar36 + 400) = puVar33;
    *(undefined **)(puVar36 + 0x180) = &UNK_1803efcc0;
    *(undefined **)(puVar36 + 0x188) = &UNK_1803efd40;
    *(undefined4 *)(puVar36 + 400) = 0x1e1;
    *(undefined4 *)(puVar36 + 0x194) = 0x18;
    *(undefined8 *)(puVar36 + -8) = 0x1801246cb;
    FUN_1801de4d0();
    *(undefined8 *)(puVar36 + -8) = 0x1801246d8;
    iVar13 = FUN_1801594a0(*(undefined8 *)(puVar36 + 0xa8));
    uVar15 = (uint)puVar33;
    if (iVar13 == 1) {
      *(undefined8 *)(puVar36 + 0x1a0) = 0;
      *(undefined8 *)(puVar36 + 0x1a8) = 0;
      *(undefined8 **)(puVar36 + 0x1b0) = puVar33;
      puVar23 = puVar33;
      uVar14 = uVar15;
    }
    else {
      *(undefined8 *)(puVar36 + -8) = 0x1801246e6;
      uVar14 = FUN_1801de600();
      *(undefined8 *)(puVar36 + 0x180) = 0;
      *(undefined8 *)(puVar36 + 0x188) = 0;
      if ((int)uVar14 < 0) {
        uVar14 = uVar14 & 0x7fffffff;
        if (_DAT_180546208 + 0x4d54ee85da812030U < 2) {
          bVar11 = uVar14 != 0;
        }
        else {
          pcVar8 = *(code **)(_DAT_180546200 + 0x30);
          *(undefined8 *)(puVar36 + -8) = 0x180124722;
          bVar11 = (*pcVar8)(&DAT_180546200,uVar14);
        }
      }
      else {
        if (_DAT_1805462e8 + 0x4d54ee85da812030U < 2) {
          bVar11 = uVar14 != 0;
        }
        else {
          pcVar8 = *(code **)(_DAT_1805462e0 + 0x30);
          *(undefined8 *)(puVar36 + -8) = 0x180124860;
          bVar11 = (*pcVar8)(&DAT_1805462e0,uVar14);
        }
        puVar39 = &DAT_1805462e0;
      }
      *(uint *)(puVar36 + 0x1a0) = uVar14;
      *(undefined4 *)(puVar36 + 0x1a4) = *(undefined4 *)(puVar36 + 0x184);
      *(undefined **)(puVar36 + 0x1a8) = puVar39;
      *(undefined8 **)(puVar36 + 0x1b0) = (undefined8 *)((ulonglong)bVar11 + 2);
      puVar23 = (undefined8 *)((ulonglong)bVar11 + 2);
    }
    *(undefined **)(puVar36 + 0x180) = &UNK_1803efcc0;
    *(undefined **)(puVar36 + 0x188) = &UNK_1803efd90;
    *(undefined4 *)(puVar36 + 400) = 0x25e;
    *(undefined4 *)(puVar36 + 0x194) = 0x18;
    if ((((ulonglong)puVar23 & 1) != 0) && ((puVar23 != (undefined8 *)0x1 || (uVar14 != 0))))
    goto LAB_180125df8;
    *(undefined8 *)(puVar36 + -8) = 0x18012490a;
    lVar26 = CertOpenSystemStoreW(0,&UNK_1803f1ab8);
    if (lVar26 == 0) goto LAB_180125e14;
    *(undefined8 *)(puVar36 + -8) = 0x18012492a;
    uVar31 = func_0x000180158a70(*(undefined8 *)(puVar36 + 0xa8));
    *(undefined8 *)(puVar36 + -8) = 0x180124938;
    for (lVar21 = CertEnumCertificatesInStore(lVar26,0); lVar21 != 0;
        lVar21 = CertEnumCertificatesInStore(lVar26,lVar21)) {
      *(undefined8 *)(puVar36 + 0x170) = *(undefined8 *)(lVar21 + 8);
      uVar16 = *(undefined4 *)(lVar21 + 0x10);
      *(undefined8 *)(puVar36 + -8) = 0x18012495f;
      lVar22 = FUN_1801de170(0,puVar36 + 0x170,uVar16);
      if (lVar22 != 0) {
        *(undefined8 *)(puVar36 + -8) = 0x180124972;
        FUN_1801d7b60(uVar31,lVar22);
        *(undefined8 *)(puVar36 + -8) = 0x18012497a;
        FUN_1801ddfe0(lVar22);
      }
      *(undefined8 *)(puVar36 + -8) = 0x18012497f;
      FUN_1801de4d0();
      *(undefined8 *)(puVar36 + -8) = 0x18012498b;
    }
    *(undefined8 *)(puVar36 + -8) = 0x18012499e;
    CertCloseStore(lVar26,0);
    *(undefined8 *)(puVar36 + -8) = 0x1801249b3;
    FUN_1803e8ea0(puVar36 + 0x500,0,0x178);
    puVar36[0x40] = 0;
    *(undefined8 *)(puVar36 + -8) = 0x1801249d2;
    FUN_180117990(puVar36 + 0x508,puVar36 + 0x40,puVar36 + 0x280);
    *(undefined8 *)(puVar36 + -8) = 0x1801249f4;
    FUN_18010ea30(puVar36 + 0x518,*(undefined8 *)(puVar36 + 0xa8),
                  *(longlong *)(puVar36 + 0x508) + 0x78);
    *(undefined8 *)(puVar36 + -8) = 0x180124a02;
    uVar20 = FUN_18015a0e0(*(undefined8 *)(puVar36 + 0x518));
    *(undefined8 *)(puVar36 + -8) = 0x180124a17;
    FUN_18015adf0(*(undefined8 *)(puVar36 + 0x518),1,uVar20);
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    *(undefined8 **)(puVar36 + 400) = puVar33;
    *(undefined **)(puVar36 + 0x180) = &UNK_1803f1fc0;
    *(undefined **)(puVar36 + 0x188) = &UNK_1803f27a0;
    *(undefined4 *)(puVar36 + 400) = 0x115;
    *(undefined4 *)(puVar36 + 0x194) = 0x1a;
    *(undefined8 *)(puVar36 + 0x108) = 0;
    *(undefined8 *)(puVar36 + 0x110) = 0;
    *(undefined8 **)(puVar36 + 0x118) = puVar33;
    *(undefined8 **)(puVar36 + 0x120) = puVar33;
    *(undefined8 *)(puVar36 + -8) = 0x180124a81;
    uVar20 = FUN_1803e93c0(&UNK_1803f1a90);
    *(undefined8 *)(puVar36 + -8) = 0x180124a94;
    FUN_18010d4f0(puVar36 + 0x108,&UNK_1803f1a90,uVar20);
    *(undefined8 *)(puVar36 + -8) = 0x180124aaa;
    FUN_18011ba70(puVar36 + 0xc0,puVar36 + 0x108);
    *(undefined1 **)(puVar36 + 0x170) = puVar36 + 0xc0;
    *(undefined8 *)(puVar36 + -8) = 0x180124acc;
    FUN_18011ba70(puVar36 + 0x60,puVar36 + 0xc0);
    *(undefined1 **)(puVar36 + 0x50) = puVar36 + 0x60;
    *(undefined8 *)(puVar36 + -8) = 0x180124ae0;
    puVar23 = (undefined8 *)FUN_1803be33c(0x28);
    *(undefined8 **)(puVar36 + 0x48) = puVar23;
    if (puVar23 == (undefined8 *)0x0) {
      puVar23 = puVar33;
    }
    else {
      *(undefined8 *)(puVar36 + -8) = 0x180124aff;
      FUN_18011ba70(puVar36 + 0x180,puVar36 + 0x60);
      *(undefined1 **)(puVar36 + 0x1a0) = puVar36 + 0x180;
      *puVar23 = &UNK_1803f2a48;
      *(undefined8 *)(puVar36 + -8) = 0x180124b2a;
      FUN_18011ba70(puVar23 + 1,puVar36 + 0x180);
      *(undefined8 *)(puVar36 + -8) = 0x180124b38;
      FUN_18010e0a0(puVar36 + 0x180);
    }
    *(undefined8 *)(puVar36 + -8) = 0x180124b4c;
    lVar26 = FUN_180159f70(*(undefined8 *)(puVar36 + 0x518),0);
    if (lVar26 != 0) {
      *(undefined8 *)(puVar36 + -8) = 0x180124b60;
      puVar24 = (undefined8 *)FUN_180159f70(*(undefined8 *)(puVar36 + 0x518),0);
      if (puVar24 != (undefined8 *)0x0) {
        pcVar8 = *(code **)*puVar24;
        *(undefined8 *)(puVar36 + -8) = 0x180124b72;
        (*pcVar8)(puVar24,1);
      }
    }
    *(undefined8 *)(puVar36 + -8) = 0x180124b84;
    FUN_18015ac60(*(undefined8 *)(puVar36 + 0x518),0,puVar23);
    *(undefined8 *)(puVar36 + -8) = 0x180124b91;
    uVar16 = FUN_18015a120(*(undefined8 *)(puVar36 + 0x518));
    *(undefined8 *)(puVar36 + -8) = 0x180124ba7;
    FUN_18015adf0(*(undefined8 *)(puVar36 + 0x518),uVar16,FUN_18013a070);
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    *(undefined8 **)(puVar36 + 400) = puVar33;
    *(undefined8 *)(puVar36 + -8) = 0x180124bc4;
    FUN_18010e0a0(puVar36 + 0x60);
    *(undefined **)(puVar36 + 0x180) = &UNK_1803f1fc0;
    *(undefined **)(puVar36 + 0x188) = &UNK_1803f1e90;
    *(undefined4 *)(puVar36 + 400) = 0x168;
    *(undefined4 *)(puVar36 + 0x194) = 0x1a;
    *(undefined8 *)(puVar36 + -8) = 0x180124bfe;
    FUN_18010e0a0(puVar36 + 0xc0);
    uVar30 = *(ulonglong *)(puVar36 + 0x120);
    if (uVar30 < 0x10) {
LAB_180124c3e:
      *(undefined8 *)(puVar36 + -8) = 0x180124c56;
      iVar13 = FUN_1801598b0(*(undefined8 *)(puVar36 + 0x518),0x37,0,&UNK_1803f1a90);
      if (iVar13 == 1) goto LAB_180124c68;
      goto LAB_180125e3d;
    }
    uVar32 = uVar30 + 1;
    lVar26 = *(longlong *)(puVar36 + 0x108);
    lVar21 = lVar26;
    if (uVar32 < 0x1000) {
LAB_180124c39:
      *(undefined8 *)(puVar36 + -8) = 0x180124c3e;
      func_0x0001803be378(lVar21,uVar32);
      goto LAB_180124c3e;
    }
    lVar21 = *(longlong *)(lVar26 + -8);
    if ((lVar26 - lVar21) - 8U < 0x20) {
      uVar32 = uVar30 + 0x28;
      goto LAB_180124c39;
    }
    pcVar8 = (code *)swi(0x29);
    (*pcVar8)(5);
    puVar36 = puVar36 + 8;
LAB_180124c68:
    *(undefined8 *)(puVar36 + 0x48) = 20000000000;
    lVar26 = *(longlong *)(puVar36 + 0x508);
    if (*(char *)(lVar26 + 0x130) == '\0') {
      *(undefined8 *)(puVar36 + -8) = 0x180124c99;
      FUN_18012afb0(lVar26 + 0xb0,puVar36 + 0x48);
      lVar26 = *(longlong *)(puVar36 + 0x508);
    }
    if (*(char *)(lVar26 + 0x1b8) == '\0') {
      *(undefined8 *)(puVar36 + -8) = 0x180124cbb;
      FUN_18012afb0(lVar26 + 0x138,puVar36 + 0x48);
    }
    *(undefined8 *)(puVar36 + -8) = 0x180124cc3;
    uVar20 = FUN_1803e93c0(&UNK_1803f1a90);
    *(undefined **)(puVar36 + 0x1a0) = &UNK_1803f1b10;
    *(undefined8 *)(puVar36 + 0x1a8) = 3;
    *(undefined **)(puVar36 + 0x170) = &UNK_1803f1a90;
    *(undefined8 *)(puVar36 + 0x178) = uVar20;
    *(uint *)(puVar36 + 0x20) = uVar15;
    *(undefined8 *)(puVar36 + -8) = 0x180124d18;
    FUN_180134760(puVar36 + 0x2e0,puVar36 + 0x180,puVar36 + 0x170,puVar36 + 0x1a0);
    *(uint *)(puVar36 + 0x44) = uVar41 | 0x40;
    *(undefined8 *)(puVar36 + -8) = 0x180124d45;
    FUN_180112c60(puVar36 + 0x1a0,*(longlong *)(puVar36 + 0x508) + 0x10,puVar36 + 0x180,0);
    *(undefined8 *)(puVar36 + -8) = 0x180124d53;
    FUN_18011fc10(puVar36 + 0x180);
    *(undefined8 *)(puVar36 + 0x1a0) = 0;
    *(undefined8 *)(puVar36 + 0x1a8) = 0;
    *(undefined8 **)(puVar36 + 0x1b0) = puVar33;
    *(uint *)(puVar36 + 0x48) = uVar15;
    *(undefined8 *)(puVar36 + -8) = 0x180124d8d;
    FUN_180115990(puVar36 + 0x508,puVar36 + 0x518,puVar36 + 0x48,puVar36 + 0x1a0);
    *(undefined **)(puVar36 + 0x180) = &UNK_1803f1fc0;
    *(undefined **)(puVar36 + 0x188) = &UNK_1803f2690;
    *(undefined4 *)(puVar36 + 400) = 0x194;
    *(undefined4 *)(puVar36 + 0x194) = 0x1a;
    if (((*(ulonglong *)(puVar36 + 0x1b0) & 1) != 0) &&
       ((*(ulonglong *)(puVar36 + 0x1b0) != 1 || (*(int *)(puVar36 + 0x1a0) != 0))))
    goto LAB_180125e65;
    *(undefined8 *)(puVar36 + 0x250) = 0;
    *(undefined8 *)(puVar36 + 600) = 0;
    *(undefined8 *)(puVar36 + 0x260) = 0;
    *(undefined8 *)(puVar36 + 0x268) = 0;
    *(undefined8 *)(puVar36 + 0x270) = 0;
    *(undefined8 *)(puVar36 + 0x200) = 0;
    *(undefined8 *)(puVar36 + 0x208) = 0;
    *(undefined8 *)(puVar36 + 0x210) = 0;
    *(undefined8 *)(puVar36 + 0x218) = 0;
    *(undefined8 **)(puVar36 + 0x200) = puVar33;
    *(undefined1 **)(puVar36 + 0x208) = puVar36 + 0x200;
    *(undefined1 **)(puVar36 + 0x210) = puVar36 + 0x200;
    *(uint *)(puVar36 + 0x218) = uVar15;
    *(undefined8 *)(puVar36 + 0x220) = 0;
    *(undefined8 *)(puVar36 + 0x228) = 0;
    *(undefined1 **)(puVar36 + 0x220) = puVar36 + 0x220;
    *(undefined1 **)(puVar36 + 0x228) = puVar36 + 0x220;
    *(undefined8 **)(puVar36 + 0x230) = puVar33;
    *(undefined8 **)(puVar36 + 0x238) = puVar33;
    *(undefined8 **)(puVar36 + 0x240) = puVar33;
    *(undefined8 **)(puVar36 + 0x248) = puVar33;
    *(undefined4 *)(puVar36 + 0x254) = 4;
    *(undefined4 *)(puVar36 + 0x250) = 0xb;
    *(undefined **)(puVar36 + 0x1a0) = &UNK_1803f1b18;
    *(undefined8 *)(puVar36 + 0x1a8) = 7;
    *(undefined8 *)(puVar36 + -8) = 0x180124ec9;
    FUN_1801391a0(puVar36 + 0x200,puVar36 + 0x1a0);
    *(undefined8 *)(puVar36 + 600) = 0;
    *(undefined8 *)(puVar36 + 0x260) = 0;
    *(undefined8 **)(puVar36 + 0x268) = puVar33;
    *(undefined8 *)(puVar36 + 0x270) = 0xf;
    puVar36[600] = 0;
    *(undefined8 *)(puVar36 + -8) = 0x180124ef9;
    uVar20 = FUN_1803e93c0(&UNK_1803f1a90);
    *(undefined **)(puVar36 + 0x1a0) = &UNK_1803f1a90;
    *(undefined8 *)(puVar36 + 0x1a8) = uVar20;
    *(undefined8 *)(puVar36 + -8) = 0x180124f23;
    FUN_1801356d0(puVar36 + 0x200,0x35,puVar36 + 0x1a0);
    *(undefined8 *)(puVar36 + -8) = 0x180124f28;
    lVar26 = FUN_18012bb40();
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    *(undefined8 **)(puVar36 + 400) = puVar33;
    *(undefined **)(puVar36 + 0x1a0) = &UNK_1803f1b20;
    *(undefined8 *)(puVar36 + 0x1a8) = 10;
    uVar16 = *(undefined4 *)(lVar26 + 0x244);
    uVar9 = *(undefined4 *)(lVar26 + 0x248);
    uVar10 = *(undefined4 *)(lVar26 + 0x24c);
    *(undefined4 *)(puVar36 + 0x170) = *(undefined4 *)(lVar26 + 0x240);
    *(undefined4 *)(puVar36 + 0x174) = uVar16;
    *(undefined4 *)(puVar36 + 0x178) = uVar9;
    *(undefined4 *)(puVar36 + 0x17c) = uVar10;
    *(undefined1 **)(puVar36 + 0x20) = puVar36 + 0x180;
    *(undefined8 *)(puVar36 + -8) = 0x180124f94;
    uVar20 = FUN_180139c00(puVar36 + 0x200,0x24,puVar36 + 0x170,puVar36 + 0x1a0);
    if (((*(ulonglong *)(puVar36 + 400) & 1) != 0) &&
       ((*(ulonglong *)(puVar36 + 400) != 1 || (*(int *)(puVar36 + 0x180) != 0))))
    goto LAB_180125e82;
    *(undefined8 *)(puVar36 + -8) = 0x180124fc9;
    FUN_180135cf0(puVar36 + 0x200,uVar20);
    plVar19 = *(longlong **)(puVar36 + 0xf0);
    if ((ulonglong)plVar19[3] < 0x10) {
      plVar27 = plVar19;
    }
    else {
      plVar27 = (longlong *)*plVar19;
    }
    lVar26 = plVar19[2];
    *(undefined8 *)(puVar36 + -8) = 0x180124fea;
    uVar20 = FUN_18012bb40();
    *(undefined **)(puVar36 + 0x1a0) = &UNK_1803f1b30;
    *(undefined8 *)(puVar36 + 0x1a8) = 0x11;
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    *(undefined8 *)(puVar36 + 400) = 0;
    *(longlong **)(puVar36 + 0xf0) = plVar27;
    *(longlong *)(puVar36 + 0xf8) = lVar26;
    *(undefined **)(puVar36 + 0x170) = &UNK_1803f1b30;
    *(undefined8 *)(puVar36 + 0x178) = 0x11;
    *(undefined8 *)(puVar36 + -8) = 0x18012504e;
    uVar12 = FUN_180138270(uVar20,puVar36 + 0x1a0);
    *(undefined1 **)(puVar36 + 0x20) = puVar36 + 0x180;
    *(undefined8 *)(puVar36 + -8) = 0x18012507b;
    uVar20 = FUN_180139c00(puVar36 + 0x200,uVar12,puVar36 + 0x170,puVar36 + 0xf0);
    if (((*(ulonglong *)(puVar36 + 400) & 1) != 0) &&
       ((*(ulonglong *)(puVar36 + 400) != 1 || (*(int *)(puVar36 + 0x180) != 0))))
    goto LAB_180125ed0;
    *(undefined8 *)(puVar36 + -8) = 0x1801250af;
    FUN_180135cf0(puVar36 + 0x200,uVar20);
    *(undefined8 *)(puVar36 + -8) = 0x1801250b4;
    uVar20 = FUN_18012bb40();
    *(undefined **)(puVar36 + 0x1a0) = &UNK_1803f1b48;
    *(undefined8 *)(puVar36 + 0x1a8) = 0x14;
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    *(undefined8 *)(puVar36 + 400) = 0;
    puVar23 = *(undefined8 **)(puVar36 + 0x1c0);
    *(undefined8 *)(puVar36 + 0x1c0) = *puVar23;
    *(undefined8 *)(puVar36 + 0x1c8) = puVar23[1];
    *(undefined **)(puVar36 + 0xf0) = &UNK_1803f1b48;
    *(undefined8 *)(puVar36 + 0xf8) = 0x14;
    *(undefined8 *)(puVar36 + -8) = 0x180125125;
    uVar12 = FUN_180138270(uVar20,puVar36 + 0x1a0);
    *(undefined1 **)(puVar36 + 0x20) = puVar36 + 0x180;
    *(undefined8 *)(puVar36 + -8) = 0x180125152;
    uVar20 = FUN_180139c00(puVar36 + 0x200,uVar12,puVar36 + 0xf0,puVar36 + 0x1c0);
    if (((*(ulonglong *)(puVar36 + 400) & 1) != 0) &&
       ((*(ulonglong *)(puVar36 + 400) != 1 || (*(int *)(puVar36 + 0x180) != 0))))
    goto LAB_180125f1e;
    *(undefined8 *)(puVar36 + -8) = 0x180125186;
    FUN_180135cf0(puVar36 + 0x200,uVar20);
    if ((ulonglong)plVar19[7] < 0x10) {
      plVar27 = plVar19 + 4;
    }
    else {
      plVar27 = (longlong *)plVar19[4];
    }
    *(longlong **)(puVar36 + 0x1a0) = plVar27;
    *(longlong *)(puVar36 + 0x1a8) = plVar19[6];
    *(undefined **)(puVar36 + 0x1c0) = &UNK_1803f1b60;
    *(undefined8 *)(puVar36 + 0x1c8) = 0xe;
    *(undefined8 *)(puVar36 + -8) = 0x1801251e3;
    FUN_1801355e0(puVar36 + 0x200,puVar36 + 0x1c0,puVar36 + 0x1a0);
    puVar29 = puVar36 + 0x1e0;
    if (0xf < *(ulonglong *)(puVar36 + 0x1f8)) {
      puVar29 = *(undefined1 **)(puVar36 + 0x1e0);
    }
    uVar30 = *(ulonglong *)(puVar36 + 0x1f0);
    *(undefined8 *)(puVar36 + -8) = 0x180125230;
    FUN_18011bea0(puVar36 + 0x180,(uVar30 + 2) / 3 << 2,0);
    *(uint *)(puVar36 + 0x44) = uVar41 | 0x50;
    puVar28 = puVar36 + 0x180;
    if (0xf < *(ulonglong *)(puVar36 + 0x198)) {
      puVar28 = *(undefined1 **)(puVar36 + 0x180);
    }
    *(undefined8 *)(puVar36 + -8) = 0x18012525e;
    iVar13 = FUN_1801d6f80(puVar28,puVar29,uVar30 & 0xffffffff);
    *(undefined8 *)(puVar36 + -8) = 0x180125271;
    FUN_1801346c0(puVar36 + 0x180,(longlong)iVar13,0);
    puVar29 = puVar36 + 0x180;
    if (0xf < *(ulonglong *)(puVar36 + 0x198)) {
      puVar29 = *(undefined1 **)(puVar36 + 0x180);
    }
    *(undefined1 **)(puVar36 + 0x1a0) = puVar29;
    *(undefined8 *)(puVar36 + 0x1a8) = *(undefined8 *)(puVar36 + 400);
    *(undefined **)(puVar36 + 0x1c0) = &UNK_1803f1b70;
    *(undefined8 *)(puVar36 + 0x1c8) = 0x12;
    *(undefined8 *)(puVar36 + -8) = 0x1801252db;
    FUN_1801355e0(puVar36 + 0x200,puVar36 + 0x1c0,puVar36 + 0x1a0);
    *(uint *)(puVar36 + 0x44) = uVar41 | 0x40;
    uVar30 = *(ulonglong *)(puVar36 + 0x198);
    iVar13 = -0x7fc0e570;
    if (0xf < uVar30) {
      uVar32 = uVar30 + 1;
      lVar26 = *(longlong *)(puVar36 + 0x180);
      lVar21 = lVar26;
      if (uVar32 < 0x1000) {
LAB_180125322:
        *(undefined8 *)(puVar36 + -8) = 0x180125327;
        func_0x0001803be378(lVar21,uVar32);
        goto LAB_180125327;
      }
      lVar21 = *(longlong *)(lVar26 + -8);
      if ((lVar26 - lVar21) - 8U < 0x20) {
        uVar32 = uVar30 + 0x28;
        goto LAB_180125322;
      }
LAB_180125b18:
      pcVar8 = (code *)swi(0x29);
      lVar21 = (*pcVar8)(5);
      puVar36 = puVar36 + 8;
LAB_180125b22:
      *(undefined8 *)(puVar36 + -8) = 0x180125b2a;
      func_0x0001803be378(lVar21,uVar31);
LAB_180125b2b:
      *(undefined8 *)(puVar36 + -8) = 0x180125b38;
      FUN_18010e0a0(puVar36 + 600);
      *(undefined8 *)(puVar36 + -8) = 0x180125b45;
      FUN_18011fa70(puVar36 + 0x200);
      *(undefined8 *)(puVar36 + -8) = 0x180125b53;
      FUN_1801209e0(puVar36 + 0x518);
      *(undefined8 *)(puVar36 + -8) = 0x180125b60;
      FUN_1801272a0(*(undefined8 *)(puVar36 + 0x508));
      plVar27 = *(longlong **)(puVar36 + 0x510);
      if (plVar27 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar27 + 1;
        lVar26 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + iVar13;
        UNLOCK();
        if ((int)lVar26 == 1) {
          pcVar8 = *(code **)(*plVar27 + 8);
          *(undefined8 *)(puVar36 + -8) = 0x180125b83;
          (*pcVar8)(plVar27);
          LOCK();
          piVar3 = (int *)((longlong)plVar27 + 0xc);
          iVar17 = *piVar3;
          *piVar3 = *piVar3 + iVar13;
          UNLOCK();
          if (iVar17 == 1) {
            pcVar8 = *(code **)(*plVar27 + 0x10);
            *(undefined8 *)(puVar36 + -8) = 0x180125b99;
            (*pcVar8)(plVar27);
          }
        }
      }
      if (*(longlong *)(puVar36 + 0xa8) != 0) {
        *(undefined8 *)(puVar36 + -8) = 0x180125bac;
        puVar23 = (undefined8 *)func_0x000180158a90();
        if (puVar23 != (undefined8 *)0x0) {
          pcVar8 = *(code **)*puVar23;
          *(undefined8 *)(puVar36 + -8) = 0x180125bbe;
          (*pcVar8)(puVar23,1);
          *(undefined8 *)(puVar36 + -8) = 0x180125bcd;
          func_0x000180159490(*(undefined8 *)(puVar36 + 0xa8),0);
        }
        *(undefined8 *)(puVar36 + -8) = 0x180125bdc;
        lVar26 = FUN_180158aa0(*(undefined8 *)(puVar36 + 0xa8),0);
        if (lVar26 != 0) {
          *(undefined8 *)(puVar36 + -8) = 0x180125bf0;
          puVar23 = (undefined8 *)FUN_180158aa0(*(undefined8 *)(puVar36 + 0xa8),0);
          if (puVar23 != (undefined8 *)0x0) {
            pcVar8 = *(code **)*puVar23;
            *(undefined8 *)(puVar36 + -8) = 0x180125c02;
            (*pcVar8)(puVar23,1);
          }
          *(undefined8 *)(puVar36 + -8) = 0x180125c14;
          FUN_1801594d0(*(undefined8 *)(puVar36 + 0xa8),0,0);
        }
        *(undefined8 *)(puVar36 + -8) = 0x180125c21;
        FUN_180158500(*(undefined8 *)(puVar36 + 0xa8));
      }
      plVar27 = *(longlong **)(puVar36 + 0xb8);
      if (plVar27 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar27 + 1;
        lVar26 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + iVar13;
        UNLOCK();
        if ((int)lVar26 == 1) {
          pcVar8 = *(code **)*plVar27;
          *(undefined8 *)(puVar36 + -8) = 0x180125c43;
          (*pcVar8)(plVar27);
          LOCK();
          piVar3 = (int *)((longlong)plVar27 + 0xc);
          iVar17 = *piVar3;
          *piVar3 = *piVar3 + iVar13;
          UNLOCK();
          if (iVar17 == 1) {
            pcVar8 = *(code **)(*plVar27 + 8);
            *(undefined8 *)(puVar36 + -8) = 0x180125c59;
            (*pcVar8)(plVar27);
          }
        }
      }
      *(undefined8 *)(puVar36 + -8) = 0x180125c67;
      FUN_18011fd70(puVar36 + 0x2e0);
      for (plVar27 = *(longlong **)(*(longlong *)(puVar36 + 0x288) + 0x30);
          plVar27 != (longlong *)0x0; plVar27 = (longlong *)plVar27[4]) {
        pcVar8 = *(code **)(*plVar27 + 8);
        *(undefined8 *)(puVar36 + -8) = 0x180125c89;
        (*pcVar8)(plVar27);
      }
      LOCK();
      iVar13 = _DAT_1805509d0 + iVar13;
      UNLOCK();
      bVar43 = _DAT_1805509d0 == 1;
      _DAT_1805509d0 = iVar13;
      if (bVar43) {
        *(undefined8 *)(puVar36 + -8) = 0x180125ca7;
        WSACleanup();
      }
      lVar26 = *(longlong *)(puVar36 + 0x288);
      plVar27 = *(longlong **)(lVar26 + 0x30);
      if (plVar27 != (longlong *)0x0) {
        do {
          pcVar8 = *(code **)(*plVar27 + 8);
          *(undefined8 *)(puVar36 + -8) = 0x180125cc9;
          (*pcVar8)(plVar27);
          plVar27 = (longlong *)plVar27[4];
        } while (plVar27 != (longlong *)0x0);
        lVar26 = *(longlong *)(puVar36 + 0x288);
      }
      lVar21 = *(longlong *)(lVar26 + 0x30);
      if (*(longlong *)(lVar26 + 0x30) != 0) {
        do {
          lVar22 = *(longlong *)(lVar21 + 0x20);
          pcVar8 = *(code **)(lVar21 + 0x28);
          *(undefined8 *)(puVar36 + -8) = 0x180125ced;
          (*pcVar8)(lVar21);
          *(longlong *)(lVar26 + 0x30) = lVar22;
          lVar21 = lVar22;
        } while (lVar22 != 0);
        lVar26 = *(longlong *)(puVar36 + 0x288);
      }
      plVar27 = *(longlong **)(puVar36 + 0x280);
      *(undefined8 *)(puVar36 + -8) = 0x180125d12;
      DeleteCriticalSection(lVar26);
      pcVar8 = *(code **)(*plVar27 + 0x10);
      *(undefined8 *)(puVar36 + -8) = 0x180125d2a;
      (*pcVar8)(plVar27,lVar26,0x38,8);
      pcVar8 = *(code **)**(undefined8 **)(puVar36 + 0x280);
      *(undefined8 *)(puVar36 + -8) = 0x180125d38;
      (*pcVar8)();
      uVar31 = *(ulonglong *)(puVar36 + 0x1f8);
      if (uVar31 < 0x10) goto LAB_180125d78;
      uVar30 = uVar31 + 1;
      lVar26 = *(longlong *)(puVar36 + 0x1e0);
      lVar21 = lVar26;
      if (0xfff < uVar30) {
        lVar21 = *(longlong *)(lVar26 + -8);
        if (0x1f < (lVar26 - lVar21) - 8U) {
          pcVar8 = (code *)swi(0x29);
          (*pcVar8)(5);
          puVar37 = puVar36 + 8;
LAB_180125dd5:
          *(undefined8 *)(puVar37 + -8) = 0x180125dda;
          FUN_18010e110();
          puVar36 = puVar37;
          goto LAB_180125ddb;
        }
        uVar30 = uVar31 + 0x28;
      }
      *(undefined8 *)(puVar36 + -8) = 0x180125d78;
      func_0x0001803be378(lVar21,uVar30);
LAB_180125d78:
      *(longlong **)(puVar36 + 0x1f0) = plVar19;
      *(undefined8 *)(puVar36 + 0x1f8) = 0xf;
      puVar36[0x1e0] = 0;
      *(undefined8 *)(puVar36 + -8) = 0x180125db1;
      FUN_1803be810(*(ulonglong *)(puVar36 + 0x678) ^ (ulonglong)puVar36);
      return;
    }
LAB_180125327:
    if ((ulonglong)plVar19[0xe] < 0x10) {
      plVar27 = plVar19 + 0xb;
    }
    else {
      plVar27 = (longlong *)plVar19[0xb];
    }
    uVar30 = plVar19[0xd];
    *(undefined8 *)(puVar36 + -8) = 0x18012535d;
    FUN_18011bea0(puVar36 + 0x180,(uVar30 + 2) / 3 << 2,0);
    *(uint *)(puVar36 + 0x44) = uVar41 | 0x60;
    puVar29 = puVar36 + 0x180;
    if (0xf < *(ulonglong *)(puVar36 + 0x198)) {
      puVar29 = *(undefined1 **)(puVar36 + 0x180);
    }
    *(undefined8 *)(puVar36 + -8) = 0x18012538b;
    iVar17 = FUN_1801d6f80(puVar29,plVar27,uVar30 & 0xffffffff);
    *(undefined8 *)(puVar36 + -8) = 0x18012539e;
    FUN_1801346c0(puVar36 + 0x180,(longlong)iVar17,0);
    *(undefined8 *)(puVar36 + -8) = 0x1801253b3;
    FUN_18010dcd0(puVar36 + 600,puVar36 + 0x180);
    *(uint *)(puVar36 + 0x44) = uVar41 | 0x40;
    uVar30 = *(ulonglong *)(puVar36 + 0x198);
    if (0xf < uVar30) {
      uVar32 = uVar30 + 1;
      lVar26 = *(longlong *)(puVar36 + 0x180);
      lVar21 = lVar26;
      if (0xfff < uVar32) {
        lVar21 = *(longlong *)(lVar26 + -8);
        if (0x1f < (lVar26 - lVar21) - 8U) goto LAB_180125b18;
        uVar32 = uVar30 + 0x28;
      }
      *(undefined8 *)(puVar36 + -8) = 0x1801253ff;
      func_0x0001803be378(lVar21,uVar32);
    }
    lVar26 = *(longlong *)(puVar36 + 0x268);
    puVar36[0x1a0] = 1;
    *(longlong *)(puVar36 + 0x1a8) = lVar26;
    iVar13 = *(int *)(puVar36 + 0x254);
    if (iVar13 == 8) {
      if (lVar26 == 0) goto LAB_180125433;
      goto LAB_180125f6c;
    }
    if (lVar26 == 0) {
LAB_180125433:
      if (((iVar13 - 4U & 0xfffffffc) == 0) && (iVar13 != 6)) goto LAB_180125465;
      *(undefined8 *)(puVar36 + -8) = 0x180125451;
      FUN_1801357b0(puVar36 + 0x200,0);
      *(undefined8 *)(puVar36 + -8) = 0x180125463;
      FUN_18012aa10(puVar36 + 0x200,0x1f);
    }
    else {
LAB_180125465:
      *(undefined8 *)(puVar36 + -8) = 0x18012547a;
      FUN_180135be0(puVar36 + 0x200,puVar36 + 0x1a0);
      *(undefined8 *)(puVar36 + -8) = 0x180125489;
      FUN_1801357b0(puVar36 + 0x200,0);
    }
    *(undefined8 *)(puVar36 + 0x180) = 0;
    *(undefined8 *)(puVar36 + 0x188) = 0;
    plVar19 = (longlong *)0x0;
    *(undefined8 *)(puVar36 + 400) = 0;
    *(undefined8 *)(puVar36 + -8) = 0x1801254bc;
    FUN_18011b610(puVar36 + 0x500,puVar36 + 0x200,puVar36 + 0x180);
    if (((*(ulonglong *)(puVar36 + 400) & 1) == 0) ||
       ((*(ulonglong *)(puVar36 + 400) == 1 && (*(int *)(puVar36 + 0x180) == 0)))) {
      *(undefined8 *)(puVar36 + 0xe0) = 0;
      *(undefined8 *)(puVar36 + 0xe8) = 0;
      *(undefined8 *)(puVar36 + 0xc0) = 0;
      *(undefined8 *)(puVar36 + 200) = 0;
      *(undefined8 *)(puVar36 + 0xd0) = 0;
      *(undefined8 *)(puVar36 + 0xd8) = 0;
      *(undefined8 *)(puVar36 + 0xe0) = 0;
      iVar17 = -1;
      iVar13 = -1;
      *(undefined8 *)(puVar36 + 0xe8) = 0xffffffffffffffff;
      *(undefined8 *)(puVar36 + -8) = 0x18012552c;
      FUN_1803e8ea0(puVar36 + 0x330,0,0x150);
      *(undefined8 *)(puVar36 + 0x348) = 0;
      *(undefined8 *)(puVar36 + 0x350) = 0;
      *(undefined8 *)(puVar36 + 0x358) = 0;
      *(undefined8 *)(puVar36 + 0x360) = 0;
      *(undefined4 *)(puVar36 + 0x368) = 0x2000;
      *(undefined2 *)(puVar36 + 0x36c) = 0;
      *(undefined4 *)(puVar36 + 0x370) = 0;
      *(undefined **)(puVar36 + 0x330) = &UNK_1803f1998;
      *(undefined8 *)(puVar36 + 0x378) = 0;
      *(undefined8 *)(puVar36 + 0x380) = 0;
      *(undefined8 *)(puVar36 + 0x388) = 0;
      *(undefined8 *)(puVar36 + 0x390) = 0;
      *(undefined8 *)(puVar36 + 0x378) = 0;
      *(undefined1 **)(puVar36 + 0x380) = puVar36 + 0x378;
      *(undefined1 **)(puVar36 + 0x388) = puVar36 + 0x378;
      *(undefined4 *)(puVar36 + 0x390) = 0;
      *(undefined8 *)(puVar36 + 0x398) = 0;
      *(undefined8 *)(puVar36 + 0x3a0) = 0;
      *(undefined1 **)(puVar36 + 0x398) = puVar36 + 0x398;
      *(undefined1 **)(puVar36 + 0x3a0) = puVar36 + 0x398;
      *(undefined8 *)(puVar36 + 0x3a8) = 0;
      *(undefined8 *)(puVar36 + 0x3b0) = 0;
      *(undefined8 *)(puVar36 + 0x3b8) = 0;
      *(undefined8 *)(puVar36 + 0x3c0) = 0;
      *(undefined4 *)(puVar36 + 0x3c8) = 0xb;
      *(undefined4 *)(puVar36 + 0x3cc) = 200;
      *(undefined8 *)(puVar36 + 0x3d0) = 0;
      *(undefined8 *)(puVar36 + 0x3d8) = 0;
      *(undefined8 *)(puVar36 + 0x3e0) = 0;
      *(undefined8 *)(puVar36 + 1000) = 0xf;
      puVar36[0x3d0] = 0;
      *(undefined1 **)(puVar36 + 0x3f0) = puVar36 + 0x3d0;
      *(undefined2 *)(puVar36 + 0x3f8) = 0;
      puVar36[0x3fa] = 0;
      *(undefined8 *)(puVar36 + 0x438) = 0;
      *(undefined8 *)(puVar36 + 0x478) = 0;
      puVar36[0x338] = 1;
      *(undefined4 *)(puVar36 + 0x339) = *(undefined4 *)(puVar36 + 0x1a1);
      *(undefined2 *)(puVar36 + 0x33d) = *(undefined2 *)(puVar36 + 0x1a5);
      puVar36[0x33f] = puVar36[0x1a7];
      *(undefined8 *)(puVar36 + 0x340) = 0x2000000;
      *(undefined4 *)(puVar36 + 0x374) = 2;
      *(undefined8 *)(puVar36 + 0x1c0) = 0;
      *(undefined8 *)(puVar36 + 0x1c8) = 0;
      *(undefined8 *)(puVar36 + 0x1d0) = 0;
      do {
        *(undefined8 *)(puVar36 + -8) = 0x1801256f5;
        FUN_18011a230(puVar36 + 0x500,puVar36 + 0xc0,puVar36 + 0x330,puVar36 + 0x1c0);
        if (((puVar36[0x1d0] & 1) != 0) &&
           ((*(longlong *)(puVar36 + 0x1d0) != 1 || (*(int *)(puVar36 + 0x1c0) != 0)))) break;
      } while (*(int *)(puVar36 + 0x370) != 0xb);
      lVar26 = *(longlong *)(puVar36 + 0xe0);
      if (((puVar36[0x1d0] & 1) != 0) &&
         ((*(longlong *)(puVar36 + 0x1d0) != 1 || (*(int *)(puVar36 + 0x1c0) != 0))))
      goto LAB_180126007;
      *(undefined8 *)(puVar36 + 0x480) = 0;
      *(undefined8 *)(puVar36 + 0x488) = 0;
      *(undefined8 *)(puVar36 + 0x490) = 0;
      *(undefined8 *)(puVar36 + 0x498) = 0;
      *(undefined8 *)(puVar36 + 0x4a0) = 0;
      *(undefined8 *)(puVar36 + 0x4a8) = 0;
      *(undefined8 *)(puVar36 + 0x4b0) = 0;
      *(undefined8 *)(puVar36 + 0x4b8) = 0;
      *(undefined8 *)(puVar36 + 0x4c0) = 0;
      *(undefined8 *)(puVar36 + 0x4c8) = 0;
      *(undefined8 *)(puVar36 + 0x4d0) = 0;
      *(undefined8 *)(puVar36 + 0x4d8) = 0;
      *(undefined8 *)(puVar36 + 0x4e0) = 0;
      *(undefined8 *)(puVar36 + 0x4e8) = 0;
      *(undefined8 *)(puVar36 + 0x4f0) = 0;
      *(undefined8 *)(puVar36 + -8) = 0x1801257a3;
      FUN_18011c3c0(puVar36 + 0x480,puVar36 + 0x378);
      *(undefined4 *)(puVar36 + 0x2a0) = *(undefined4 *)(puVar36 + 0x4d4);
      *(undefined8 *)(puVar36 + 0x2a8) = 0;
      *(undefined8 *)(puVar36 + 0x2b0) = 0;
      *(undefined8 *)(puVar36 + 0x2b8) = 0;
      *(undefined8 *)(puVar36 + -8) = 0x1801257db;
      FUN_18011ba70(puVar36 + 0x2c0,puVar36 + 0x4d8);
      for (puVar23 = *(undefined8 **)(puVar36 + 0x4a0); puVar23 != (undefined8 *)(puVar36 + 0x4a0);
          puVar23 = (undefined8 *)*puVar23) {
        sVar4 = *(short *)((longlong)puVar23 + 0x34);
        if (((sVar4 != 0x1f) && (sVar4 != 0x6b)) && (sVar4 != 0x19)) {
          puVar1 = (ushort *)(puVar23 + 6);
          puVar33 = (undefined8 *)0x0;
          if (puVar1 != (ushort *)0x0) {
            puVar33 = puVar23;
          }
          *(undefined8 *)(puVar36 + 0x60) = 0;
          *(undefined8 *)(puVar36 + 0x68) = 0;
          *(undefined8 *)(puVar36 + 0x70) = 0;
          *(undefined8 *)(puVar36 + 0x78) = 0;
          uVar5 = *puVar1;
          *(undefined8 *)(puVar36 + -8) = 0x180125851;
          FUN_18010d4f0(puVar36 + 0x60,puVar33 + 7,(ulonglong)uVar5 - 2);
          puVar33 = (undefined8 *)0x0;
          if (puVar1 != (ushort *)0x0) {
            puVar33 = puVar23;
          }
          *(undefined8 *)(puVar36 + 0x80) = 0;
          *(undefined8 *)(puVar36 + 0x88) = 0;
          *(undefined8 *)(puVar36 + 0x90) = 0;
          *(undefined8 *)(puVar36 + 0x98) = 0;
          uVar12 = *(undefined2 *)((longlong)puVar23 + 0x32);
          uVar5 = *puVar1;
          *(undefined8 *)(puVar36 + -8) = 0x180125893;
          FUN_18010d4f0(puVar36 + 0x80,(longlong)puVar33 + (ulonglong)uVar5 + 0x38,uVar12);
          puVar33 = *(undefined8 **)(puVar36 + 0x2b0);
          if (puVar33 == *(undefined8 **)(puVar36 + 0x2b8)) {
            *(undefined8 *)(puVar36 + -8) = 0x180125949;
            FUN_18010fae0(puVar36 + 0x2a8,puVar33,puVar36 + 0x60);
          }
          else {
            *puVar33 = *(undefined8 *)(puVar36 + 0x60);
            puVar33[1] = *(undefined8 *)(puVar36 + 0x68);
            puVar33[2] = *(undefined8 *)(puVar36 + 0x70);
            puVar33[3] = *(undefined8 *)(puVar36 + 0x78);
            *(undefined8 *)(puVar36 + 0x70) = 0;
            *(undefined8 *)(puVar36 + 0x78) = 0xf;
            puVar36[0x60] = 0;
            puVar33[4] = *(undefined8 *)(puVar36 + 0x80);
            puVar33[5] = *(undefined8 *)(puVar36 + 0x88);
            puVar33[6] = *(undefined8 *)(puVar36 + 0x90);
            puVar33[7] = *(undefined8 *)(puVar36 + 0x98);
            *(undefined8 *)(puVar36 + 0x90) = 0;
            *(undefined8 *)(puVar36 + 0x98) = 0xf;
            puVar36[0x80] = 0;
            *(longlong *)(puVar36 + 0x2b0) = *(longlong *)(puVar36 + 0x2b0) + 0x40;
          }
          *(undefined8 *)(puVar36 + -8) = 0x180125954;
          FUN_180120440(puVar36 + 0x60);
        }
      }
      *(undefined8 *)(puVar36 + 0x180) = 0;
      *(undefined8 *)(puVar36 + 0x188) = 0;
      *(undefined8 *)(puVar36 + 400) = 0;
      *(undefined8 *)(puVar36 + -8) = 0x180125991;
      FUN_180115d00(puVar36 + 0x508,puVar36 + 0x518,puVar36 + 0x40,puVar36 + 0x180);
      puVar6 = *(undefined4 **)(puVar36 + 0x128);
      *puVar6 = *(undefined4 *)(puVar36 + 0x2a0);
      uVar20 = *(undefined8 *)(puVar36 + 0x2b8);
      *(undefined8 *)(puVar36 + 0x2b8) = 0;
      uVar25 = *(undefined8 *)(puVar36 + 0x2b0);
      *(undefined8 *)(puVar36 + 0x2b0) = 0;
      uVar7 = *(undefined8 *)(puVar36 + 0x2a8);
      *(undefined8 *)(puVar36 + 0x2a8) = 0;
      *(undefined8 *)(puVar6 + 2) = uVar7;
      *(undefined8 *)(puVar6 + 4) = uVar25;
      *(undefined8 *)(puVar6 + 6) = uVar20;
      *(undefined8 *)(puVar6 + 8) = *(undefined8 *)(puVar36 + 0x2c0);
      *(undefined8 *)(puVar6 + 10) = *(undefined8 *)(puVar36 + 0x2c8);
      *(undefined8 *)(puVar6 + 0xc) = *(undefined8 *)(puVar36 + 0x2d0);
      *(undefined8 *)(puVar6 + 0xe) = *(undefined8 *)(puVar36 + 0x2d8);
      *(undefined8 *)(puVar36 + 0x2d0) = 0;
      *(undefined8 *)(puVar36 + 0x2d8) = 0xf;
      puVar36[0x2c0] = 0;
      *(uint *)(puVar36 + 0x44) = uVar41 | 0x41;
      *(undefined8 *)(puVar36 + -8) = 0x180125a40;
      FUN_18010e0a0(puVar36 + 0x2c0);
      *(undefined8 *)(puVar36 + -8) = 0x180125a4d;
      FUN_180126660(puVar36 + 0x2a8);
      *(undefined8 *)(puVar36 + -8) = 0x180125a5b;
      FUN_18010e0a0(puVar36 + 0x4d8);
      *(undefined8 *)(puVar36 + -8) = 0x180125a68;
      FUN_18011fa70(puVar36 + 0x480);
      plVar27 = *(longlong **)(puVar36 + 0x478);
      if (plVar27 != (longlong *)0x0) {
        pcVar8 = *(code **)(*plVar27 + 0x20);
        *(undefined8 *)(puVar36 + -8) = 0x180125a8a;
        (*pcVar8)(plVar27,CONCAT71((int7)((ulonglong)(puVar36 + 0x440) >> 8),
                                   plVar27 != (longlong *)(puVar36 + 0x440)));
        *(undefined8 *)(puVar36 + 0x478) = 0;
      }
      plVar27 = *(longlong **)(puVar36 + 0x438);
      if (plVar27 != (longlong *)0x0) {
        pcVar8 = *(code **)(*plVar27 + 0x20);
        *(undefined8 *)(puVar36 + -8) = 0x180125ab3;
        (*pcVar8)(plVar27,CONCAT71((int7)((ulonglong)(puVar36 + 0x400) >> 8),
                                   plVar27 != (longlong *)(puVar36 + 0x400)));
        *(undefined8 *)(puVar36 + 0x438) = 0;
      }
      *(undefined8 *)(puVar36 + -8) = 0x180125ac8;
      FUN_18010e0a0(puVar36 + 0x3d0);
      *(undefined8 *)(puVar36 + -8) = 0x180125ad5;
      FUN_18011fa70(puVar36 + 0x378);
      if (*(longlong *)(puVar36 + 0x358) != 0) {
        *(undefined8 *)(puVar36 + -8) = 0x180125ae7;
        func_0x0001803be378();
      }
      lVar21 = *(longlong *)(puVar36 + 0xc0);
      if (lVar21 != 0) {
        uVar31 = lVar26 - lVar21;
        iVar13 = iVar17;
        if (0xfff < uVar31) {
          if (0x1f < (lVar21 - *(longlong *)(lVar21 + -8)) - 8U) goto LAB_180125b18;
          uVar31 = uVar31 + 0x27;
          lVar21 = *(longlong *)(lVar21 + -8);
        }
        goto LAB_180125b22;
      }
      goto LAB_180125b2b;
    }
  }
  *(undefined4 *)(puVar36 + 0x20) = 9;
  *(undefined8 *)(puVar36 + -8) = 0x180125fe2;
  uVar20 = func_0x00018011f340(puVar36 + 0x1a0,&UNK_1803f2360,0x334,&UNK_1803f2030);
  *(undefined8 *)(puVar36 + -8) = 0x180125ffa;
  uVar25 = FUN_18011f3c0(puVar36 + 0xc0,puVar36 + 0x180);
  *(undefined8 *)(puVar36 + -8) = 0x180126006;
  FUN_18011aa40(uVar25,uVar20);
LAB_180126007:
  *(undefined4 *)(puVar36 + 0x20) = 9;
  *(undefined8 *)(puVar36 + -8) = 0x180126030;
  uVar20 = func_0x00018011f340(puVar36 + 0x180,&UNK_1803f2620,0x242,&UNK_1803f23d0);
  *(undefined8 *)(puVar36 + -8) = 0x180126045;
  uVar25 = FUN_18011f3c0(puVar36 + 0x60,puVar36 + 0x1c0);
  *(undefined8 *)(puVar36 + -8) = 0x180126051;
  FUN_18011aa40(uVar25,uVar20);
  pcVar8 = (code *)swi(3);
  (*pcVar8)();
  return;
}


//==== 180126060

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180126060(undefined8 *param_1,longlong *param_2,undefined2 param_3)

{
  undefined8 *puVar1;
  longlong *plVar2;
  undefined1 auStack_1f8 [32];
  undefined4 uStack_1d8;
  longlong *plStack_1d0;
  undefined8 *puStack_1c8;
  longlong alStack_1b8 [7];
  longlong *plStack_180;
  undefined *apuStack_178 [7];
  undefined **ppuStack_140;
  longlong *plStack_138;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined2 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_48;
  ulonglong uStack_38;
  
  uStack_38 = _DAT_18054d2c0 ^ (ulonglong)auStack_1f8;
  uStack_1d8 = 0;
  uStack_128 = 0;
  uStack_120 = 0;
  uStack_118 = 0;
  uStack_110 = 0;
  puStack_1c8 = param_1;
  plStack_138 = param_2;
  FUN_18010d4f0(&uStack_128,&UNK_1803f1bd8,9);
  uStack_108 = 0x1f90;
  uStack_f8 = 0;
  uStack_f0 = 0;
  uStack_e8 = 0xf;
  uStack_100 = 0;
  uStack_d8 = 0;
  uStack_d0 = 0;
  uStack_c8 = 0xf;
  uStack_e0 = 0;
  uStack_b8 = 0;
  uStack_b0 = 0;
  uStack_a8 = 0xf;
  uStack_c0 = 0;
  uStack_98 = 0;
  uStack_90 = 0;
  uStack_88 = 0xf;
  uStack_a0 = 0;
  uStack_78 = 0;
  uStack_70 = 0;
  uStack_68 = 0xf;
  uStack_80 = 0;
  uStack_60 = 4;
  uStack_58 = 0x40;
  uStack_50 = 0x1000000;
  uStack_48 = 0x1e;
  FUN_18010f890(&uStack_128,&UNK_1803f1bd0,7);
  uStack_108 = param_3;
  FUN_18010f890(&uStack_c0,&UNK_1803ee2c0,0x4f5);
  FUN_18010f890(&uStack_a0,&UNK_1803ee7c0,0x6a8);
  *param_1 = 0;
  plStack_1d0 = alStack_1b8;
  plStack_180 = (longlong *)0x0;
  puVar1 = (undefined8 *)param_2[7];
  if (puVar1 != (undefined8 *)0x0) {
    plStack_180 = (longlong *)(**(code **)*puVar1)(puVar1,alStack_1b8);
  }
  FUN_180117b10(param_1,&uStack_128,alStack_1b8);
  uStack_1d8 = 1;
  if (plStack_180 != (longlong *)0x0) {
    (**(code **)(*plStack_180 + 0x20))
              (plStack_180,CONCAT71((int7)((ulonglong)alStack_1b8 >> 8),plStack_180 != alStack_1b8))
    ;
  }
  apuStack_178[0] = &UNK_1803f2c78;
  ppuStack_140 = apuStack_178;
  FUN_18014f090(*param_1,apuStack_178);
  func_0x00018014fb70(*param_1);
  FUN_18010e0a0(&uStack_80);
  FUN_18010e0a0(&uStack_a0);
  FUN_18010e0a0(&uStack_c0);
  FUN_18010e0a0(&uStack_e0);
  FUN_18010e0a0(&uStack_100);
  FUN_18010e0a0(&uStack_128);
  plVar2 = (longlong *)param_2[7];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_2);
    param_2[7] = 0;
  }
  FUN_1803be810(uStack_38 ^ (ulonglong)auStack_1f8);
  return;
}


//==== 1801263f0

void FUN_1801263f0(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  code *pcVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined *puVar5;
  bool bVar6;
  longlong lStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  longlong *plStack_28;
  longlong lStack_20;
  char cStack_18;
  
  if (*(longlong *)(param_1 + 0x40) != 0) {
    lStack_48 = param_2 + 0x20;
    if (0xf < *(ulonglong *)(param_2 + 0x38)) {
      lStack_48 = *(longlong *)lStack_48;
    }
    uStack_40 = *(undefined8 *)(param_2 + 0x30);
    FUN_180124040(&plStack_28,&lStack_48);
    if (cStack_18 != '\0') {
      if (lStack_20 == 10) {
        lVar4 = *plStack_28 + -0x676f4c726f6a614d;
        if (lVar4 == 0) {
          lVar4 = (ulonglong)*(ushort *)(plStack_28 + 1) - 0x6e69;
        }
        bVar6 = lVar4 == 0;
      }
      else {
        bVar6 = false;
      }
      puVar5 = &UNK_1803f1bb8;
      if (bVar6) {
        puVar5 = &UNK_1803f1ba0;
      }
      lStack_48 = 0;
      uStack_40 = 0;
      uStack_38 = 0;
      uStack_30 = 0;
      uVar3 = FUN_1803e93c0(puVar5);
      FUN_18010d4f0(&lStack_48,puVar5,uVar3);
      plVar1 = *(longlong **)(param_1 + 0x40);
      if (plVar1 == (longlong *)0x0) {
        FUN_1803bbf54();
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
      (**(code **)(*plVar1 + 0x10))(plVar1,&lStack_48);
      FUN_18010e0a0(&lStack_48);
    }
  }
  return;
}


//==== 180126660

void FUN_180126660(longlong *param_1)

{
  code *pcVar1;
  longlong lVar2;
  longlong lVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 auStack_28 [8];
  undefined1 auStack_20 [24];
  
  puVar4 = auStack_28;
  puVar5 = auStack_28;
  lVar3 = *param_1;
  if (lVar3 == 0) {
    return;
  }
  lVar2 = param_1[1];
  for (; lVar3 != lVar2; lVar3 = lVar3 + 0x40) {
    FUN_18010e0a0(lVar3 + 0x20);
    FUN_18010e0a0(lVar3);
  }
  lVar3 = *param_1;
  if (0xfff < (param_1[2] - lVar3 & 0xffffffffffffffc0U)) {
    lVar2 = *(longlong *)(lVar3 + -8);
    if ((lVar3 - lVar2) - 8U < 0x20) goto LAB_1801266da;
    pcVar1 = (code *)swi(0x29);
    lVar3 = (*pcVar1)(5);
    puVar4 = auStack_20;
  }
  lVar2 = lVar3;
  puVar5 = puVar4;
LAB_1801266da:
  *(undefined8 *)(puVar5 + -8) = 0x1801266df;
  func_0x0001803be378(lVar2);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}


//==== 18014bf60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_18014bf60(longlong *param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  ushort *puVar1;
  int *piVar2;
  ushort uVar3;
  undefined2 uVar4;
  code *pcVar5;
  byte bVar6;
  char cVar7;
  byte bVar8;
  undefined1 uVar9;
  int iVar10;
  uint uVar11;
  undefined8 uVar12;
  longlong lVar13;
  longlong lVar14;
  longlong lVar15;
  undefined8 *puVar16;
  longlong *plVar17;
  undefined1 *puVar18;
  longlong *plVar19;
  undefined1 *puVar20;
  undefined1 *puVar21;
  undefined1 *puVar22;
  ulonglong uVar23;
  undefined1 *puVar24;
  undefined *puVar25;
  longlong unaff_GS_OFFSET;
  bool bVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined4 uVar30;
  undefined8 uStack_830;
  undefined1 auStack_828 [8];
  undefined1 auStack_820 [24];
  undefined1 auStack_808 [16];
  undefined8 uStack_7f8;
  undefined *puStack_7f0;
  longlong alStack_7e8 [2];
  longlong *aplStack_7d8 [2];
  ulonglong auStack_7c8 [4];
  undefined8 uStack_7a8;
  undefined8 *puStack_7a0;
  longlong alStack_798 [10];
  longlong alStack_748 [16];
  longlong alStack_6c8 [14];
  char acStack_658 [72];
  char acStack_610 [56];
  undefined8 uStack_5d8;
  undefined8 uStack_5d0;
  undefined8 uStack_5c8;
  undefined8 uStack_5c0;
  ulonglong auStack_5b8 [2];
  longlong alStack_5a8 [4];
  undefined8 auStack_588 [6];
  undefined8 auStack_558 [6];
  undefined8 *****apppppuStack_528 [3];
  ulonglong auStack_510 [8];
  undefined *puStack_4d0;
  longlong lStack_4c8;
  longlong lStack_4c0;
  undefined8 uStack_4b8;
  ulonglong auStack_4b0 [25];
  undefined *puStack_3e8;
  undefined1 uStack_3e0;
  undefined4 uStack_3df;
  undefined2 uStack_3db;
  undefined1 uStack_3d9;
  longlong lStack_3d8;
  undefined8 uStack_3d0;
  undefined8 uStack_3c8;
  longlong lStack_3c0;
  undefined8 uStack_3b8;
  undefined4 uStack_3b0;
  undefined2 uStack_3ac;
  int iStack_3a8;
  undefined4 uStack_3a4;
  undefined8 uStack_3a0;
  undefined8 *puStack_398;
  undefined8 *puStack_390;
  undefined8 uStack_388;
  undefined8 *****pppppuStack_380;
  undefined8 *****pppppuStack_378;
  undefined8 uStack_370;
  undefined8 uStack_368;
  undefined8 uStack_360;
  undefined8 uStack_358;
  undefined8 uStack_350;
  ulonglong uStack_348;
  undefined8 uStack_340;
  undefined8 uStack_338;
  undefined8 uStack_330;
  ulonglong *puStack_328;
  undefined2 uStack_320;
  undefined1 uStack_31e;
  longlong alStack_318 [7];
  longlong *plStack_2e0;
  longlong alStack_2d8 [7];
  longlong *plStack_2a0;
  char acStack_258 [24];
  longlong alStack_240 [2];
  undefined1 auStack_230 [8];
  longlong alStack_228 [10];
  undefined1 auStack_1d8 [56];
  undefined1 auStack_1a0 [352];
  ulonglong uStack_40;
  
  uStack_40 = _DAT_18054d2c0 ^ (ulonglong)auStack_828;
  auStack_7c8[0] = auStack_7c8[0] & 0xffffffff00000000;
  alStack_798[5] = 0;
  alStack_798[7] = 0;
  alStack_798[8] = 0;
  alStack_798[6] = 0;
  aplStack_7d8[0] = param_1;
  aplStack_7d8[1] = (longlong *)param_3;
  auStack_7c8[1] = param_2;
  auStack_7c8[2] = param_4;
  uStack_7a8 = param_1;
  alStack_798[4] = param_4;
  uStack_5d8 = param_2;
  uStack_5d0 = param_3;
  FUN_18011c560(alStack_798 + 7);
  FUN_1801de4d0();
  uVar12 = func_0x00018015ebb0();
  lVar13 = FUN_180158bc0(uVar12);
  alStack_798[6] = lVar13;
  if (lVar13 == 0) {
    uVar11 = FUN_1801de600();
    uStack_5c8 = (undefined *)0x0;
    if ((int)uVar11 < 0) {
      uVar11 = uVar11 & 0x7fffffff;
      if (_DAT_180546208 + 0x4d54ee85da812030U < 2) {
        bVar8 = uVar11 != 0;
        uStack_5c0 = &DAT_180546200;
      }
      else {
        bVar8 = (**(code **)(_DAT_180546200 + 0x30))(&DAT_180546200,uVar11);
        uStack_5c0 = &DAT_180546200;
      }
    }
    else {
      if (_DAT_1805462e8 + 0x4d54ee85da812030U < 2) {
        bVar8 = uVar11 != 0;
      }
      else {
        bVar8 = (**(code **)(_DAT_1805462e0 + 0x30))(&DAT_1805462e0,uVar11);
      }
      uStack_5c0 = &DAT_1805462e0;
    }
    auStack_5b8[0] = (ulonglong)bVar8 + 2;
    uStack_5c8 = (undefined *)CONCAT44(uStack_5c8._4_4_,uVar11);
    uStack_7f8 = (undefined8 *****)&UNK_1803efcc0;
    puStack_7f0 = &UNK_1803efc60;
    alStack_7e8[0] = 0x1a0000016f;
    if (((auStack_5b8[0] & 1) == 0) || ((auStack_5b8[0] == 1 && (uVar11 == 0)))) goto LAB_18014c039;
LAB_18014d8f8:
    FUN_18012a6d0(&uStack_5c8,&UNK_1803efd30,&uStack_7f8);
LAB_18014d912:
    FUN_18012a6d0(&uStack_5c8,&UNK_1803f54e8,&uStack_7f8);
LAB_18014d92c:
    FUN_18012a6d0(&uStack_5c8,&UNK_1803f2788,&uStack_7f8);
LAB_18014d946:
    FUN_1803beda0(&DAT_180550a40);
    if (_DAT_180550a40 == -1) {
      _DAT_180550a10 = -0x69b9d8257ea40df0;
      _DAT_180550a18 = 0;
      uRam0000000180550a20 = 0;
      _DAT_180550a28 = 0;
      uRam0000000180550a30 = 0;
      _DAT_180550a38 = 0;
      _DAT_180550a08 = &UNK_1803f0000;
      FUN_1803bed34(&DAT_180550a40);
    }
  }
  else {
    FUN_1801580d0(lVar13,0x7b,0x301,0);
LAB_18014c039:
    puVar25 = &DAT_1805462e0;
    func_0x000180159500(lVar13,0x20000);
    uStack_5c8 = &UNK_1803efcc0;
    uStack_5c0 = &UNK_1803efd40;
    auStack_5b8[0] = 0x18000001e1;
    func_0x000180159500(lVar13,0x96000850);
    plVar19 = aplStack_7d8[0];
    uStack_5c8 = &UNK_1803efcc0;
    uStack_5c0 = &UNK_1803efd40;
    auStack_5b8[0] = 0x18000001e1;
    FUN_180149c50(aplStack_7d8[0],apppppuStack_528,aplStack_7d8[1]);
    uStack_7f8 = apppppuStack_528;
    if (0xf < auStack_510[0]) {
      uStack_7f8 = apppppuStack_528[0];
    }
    puStack_7f0 = (undefined *)apppppuStack_528[2];
    uStack_5c8 = (undefined *)0x0;
    uStack_5c0 = (undefined *)0x0;
    auStack_5b8[0] = 0;
    FUN_180157d50(alStack_798 + 5,alStack_798,&uStack_7f8,&uStack_5c8);
    uStack_7f8 = (undefined8 *****)&UNK_1803efcc0;
    puStack_7f0 = &UNK_1803f53d0;
    alStack_7e8[0] = 0x18000002e4;
    if (((auStack_5b8[0] & 1) != 0) && ((auStack_5b8[0] != 1 || ((int)uStack_5c8 != 0)))) {
      FUN_18012a6d0(&uStack_5c8,&UNK_1803f5438,&uStack_7f8);
      goto LAB_18014d8f8;
    }
    plVar17 = plVar19 + 0x5a;
    uVar23 = plVar19[0x5c];
    if (uVar23 == 0) {
      plVar17 = (longlong *)0x0;
    }
    else if (0xf < (ulonglong)plVar19[0x5d]) {
      plVar17 = (longlong *)*plVar17;
    }
    FUN_1801de4d0();
    uStack_7f8 = (undefined8 *****)func_0x000180158a80(lVar13);
    auStack_7c8[0] = func_0x000180158a90(lVar13);
    lVar14 = FUN_1801e2eb0(plVar17,uVar23 & 0xffffffff);
    if ((lVar14 == 0) || (lVar15 = FUN_1801ee380(lVar14,0,uStack_7f8,auStack_7c8[0]), lVar15 == 0))
    {
LAB_18014c34e:
      uVar11 = FUN_1801de600();
      uStack_7f8 = (undefined8 *****)0x0;
      puStack_7f0 = (undefined *)0x0;
      if ((int)uVar11 < 0) {
        uVar11 = uVar11 & 0x7fffffff;
        if (_DAT_180546208 + 0x4d54ee85da812030U < 2) {
          bVar8 = uVar11 != 0;
          puVar25 = &DAT_180546200;
        }
        else {
          bVar8 = (**(code **)(_DAT_180546200 + 0x30))(&DAT_180546200,uVar11);
          puVar25 = &DAT_180546200;
        }
      }
      else if (_DAT_1805462e8 + 0x4d54ee85da812030U < 2) {
        bVar8 = uVar11 != 0;
      }
      else {
        bVar8 = (**(code **)(_DAT_1805462e0 + 0x30))(&DAT_1805462e0,uVar11);
      }
      uVar23 = (ulonglong)bVar8 + 2;
      uStack_5c8 = (undefined *)CONCAT44(uStack_7f8._4_4_,uVar11);
      uStack_5c0 = puVar25;
      auStack_5b8[0] = uVar23;
      if (lVar14 != 0) {
        FUN_1801d4630(lVar14);
      }
    }
    else {
      iVar10 = FUN_180160f50(lVar13,lVar15);
      if (iVar10 != 1) {
        FUN_1801e4d10(lVar15);
        goto LAB_18014c34e;
      }
      uStack_5c8 = (undefined *)0x0;
      uStack_5c0 = (undefined *)0x0;
      auStack_5b8[0] = 0;
      FUN_1801e4d10(lVar15);
      FUN_1801d4630(lVar14);
      uVar23 = 0;
      uVar11 = 0;
    }
    uStack_7f8 = (undefined8 *****)&UNK_1803efcc0;
    puStack_7f0 = &UNK_1803f5450;
    alStack_7e8[0] = 0x180000034b;
    if (((uVar23 & 1) != 0) && ((uVar23 != 1 || (uVar11 != 0)))) goto LAB_18014d912;
    FUN_1803e8ea0(acStack_258 + 0x10,0,0x208);
    FUN_180146810(alStack_240,auStack_7c8[1]);
    FUN_18010ea30(auStack_1a0,alStack_798[6],auStack_1d8);
    lVar13 = *(longlong *)(auStack_7c8[2] + 0x10) - *(longlong *)(auStack_7c8[2] + 8);
    if (lVar13 != 0) {
      uStack_5c8 = (undefined *)0x0;
      uStack_5c0 = (undefined *)0x0;
      auStack_5b8[0] = 0;
      alStack_748[0]._0_4_ = 1;
      alStack_748[1] = *(longlong *)(auStack_7c8[2] + 8);
      alStack_748[2] = lVar13;
      alStack_748[3] = lVar13;
      FUN_18013d650(alStack_240,auStack_1a0,alStack_748,&uStack_5c8);
      uStack_7f8 = (undefined8 *****)&UNK_1803f1fc0;
      puStack_7f0 = &UNK_1803f6eb0;
      alStack_7e8[0] = 0x1a000001b9;
      if (((auStack_5b8[0] & 1) == 0) || ((auStack_5b8[0] == 1 && ((int)uStack_5c8 == 0))))
      goto LAB_18014c555;
      goto LAB_18014d92c;
    }
    FUN_180152650(acStack_258 + 0x10,1);
LAB_18014c555:
    alStack_6c8[0] = 0;
    alStack_6c8[1] = 0;
    alStack_6c8[2] = 0;
    alStack_6c8[3] = 0;
    alStack_6c8[4] = 0;
    alStack_6c8[5] = 0xffffffffffffffff;
    FUN_1803e8ea0(&puStack_3e8,0,0x150);
    uStack_3d0 = 0;
    uStack_3c8 = 0;
    lStack_3c0 = 0;
    uStack_3b8 = 0;
    uStack_3ac = 0;
    iStack_3a8 = 0;
    puStack_3e8 = &UNK_1803f60a0;
    uStack_3a0 = 0;
    puStack_398 = &uStack_3a0;
    puStack_390 = &uStack_3a0;
    uStack_388 = 0;
    pppppuStack_380 = &pppppuStack_380;
    pppppuStack_378 = &pppppuStack_380;
    uStack_370 = 0;
    uStack_368 = 0;
    uStack_360 = 0;
    uStack_358 = 0;
    uStack_350 = 0xb;
    uStack_340 = 0;
    uStack_338 = 0;
    uStack_330 = 0xf;
    uStack_348 = 0;
    puStack_328 = &uStack_348;
    uStack_320 = 0;
    uStack_31e = 0;
    plStack_2e0 = (longlong *)0x0;
    plStack_2a0 = (longlong *)0x0;
    uStack_3e0 = 1;
    uStack_3df = uStack_7a8._1_4_;
    uStack_3db = uStack_7a8._5_2_;
    uStack_3d9 = uStack_7a8._7_1_;
    lStack_3d8 = aplStack_7d8[0][0x1b];
    uStack_3b0 = 0x10000;
    uStack_3a4 = 2;
    uStack_5c8 = (undefined *)0x0;
    uStack_5c0 = (undefined *)0x0;
    auStack_5b8[0] = 0;
    do {
      FUN_180144630(acStack_258 + 0x10,alStack_6c8,&puStack_3e8,&uStack_5c8);
      if (((auStack_5b8[0] & 1) != 0) && ((auStack_5b8[0] != 1 || ((int)uStack_5c8 != 0)))) break;
    } while (iStack_3a8 != 0xb);
    if (*(int *)(*(longlong *)(*(longlong *)(unaff_GS_OFFSET + 0x58) + (ulonglong)__tls_index * 8) +
                0x14) < _DAT_180550a40) goto LAB_18014d946;
  }
  puVar21 = auStack_828;
  puVar18 = auStack_828;
  puVar22 = auStack_828;
  uStack_7f8 = (undefined8 *****)((ulonglong)uStack_7f8 & 0xffffffff);
  if ((_DAT_180550a10 + 0x4d54ee85da812030U < 2) ||
     (*(code **)(_DAT_180550a08 + 0x30) == (code *)&UNK_18012b050)) {
    bVar6 = 1;
    bVar8 = (byte)auStack_5b8[0];
  }
  else {
    bVar6 = (**(code **)(_DAT_180550a08 + 0x30))(&DAT_180550a08,1);
    bVar8 = (byte)auStack_5b8[0];
  }
  uVar23 = auStack_5b8[0];
  alStack_7e8[0] = (ulonglong)bVar6 + 2;
  uStack_7f8 = (undefined8 *****)CONCAT44(uStack_7f8._4_4_,1);
  puStack_7f0 = &DAT_180550a08;
  cVar7 = FUN_180120ec0(&uStack_5c8,&uStack_7f8);
  if (cVar7 == '\0') {
    if (1 < _DAT_1805462b0 + 0x4d54ee85da812030U) {
      (**(code **)(_DAT_1805462a8 + 0x30))(&DAT_1805462a8,2);
      bVar8 = (byte)auStack_5b8[0];
      uVar23 = auStack_5b8[0];
    }
    if ((uVar23 != 1) && ((int)uStack_5c8 == 2)) {
      if (uVar23 == 0) {
        puVar25 = &DAT_180546200;
      }
      else {
        puVar25 = (undefined *)0x180546238;
        if (uVar23 != 1) {
          puVar25 = uStack_5c0;
        }
      }
      if (_DAT_1805462b0 == 0) {
        bVar26 = puVar25 == &DAT_1805462a8;
      }
      else {
        bVar26 = *(longlong *)(puVar25 + 8) == _DAT_1805462b0;
      }
      if (bVar26) goto LAB_18014c906;
    }
    if (1 < _DAT_180546320 + 0x4d54ee85da812030U) {
      (**(code **)(_DAT_180546318 + 0x30))(&DAT_180546318,1);
      bVar8 = (byte)auStack_5b8[0];
      uVar23 = auStack_5b8[0];
    }
    if ((uVar23 != 1) && ((int)uStack_5c8 == 1)) {
      if (uVar23 == 0) {
        puVar25 = &DAT_180546200;
      }
      else {
        puVar25 = (undefined *)0x180546238;
        if (uVar23 != 1) {
          puVar25 = uStack_5c0;
        }
      }
      if (_DAT_180546320 == 0) {
        bVar26 = puVar25 == &DAT_180546318;
      }
      else {
        bVar26 = *(longlong *)(puVar25 + 8) == _DAT_180546320;
      }
      if (bVar26) goto LAB_18014c906;
    }
    if (((bVar8 & 1) != 0) && ((uVar23 != 1 || ((int)uStack_5c8 != 0)))) {
      FUN_18011f3c0(acStack_610 + 8,&uStack_5c8);
      FUN_1803bf3a8(acStack_610 + 8,&UNK_180544340);
      pcVar5 = (code *)swi(3);
      (*pcVar5)();
      return;
    }
    auStack_510[1] = 0;
    auStack_510[2] = 0;
    auStack_510[3] = 0;
    auStack_510[4] = 0;
    auStack_510[5] = 0;
    auStack_510[6] = 0;
    auStack_510[7] = 0;
    puStack_4d0 = (undefined *)0x0;
    lStack_4c8 = 0;
    lStack_4c0 = 0;
    uStack_4b8 = 0;
    auStack_4b0[0] = 0;
    auStack_4b0[1] = 0;
    auStack_4b0[2] = 0;
    auStack_4b0[3] = 0;
    FUN_18011b910(auStack_510 + 1,&uStack_3a0);
    uStack_4b8 = uStack_350;
    auStack_4b0[0] = uStack_348;
    auStack_4b0[1] = uStack_340;
    auStack_4b0[2] = uStack_338;
    auStack_4b0[3] = uStack_330;
    uStack_338 = 0;
    uStack_330 = 0xf;
    uStack_348 = uStack_348 & 0xffffffffffffff00;
    if (((lStack_4c0 == 0) || (lStack_4c0 == 1)) || (*(char *)(lStack_4c8 + 1) != '/')) {
      alStack_748[0]._0_4_ = 400;
      alStack_5a8[0] = 0;
      alStack_5a8[1] = 0;
      alStack_5a8[2] = 0;
      alStack_5a8[3] = 0;
      FUN_18010d4f0(alStack_5a8,&UNK_1803f0550,0xc);
      auStack_588[0] = 0;
      auStack_588[1] = 0;
      auStack_588[2] = 0;
      auStack_588[3] = 0;
      FUN_18010d4f0(auStack_588,&UNK_1803f1b20,10);
      uStack_7a8 = alStack_5a8;
      puStack_7a0 = auStack_588 + 4;
      FUN_18011c740(alStack_748 + 1,&uStack_7a8,auStack_808);
      alStack_748[4] = 0;
      alStack_748[5] = 0;
      alStack_748[6] = 0;
      alStack_748[7] = 0;
      FUN_18010d4f0(alStack_748 + 4,&UNK_1803f60f8,0x16);
      FUN_18013b350(aplStack_7d8[0],acStack_258 + 0x10,alStack_748,0);
      FUN_18010e0a0(alStack_748 + 4);
      FUN_180126660(alStack_748 + 1);
      FUN_1803bebb0(alStack_5a8,0x40,1,FUN_180120440);
    }
    else {
      auStack_4b0[10] = 0;
      auStack_4b0[0xb] = 0;
      auStack_4b0[0xc] = 0xf;
      auStack_4b0[9] = 0;
      auStack_4b0[0xe] = 0;
      auStack_4b0[0xf] = 0;
      auStack_4b0[0x10] = 0xf;
      auStack_4b0[0xd] = 0;
      auStack_4b0[0x11] = 0;
      auStack_4b0[0x12] = 0;
      auStack_4b0[0x13] = 0;
      auStack_4b0[0x15] = 0;
      auStack_4b0[0x16] = 0;
      auStack_4b0[0x17] = 0xf;
      auStack_4b0[0x14] = 0;
      if (uStack_350._4_4_ == 0) {
        uStack_7f8 = (undefined8 *****)auStack_510[7];
        puStack_7f0 = puStack_4d0;
      }
      else {
        FUN_1801392b0(&uStack_7f8);
      }
      alStack_798[0] = 0;
      alStack_798[1] = 0;
      alStack_798[2] = 0;
      alStack_798[3] = 0;
      FUN_18010d4f0(alStack_798,uStack_7f8,puStack_7f0);
      FUN_18010dcd0(auStack_510 + 0x15,alStack_798);
      if ((ulonglong)alStack_798[3] < 0x10) {
LAB_18014ccaf:
        if (lStack_4c0 == 0) {
          lVar13 = 0;
          lVar14 = lStack_4c8;
        }
        else {
          lVar14 = lStack_4c8 + 1;
          lVar13 = lStack_4c0 + -1;
        }
        alStack_798[0] = 0;
        alStack_798[1] = 0;
        alStack_798[2] = 0;
        alStack_798[3] = 0;
        FUN_18010d4f0(alStack_798,lVar14,lVar13);
        uVar12 = FUN_180149590(alStack_748,aplStack_7d8[1]);
        uVar12 = FUN_18013a820(&uStack_7f8,&UNK_1803f5dd8,uVar12);
        FUN_18011bb90(alStack_5a8,auStack_808[0],uVar12,alStack_798);
        FUN_18010dcd0(auStack_510 + 0x19,alStack_5a8);
        puVar22 = auStack_828;
        if (0xf < (ulonglong)alStack_5a8[3]) {
          lVar13 = alStack_5a8[0];
          if (alStack_5a8[3] + 1U < 0x1000) {
LAB_18014cd93:
            puVar18 = puVar21;
          }
          else {
            lVar13 = *(longlong *)(alStack_5a8[0] + -8);
            if (0x1f < (alStack_5a8[0] - lVar13) - 8U) {
              pcVar5 = (code *)swi(0x29);
              lVar13 = (*pcVar5)(5);
              puVar21 = auStack_820;
              goto LAB_18014cd93;
            }
          }
          *(undefined8 *)(puVar18 + -8) = 0x18014cd9b;
          func_0x0001803be378(lVar13);
          puVar22 = puVar18;
        }
        if (0xf < *(ulonglong *)(puVar22 + 0x48)) {
          lVar13 = *(longlong *)(puVar22 + 0x30);
          if (*(ulonglong *)(puVar22 + 0x48) + 1 < 0x1000) {
LAB_18014cdd6:
            lVar14 = lVar13;
          }
          else {
            lVar14 = *(longlong *)(lVar13 + -8);
            if (0x1f < (lVar13 - lVar14) - 8U) {
              pcVar5 = (code *)swi(0x29);
              lVar13 = (*pcVar5)(5);
              puVar22 = puVar22 + 8;
              goto LAB_18014cdd6;
            }
          }
          *(undefined8 *)(puVar22 + -8) = 0x18014cdde;
          func_0x0001803be378(lVar14);
        }
        *(undefined8 *)(puVar22 + 0x40) = 0;
        *(undefined8 *)(puVar22 + 0x48) = 0xf;
        puVar22[0x30] = 0;
        if (0xf < *(ulonglong *)(puVar22 + 0xf8)) {
          lVar13 = *(longlong *)(puVar22 + 0xe0);
          if (*(ulonglong *)(puVar22 + 0xf8) + 1 < 0x1000) {
LAB_18014ce31:
            lVar14 = lVar13;
          }
          else {
            lVar14 = *(longlong *)(lVar13 + -8);
            if (0x1f < (lVar13 - lVar14) - 8U) {
              pcVar5 = (code *)swi(0x29);
              lVar13 = (*pcVar5)(5);
              puVar22 = puVar22 + 8;
              goto LAB_18014ce31;
            }
          }
          *(undefined8 *)(puVar22 + -8) = 0x18014ce39;
          func_0x0001803be378(lVar14);
        }
        *(undefined8 *)(puVar22 + 0xf0) = 0;
        *(undefined8 *)(puVar22 + 0xf8) = 0xf;
        puVar22[0xe0] = 0;
        if (0xf < *(ulonglong *)(puVar22 + 0xa8)) {
          lVar13 = *(longlong *)(puVar22 + 0x90);
          if (*(ulonglong *)(puVar22 + 0xa8) + 1 < 0x1000) goto LAB_18014ce95;
          lVar14 = *(longlong *)(lVar13 + -8);
          if (0x1f < (lVar13 - lVar14) - 8U) goto LAB_18014ce8e;
          goto LAB_18014ce98;
        }
      }
      else {
        uVar23 = alStack_798[3] + 1;
        if (uVar23 < 0x1000) {
          lVar13 = alStack_798[0];
LAB_18014ccaa:
          func_0x0001803be378(lVar13,uVar23);
          goto LAB_18014ccaf;
        }
        puVar22 = auStack_828;
        if ((alStack_798[0] - *(longlong *)(alStack_798[0] + -8)) - 8U < 0x20) {
          uVar23 = alStack_798[3] + 0x28;
          lVar13 = *(longlong *)(alStack_798[0] + -8);
          goto LAB_18014ccaa;
        }
LAB_18014ce8e:
        pcVar5 = (code *)swi(0x29);
        lVar13 = (*pcVar5)(5);
        puVar22 = puVar22 + 8;
LAB_18014ce95:
        lVar14 = lVar13;
LAB_18014ce98:
        *(undefined8 *)(puVar22 + -8) = 0x18014ce9d;
        func_0x0001803be378(lVar14);
      }
      puVar18 = puVar22 + 0x378;
      if (0xf < *(ulonglong *)(puVar22 + 0x390)) {
        puVar18 = *(undefined1 **)(puVar22 + 0x378);
      }
      *(undefined8 *)(puVar22 + -8) = 0x18014cecc;
      FUN_18010f890(puVar22 + 0x418,puVar18,*(undefined8 *)(puVar22 + 0x388));
      plVar19 = *(longlong **)(puVar22 + 0x340);
      if (plVar19 != (longlong *)(puVar22 + 0x340)) {
        do {
          puVar1 = (ushort *)(plVar19 + 6);
          *(undefined8 *)(puVar22 + 0x280) = 0;
          *(undefined8 *)(puVar22 + 0x288) = 0;
          *(undefined8 *)(puVar22 + 0x290) = 0;
          *(undefined8 *)(puVar22 + 0x298) = 0;
          uVar3 = *puVar1;
          plVar17 = plVar19;
          if (puVar1 == (ushort *)0x0) {
            plVar17 = (longlong *)0x0;
          }
          *(undefined8 *)(puVar22 + -8) = 0x18014cf32;
          FUN_18010d4f0(puVar22 + 0x280,plVar17 + 7,(ulonglong)uVar3 - 2);
          plVar17 = (longlong *)0x0;
          if (puVar1 != (ushort *)0x0) {
            plVar17 = plVar19;
          }
          *(undefined8 *)(puVar22 + 0x2a0) = 0;
          *(undefined8 *)(puVar22 + 0x2a8) = 0;
          *(undefined8 *)(puVar22 + 0x2b0) = 0;
          *(undefined8 *)(puVar22 + 0x2b8) = 0;
          uVar4 = *(undefined2 *)((longlong)plVar19 + 0x32);
          uVar3 = *puVar1;
          *(undefined8 *)(puVar22 + -8) = 0x18014cf74;
          FUN_18010d4f0(puVar22 + 0x2a0,(longlong)plVar17 + (ulonglong)uVar3 + 0x38,uVar4);
          puVar16 = *(undefined8 **)(puVar22 + 0x408);
          if (puVar16 == *(undefined8 **)(puVar22 + 0x410)) {
            *(undefined8 *)(puVar22 + -8) = 0x18014d042;
            FUN_18010fae0(puVar22 + 0x400,puVar16,puVar22 + 0x280);
          }
          else {
            *puVar16 = *(undefined8 *)(puVar22 + 0x280);
            puVar16[1] = *(undefined8 *)(puVar22 + 0x288);
            puVar16[2] = *(undefined8 *)(puVar22 + 0x290);
            puVar16[3] = *(undefined8 *)(puVar22 + 0x298);
            *(undefined8 *)(puVar22 + 0x290) = 0;
            *(undefined8 *)(puVar22 + 0x298) = 0xf;
            puVar22[0x280] = 0;
            puVar16[4] = *(undefined8 *)(puVar22 + 0x2a0);
            puVar16[5] = *(undefined8 *)(puVar22 + 0x2a8);
            puVar16[6] = *(undefined8 *)(puVar22 + 0x2b0);
            puVar16[7] = *(undefined8 *)(puVar22 + 0x2b8);
            *(undefined8 *)(puVar22 + 0x2b0) = 0;
            *(undefined8 *)(puVar22 + 0x2b8) = 0xf;
            puVar22[0x2a0] = 0;
            *(longlong *)(puVar22 + 0x408) = *(longlong *)(puVar22 + 0x408) + 0x40;
          }
          *(undefined8 *)(puVar22 + -8) = 0x18014d050;
          FUN_18010e0a0(puVar22 + 0x2a0);
          *(undefined8 *)(puVar22 + -8) = 0x18014d05d;
          FUN_18010e0a0(puVar22 + 0x280);
          plVar19 = (longlong *)*plVar19;
        } while (plVar19 != (longlong *)(puVar22 + 0x340));
      }
      lVar13 = *(longlong *)(puVar22 + 0x50);
      if (*(longlong *)(lVar13 + 0x120) != 0) {
        plVar19 = *(longlong **)(lVar13 + 0x120);
        pcVar5 = *(code **)(*plVar19 + 0x10);
        *(undefined8 *)(puVar22 + -8) = 0x18014d09a;
        (*pcVar5)(plVar19,puVar22 + 0x3c0);
      }
      *(undefined8 *)(puVar22 + 0x50) = 0;
      *(undefined8 *)(puVar22 + -8) = 0x18014d0b4;
      uVar12 = FUN_18011ba70(puVar22 + 0x280,puVar22 + 0x3c0);
      *(undefined8 *)(puVar22 + -8) = 0x18014d0cc;
      uVar12 = FUN_18014e430(puVar22 + 0xe0,uVar12,puVar22 + 0x3e0);
      *(undefined8 *)(puVar22 + -8) = 0x18014d0e1;
      FUN_180152160(lVar13 + 0x220,puVar22 + 0x50,uVar12);
      *(undefined8 *)(puVar22 + -8) = 0x18014d0ee;
      FUN_18010e0a0(puVar22 + 0xe0);
      *(undefined8 *)(puVar22 + -8) = 0x18014d103;
      FUN_18011ba70(puVar22 + 0x3a0,puVar22 + 0x3e0);
      if (*(ulonglong *)(puVar22 + 0x3b8) < 0x10) {
        puVar18 = puVar22 + 0x3a0;
      }
      else {
        puVar18 = *(undefined1 **)(puVar22 + 0x3a0);
      }
      puVar24 = puVar18 + *(longlong *)(puVar22 + 0x3b0);
      for (puVar20 = puVar18; puVar20 != puVar24; puVar20 = puVar20 + 1) {
        uVar9 = *puVar20;
        *(undefined8 *)(puVar22 + -8) = 0x18014d14f;
        uVar9 = FUN_1803cc8f0(uVar9);
        *puVar18 = uVar9;
        puVar18 = puVar18 + 1;
      }
      *(undefined8 *)(puVar22 + 0x60) = 0;
      *(undefined8 *)(puVar22 + -8) = 0x18014d17f;
      FUN_18013a950(puVar22 + 0x60,lVar13 + 0x260,puVar22 + 0x3a0,0);
      bVar26 = *(longlong *)(lVar13 + 0x2b0) == 0;
      if (bVar26) {
        puVar22[0x1d0] = 0;
        puVar18 = puVar22 + 400;
      }
      else {
        plVar19 = *(longlong **)(lVar13 + 0x2b0);
        pcVar5 = *(code **)(*plVar19 + 0x10);
        *(undefined8 *)(puVar22 + -8) = 0x18014d1a8;
        (*pcVar5)(plVar19,puVar22 + 0x1d8,puVar22 + 0x3c0);
        puVar18 = puVar22 + 0x1d8;
      }
      *(undefined8 *)(puVar22 + -8) = 0x18014d1d9;
      func_0x000180146a60(puVar22 + 0x590,puVar18);
      if ((bVar26) && (puVar22[0x1d0] != '\0')) {
        *(undefined8 *)(puVar22 + -8) = 0x18014d1fb;
        FUN_180123b80(puVar22 + 400,0);
      }
      if ((!bVar26) && (puVar22[0x218] != '\0')) {
        *(undefined8 *)(puVar22 + -8) = 0x18014d219;
        FUN_180123b80(puVar22 + 0x1d8,0);
      }
      if (puVar22[0x5d0] == '\0') {
        if (*(longlong *)(puVar22 + 0x50) == *(longlong *)(lVar13 + 0x228)) {
          if (*(longlong *)(puVar22 + 0x60) == *(longlong *)(lVar13 + 0x268)) {
            *(undefined8 *)(puVar22 + 0x280) = 0;
            *(undefined8 *)(puVar22 + 0x288) = 0;
            *(undefined8 *)(puVar22 + 0x290) = 0;
            *(undefined8 *)(puVar22 + 0x298) = 0;
            *(undefined8 *)(puVar22 + 0x2a0) = 0;
            *(undefined8 *)(puVar22 + 0x2a8) = 0;
            *(undefined8 *)(puVar22 + 0x2b0) = 0;
            *(undefined8 *)(puVar22 + 0x2b8) = 0;
            *(undefined8 *)(puVar22 + 0x2c0) = 0;
            *(undefined8 *)(puVar22 + 0x2c8) = 0;
            *(undefined8 *)(puVar22 + 0x2d0) = 0;
            *(undefined8 *)(puVar22 + 0x2d8) = 0;
            *(undefined8 *)(puVar22 + 0x2e0) = 0;
            *(undefined8 *)(puVar22 + 0x2e8) = 0;
            *(undefined8 *)(puVar22 + 0x2f0) = 0;
            *(undefined8 *)(puVar22 + -8) = 0x18014d2f3;
            uVar12 = FUN_180146a00(puVar22 + 0xe0,puVar22 + 800);
            *(undefined8 *)(puVar22 + -8) = 0x18014d30b;
            FUN_18014a5f0(lVar13,puVar22 + 0x280,uVar12,*(undefined8 *)(puVar22 + 0x58));
            *(undefined8 *)(puVar22 + -8) = 0x18014d323;
            FUN_180156f30(puVar22 + 0x280,*(undefined4 *)(puVar22 + 0x2d0),0);
            *(undefined8 *)(puVar22 + -8) = 0x18014d330;
            FUN_180155860(puVar22 + 0x280);
            *(undefined8 *)(puVar22 + -8) = 0x18014d345;
            FUN_180146170(puVar22 + 0x5e0,puVar22 + 0x280);
            *(undefined8 *)(puVar22 + -8) = 0x18014d353;
            FUN_18010e0a0(puVar22 + 0x2d8);
            *(undefined8 *)(puVar22 + -8) = 0x18014d360;
            FUN_18011fa70(puVar22 + 0x280);
          }
          else {
            *(undefined8 *)(puVar22 + -8) = 0x18014d294;
            FUN_18013b350(lVar13,puVar22 + 0x5e0,*(longlong *)(puVar22 + 0x60) + 0x20,0);
          }
        }
        else {
          *(undefined8 *)(puVar22 + -8) = 0x18014d269;
          FUN_18013b350(lVar13,puVar22 + 0x5e0,*(longlong *)(puVar22 + 0x50) + 0x30,0);
        }
      }
      else {
        *(undefined8 *)(puVar22 + -8) = 0x18014d23e;
        FUN_18013b350(lVar13,puVar22 + 0x5e0,puVar22 + 0x590,0);
      }
      if (puVar22[0x5d0] != '\0') {
        *(undefined8 *)(puVar22 + -8) = 0x18014d37e;
        FUN_180123b80(puVar22 + 0x590,0);
      }
      *(undefined8 *)(puVar22 + -8) = 0x18014d3ff;
      FUN_18010e0a0(puVar22 + 0x3a0);
      *(undefined8 *)(puVar22 + -8) = 0x18014d40d;
      FUN_18010e0a0(puVar22 + 0x418);
      *(undefined8 *)(puVar22 + -8) = 0x18014d41a;
      FUN_180126660(puVar22 + 0x400);
      *(undefined8 *)(puVar22 + -8) = 0x18014d427;
      FUN_18010e0a0(puVar22 + 0x3e0);
      *(undefined8 *)(puVar22 + -8) = 0x18014d434;
      FUN_18010e0a0(puVar22 + 0x3c0);
    }
    *(undefined8 *)(puVar22 + -8) = 0x18014d584;
    FUN_18010e0a0(puVar22 + 0x378);
    *(undefined8 *)(puVar22 + -8) = 0x18014d591;
    FUN_18011fa70(puVar22 + 800);
    *(undefined8 *)(puVar22 + -8) = 0x18014d59f;
    FUN_18011ffc0(puVar22 + 0x440);
  }
  else {
LAB_18014c906:
    if (plStack_2a0 != (longlong *)0x0) {
      (**(code **)(*plStack_2a0 + 0x20))
                (plStack_2a0,
                 CONCAT71((int7)((ulonglong)alStack_2d8 >> 8),plStack_2a0 != alStack_2d8));
      plStack_2a0 = (longlong *)0x0;
    }
    if (plStack_2e0 != (longlong *)0x0) {
      (**(code **)(*plStack_2e0 + 0x20))
                (plStack_2e0,
                 CONCAT71((int7)((ulonglong)alStack_318 >> 8),plStack_2e0 != alStack_318));
      plStack_2e0 = (longlong *)0x0;
    }
    FUN_18010e0a0(&uStack_348);
    FUN_18011fa70(&uStack_3a0);
    puVar22 = auStack_828;
    if (lStack_3c0 != 0) {
      func_0x0001803be378();
      puVar22 = auStack_828;
    }
  }
  if (*(longlong *)(puVar22 + 0x5f0) == -1) {
    *(undefined4 *)(puVar22 + 0x264) = 0;
    if (_DAT_180546208 + 0x4d54ee85da812030U < 2) {
      bVar8 = 1;
      *(undefined4 *)(puVar22 + 0x260) = 0x2719;
    }
    else {
      pcVar5 = *(code **)(_DAT_180546200 + 0x30);
      *(undefined8 *)(puVar22 + -8) = 0x18014c9ca;
      bVar8 = (*pcVar5)(&DAT_180546200,0x2719);
      *(undefined4 *)(puVar22 + 0x260) = 0x2719;
    }
LAB_18014d616:
    *(undefined **)(puVar22 + 0x268) = &DAT_180546200;
    uVar27 = *(undefined4 *)(puVar22 + 0x260);
    uVar28 = *(undefined4 *)(puVar22 + 0x264);
    uVar29 = *(undefined4 *)(puVar22 + 0x268);
    uVar30 = *(undefined4 *)(puVar22 + 0x26c);
    *(ulonglong *)(puVar22 + 0x270) = (ulonglong)bVar8 + 2;
  }
  else {
    *(undefined8 *)(puVar22 + -8) = 0x18014d5be;
    iVar10 = shutdown(*(longlong *)(puVar22 + 0x5f0),2);
    if (iVar10 != 0) {
      *(undefined8 *)(puVar22 + -8) = 0x18014d5d5;
      iVar10 = WSAGetLastError();
      *(undefined4 *)(puVar22 + 0x264) = 0;
      if (_DAT_180546208 + 0x4d54ee85da812030U < 2) {
        bVar8 = iVar10 != 0;
      }
      else {
        pcVar5 = *(code **)(_DAT_180546200 + 0x30);
        *(undefined8 *)(puVar22 + -8) = 0x18014d608;
        bVar8 = (*pcVar5)(&DAT_180546200,iVar10);
      }
      *(int *)(puVar22 + 0x260) = iVar10;
      goto LAB_18014d616;
    }
    uVar27 = 0;
    uVar28 = 0;
    uVar29 = 0;
    uVar30 = 0;
    *(undefined8 *)(puVar22 + 0x270) = 0;
  }
  *(undefined4 *)(puVar22 + 0x260) = uVar27;
  *(undefined4 *)(puVar22 + 0x264) = uVar28;
  *(undefined4 *)(puVar22 + 0x268) = uVar29;
  *(undefined4 *)(puVar22 + 0x26c) = uVar30;
  if (*(longlong *)(puVar22 + 0x5f0) != -1) {
    lVar14 = 0;
    LOCK();
    lVar13 = *(longlong *)(*(longlong *)(puVar22 + 0x5e8) + 0x40);
    if (lVar13 == 0) {
      *(longlong *)(*(longlong *)(puVar22 + 0x5e8) + 0x40) = 0;
    }
    else {
      lVar14 = lVar13;
    }
    UNLOCK();
    if (lVar13 != 0) {
      *(undefined8 *)(puVar22 + -8) = 0x18014d675;
      FUN_180128f30(lVar14,*(undefined8 *)(puVar22 + 0x5f0),puVar22 + 0x610,1);
    }
    *(undefined8 *)(puVar22 + -8) = 0x18014d695;
    FUN_1801273c0(*(undefined8 *)(puVar22 + 0x5f0),puVar22 + 0x5f8,0,puVar22 + 0x260);
  }
  *(undefined8 *)(puVar22 + 0x5f0) = 0xffffffffffffffff;
  puVar22[0x5f8] = 0;
  *(undefined8 *)(puVar22 + 0x600) = 0;
  plVar19 = *(longlong **)(puVar22 + 0x608);
  *(undefined8 *)(puVar22 + 0x608) = 0;
  if (plVar19 != (longlong *)0x0) {
    LOCK();
    plVar17 = plVar19 + 1;
    lVar13 = *plVar17;
    *(int *)plVar17 = (int)*plVar17 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      pcVar5 = *(code **)*plVar19;
      *(undefined8 *)(puVar22 + -8) = 0x18014d6dd;
      (*pcVar5)(plVar19);
      LOCK();
      piVar2 = (int *)((longlong)plVar19 + 0xc);
      iVar10 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        pcVar5 = *(code **)(*plVar19 + 8);
        *(undefined8 *)(puVar22 + -8) = 0x18014d6f2;
        (*pcVar5)(plVar19);
      }
    }
  }
  lVar13 = *(longlong *)(puVar22 + 0x160);
  if (lVar13 != 0) {
    if ((ulonglong)(*(longlong *)(puVar22 + 0x180) - lVar13) < 0x1000) {
LAB_18014d732:
      lVar14 = lVar13;
    }
    else {
      lVar14 = *(longlong *)(lVar13 + -8);
      if (0x1f < (lVar13 - lVar14) - 8U) {
        pcVar5 = (code *)swi(0x29);
        lVar13 = (*pcVar5)(5);
        puVar22 = puVar22 + 8;
        goto LAB_18014d732;
      }
    }
    *(undefined8 *)(puVar22 + -8) = 0x18014d73a;
    func_0x0001803be378(lVar14);
  }
  *(undefined8 *)(puVar22 + -8) = 0x18014d748;
  FUN_1801209e0(puVar22 + 0x688);
  *(undefined8 *)(puVar22 + -8) = 0x18014d755;
  FUN_18011fe20(puVar22 + 0x5e8);
  if (0xf < *(ulonglong *)(puVar22 + 0x318)) {
    lVar13 = *(longlong *)(puVar22 + 0x300);
    if (*(ulonglong *)(puVar22 + 0x318) + 1 < 0x1000) {
LAB_18014d796:
      lVar14 = lVar13;
    }
    else {
      lVar14 = *(longlong *)(lVar13 + -8);
      if (0x1f < (lVar13 - lVar14) - 8U) {
        pcVar5 = (code *)swi(0x29);
        lVar13 = (*pcVar5)(5);
        puVar22 = puVar22 + 8;
        goto LAB_18014d796;
      }
    }
    *(undefined8 *)(puVar22 + -8) = 0x18014d79e;
    func_0x0001803be378(lVar14);
  }
  *(undefined8 *)(puVar22 + 0x310) = 0;
  *(undefined8 *)(puVar22 + 0x318) = 0xf;
  puVar22[0x300] = 0;
  lVar13 = *(longlong *)(puVar22 + 0xc0);
  if (lVar13 != 0) {
    *(undefined8 *)(puVar22 + -8) = 0x18014d7cf;
    puVar16 = (undefined8 *)func_0x000180158a90(lVar13);
    if (puVar16 != (undefined8 *)0x0) {
      pcVar5 = *(code **)*puVar16;
      *(undefined8 *)(puVar22 + -8) = 0x18014d7e2;
      (*pcVar5)(puVar16,1);
      *(undefined8 *)(puVar22 + -8) = 0x18014d7ec;
      func_0x000180159490(lVar13,0);
    }
    *(undefined8 *)(puVar22 + -8) = 0x18014d7f6;
    lVar14 = FUN_180158aa0(lVar13,0);
    if (lVar14 != 0) {
      *(undefined8 *)(puVar22 + -8) = 0x18014d805;
      puVar16 = (undefined8 *)FUN_180158aa0(lVar13,0);
      if (puVar16 != (undefined8 *)0x0) {
        pcVar5 = *(code **)*puVar16;
        *(undefined8 *)(puVar22 + -8) = 0x18014d818;
        (*pcVar5)(puVar16,1);
      }
      *(undefined8 *)(puVar22 + -8) = 0x18014d825;
      FUN_1801594d0(lVar13,0,0);
    }
    *(undefined8 *)(puVar22 + -8) = 0x18014d82d;
    FUN_180158500(lVar13);
  }
  plVar19 = *(longlong **)(puVar22 + 0xd0);
  if (plVar19 != (longlong *)0x0) {
    LOCK();
    plVar17 = plVar19 + 1;
    lVar13 = *plVar17;
    *(int *)plVar17 = (int)*plVar17 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      pcVar5 = *(code **)*plVar19;
      *(undefined8 *)(puVar22 + -8) = 0x18014d84e;
      (*pcVar5)(plVar19);
      LOCK();
      piVar2 = (int *)((longlong)plVar19 + 0xc);
      iVar10 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        pcVar5 = *(code **)(*plVar19 + 8);
        *(undefined8 *)(puVar22 + -8) = 0x18014d861;
        (*pcVar5)(plVar19);
      }
    }
  }
  *(undefined8 *)(puVar22 + -8) = 0x18014d86c;
  FUN_18011fe20(*(undefined8 *)(puVar22 + 0x68));
  *(undefined8 *)(puVar22 + -8) = 0x18014d877;
  FUN_18010e0a0(*(undefined8 *)(puVar22 + 0x58));
  lVar13 = **(longlong **)(puVar22 + 0x70);
  if (lVar13 == 0) goto LAB_18014d8bb;
  if ((ulonglong)((*(longlong **)(puVar22 + 0x70))[4] - lVar13) < 0x1000) {
LAB_18014d8b3:
    lVar14 = lVar13;
  }
  else {
    lVar14 = *(longlong *)(lVar13 + -8);
    if (0x1f < (lVar13 - lVar14) - 8U) {
      pcVar5 = (code *)swi(0x29);
      lVar13 = (*pcVar5)(5);
      puVar22 = puVar22 + 8;
      goto LAB_18014d8b3;
    }
  }
  *(undefined8 *)(puVar22 + -8) = 0x18014d8bb;
  func_0x0001803be378(lVar14);
LAB_18014d8bb:
  *(undefined8 *)(puVar22 + -8) = 0x18014d8cb;
  FUN_1803be810(*(ulonglong *)(puVar22 + 0x7e8) ^ (ulonglong)puVar22);
  return;
}


