
//==== 180001000 mtx size=82

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void mtx(void)

{
  undefined8 *in_stack_00000028;
  undefined1 auStack_48 [32];
  undefined8 *local_28;
  undefined8 local_18;
  ulonglong local_10;
  
                    /* 0x1000  1  mtx */
  local_10 = DAT_180004008 ^ (ulonglong)auStack_48;
  local_28 = &local_18;
  local_18 = 0;
  FUN_1800012c0();
  if (in_stack_00000028 != (undefined8 *)0x0) {
    *in_stack_00000028 = local_18;
  }
  return;
}



//==== 180001060 FUN_180001060 size=531

undefined8 FUN_180001060(void)

{
  ushort uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  longlong lVar5;
  uint uVar6;
  longlong lVar7;
  ushort *puVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  longlong lVar12;
  uint uVar13;
  uint uVar14;
  longlong *plVar15;
  uint uVar16;
  ushort *puVar17;
  uint uVar18;
  
  if (DAT_180004660 != 0) {
    return 1;
  }
  lVar12 = 0;
  plVar15 = *(longlong **)(*(longlong *)((longlong)ProcessEnvironmentBlock + 0x18) + 0x10);
  lVar5 = plVar15[6];
  if (plVar15[6] != 0) {
    do {
      lVar7 = lVar5;
      uVar18 = *(uint *)((longlong)*(int *)(lVar7 + 0x3c) + 0x88 + lVar7);
      if (uVar18 != 0) {
        lVar12 = lVar7 + (ulonglong)uVar18;
        uVar9 = (ulonglong)*(uint *)(lVar7 + 0xc + (ulonglong)uVar18);
        if (((*(uint *)(uVar9 + lVar7) | 0x20202020) == 0x6c64746e) &&
           ((*(uint *)(uVar9 + 4 + lVar7) | 0x20202020) == 0x6c642e6c)) break;
      }
      plVar15 = (longlong *)*plVar15;
      lVar5 = plVar15[6];
    } while (plVar15[6] != 0);
    if (lVar12 != 0) {
      uVar9 = (ulonglong)*(uint *)(lVar12 + 0x18);
      uVar18 = *(uint *)(lVar12 + 0x24);
      uVar6 = *(uint *)(lVar12 + 0x20);
      uVar2 = *(uint *)(lVar12 + 0x1c);
      uVar11 = 0;
      do {
        uVar13 = (int)uVar9 - 1;
        uVar9 = (ulonglong)uVar13;
        puVar17 = (ushort *)((ulonglong)*(uint *)((ulonglong)uVar6 + lVar7 + uVar9 * 4) + lVar7);
        if (*puVar17 == 0x775a) {
          uVar16 = 0;
          uVar14 = 0x914e19c4;
          puVar8 = puVar17;
          do {
            uVar1 = *puVar8;
            uVar16 = uVar16 + 1;
            puVar8 = (ushort *)((ulonglong)uVar16 + (longlong)puVar17);
            uVar14 = uVar14 ^ (uVar14 >> 8 | uVar14 << 0x18) + (uint)uVar1;
          } while ((char)*puVar8 != '\0');
          uVar10 = (ulonglong)uVar11;
          uVar11 = uVar11 + 1;
          (&DAT_180004668)[uVar10 * 4] = uVar14;
          *(undefined4 *)(&DAT_18000466c + uVar10 * 0x10) =
               *(undefined4 *)
                ((ulonglong)uVar2 + lVar7 +
                (ulonglong)*(ushort *)((ulonglong)uVar18 + lVar7 + uVar9 * 2) * 4);
          *(undefined8 *)(&DAT_180004670 + uVar10 * 0x10) = 0;
          if (uVar11 == 600) break;
        }
      } while (uVar13 != 0);
      uVar18 = 0;
      DAT_180004660 = uVar11;
      if (uVar11 == 1) {
        return 1;
      }
      do {
        uVar6 = 0;
        if (uVar11 - uVar18 != 1) {
          do {
            uVar2 = uVar6 + 1;
            uVar10 = (ulonglong)uVar2;
            uVar9 = (ulonglong)uVar6;
            uVar6 = *(uint *)(&DAT_18000466c + uVar9 * 0x10);
            uVar13 = *(uint *)(&DAT_18000466c + uVar10 * 0x10);
            if (uVar13 < uVar6) {
              uVar3 = (&DAT_180004668)[uVar9 * 4];
              uVar4 = *(undefined8 *)(&DAT_180004670 + uVar9 * 0x10);
              (&DAT_180004668)[uVar9 * 4] = (&DAT_180004668)[uVar10 * 4];
              *(undefined8 *)(&DAT_180004670 + uVar9 * 0x10) =
                   *(undefined8 *)(&DAT_180004670 + uVar10 * 0x10);
              *(uint *)(&DAT_18000466c + uVar9 * 0x10) = uVar13;
              (&DAT_180004668)[uVar10 * 4] = uVar3;
              *(uint *)(&DAT_18000466c + uVar10 * 0x10) = uVar6;
              *(undefined8 *)(&DAT_180004670 + uVar10 * 0x10) = uVar4;
              uVar11 = DAT_180004660;
            }
            uVar6 = uVar2;
          } while (uVar2 < (uVar11 - uVar18) - 1);
        }
        uVar18 = uVar18 + 1;
      } while (uVar18 < uVar11 - 1);
      return 1;
    }
  }
  return 0;
}



//==== 180001280 FUN_180001280 size=64

ulonglong FUN_180001280(int param_1)

{
  uint uVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  
  uVar2 = FUN_180001060();
  if (((int)uVar2 != 0) && (uVar3 = 0, DAT_180004660 != 0)) {
    do {
      if (param_1 == (&DAT_180004668)[uVar3 * 4]) {
        return uVar3;
      }
      uVar1 = (int)uVar3 + 1;
      uVar3 = (ulonglong)uVar1;
    } while (uVar1 < DAT_180004660);
  }
  return 0xffffffff;
}



//==== 1800012c0 FUN_1800012c0 size=64

void FUN_1800012c0(void)

{
  FUN_180001280(0x1d8ef0e9);
  syscall();
  return;
}



//==== 180001310 __security_check_cookie size=30

/* WARNING: This is an inlined function */

void __cdecl __security_check_cookie(uintptr_t _StackCookie)

{
  if ((_StackCookie == DAT_180004008) && ((short)(_StackCookie >> 0x30) == 0)) {
    return;
  }
  FUN_1800016c4();
  return;
}



//==== 180001330 FUN_180001330 size=80

ulonglong FUN_180001330(undefined8 param_1,int param_2,longlong param_3)

{
  byte bVar1;
  ulonglong uVar2;
  undefined7 extraout_var;
  
  if (param_2 == 0) {
    bVar1 = FUN_180001498(CONCAT71((int7)((ulonglong)param_1 >> 8),param_3 != 0));
    return CONCAT71(extraout_var,bVar1);
  }
  if (param_2 == 1) {
    uVar2 = FUN_180001380(param_1,param_3);
    return uVar2;
  }
  if (param_2 == 2) {
    bVar1 = FUN_1800019ac();
  }
  else {
    if (param_2 != 3) {
      return 1;
    }
    bVar1 = FUN_1800019d4();
  }
  return (ulonglong)bVar1;
}



//==== 180001380 FUN_180001380 size=276

undefined8 FUN_180001380(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong *plVar7;
  ulonglong uVar8;
  
  lVar4 = __scrt_initialize_crt(0);
  if ((char)lVar4 != '\0') {
    uVar5 = __scrt_acquire_startup_lock();
    bVar1 = true;
    if (DAT_1800045e0 != 0) {
                    /* WARNING: Subroutine does not return */
      FUN_180001c60(7);
    }
    DAT_1800045e0 = 1;
    bVar2 = FUN_180001994();
    if (bVar2) {
      FUN_180001dac();
      FUN_1800018dc();
      FUN_180001908();
      iVar3 = _initterm_e(&DAT_180003120,&DAT_180003128);
      if ((iVar3 == 0) && (uVar6 = __scrt_dllmain_after_initialize_c(), (char)uVar6 != '\0')) {
        _initterm(&DAT_180003110,&DAT_180003118);
        DAT_1800045e0 = 2;
        bVar1 = false;
      }
    }
    __scrt_release_startup_lock((char)uVar5);
    if (!bVar1) {
      plVar7 = (longlong *)FUN_180001c50();
      if ((*plVar7 != 0) &&
         (uVar8 = __scrt_is_nonwritable_in_current_image((longlong)plVar7), (char)uVar8 != '\0')) {
        (*(code *)PTR__guard_dispatch_icall_1800030f8)(param_1,2,param_2);
      }
      DAT_180004040 = DAT_180004040 + 1;
      return 1;
    }
  }
  return 0;
}



//==== 180001498 FUN_180001498 size=129

byte FUN_180001498(undefined8 param_1)

{
  undefined1 uVar1;
  char cVar2;
  undefined8 uVar3;
  undefined7 uVar4;
  byte bVar5;
  
  uVar1 = (undefined1)param_1;
  if (DAT_180004040 < 1) {
    bVar5 = 0;
  }
  else {
    DAT_180004040 = DAT_180004040 + -1;
    uVar3 = __scrt_acquire_startup_lock();
    if (DAT_1800045e0 != 2) {
                    /* WARNING: Subroutine does not return */
      FUN_180001c60(7);
    }
    __scrt_dllmain_uninitialize_c();
    FUN_1800018ec();
    FUN_180001de8();
    DAT_1800045e0 = 0;
    uVar4 = (undefined7)((ulonglong)param_1 >> 8);
    __scrt_release_startup_lock((char)uVar3);
    cVar2 = __scrt_uninitialize_crt(CONCAT71(uVar4,uVar1),'\0');
    bVar5 = -(cVar2 != '\0') & 1;
    FUN_180001a7c();
  }
  return bVar5;
}



//==== 18000151c dllmain_dispatch size=299

/* Library Function - Single Match
    int __cdecl dllmain_dispatch(struct HINSTANCE__ * __ptr64 const,unsigned long,void * __ptr64
   const)
   
   Library: Visual Studio 2019 Release */

int __cdecl dllmain_dispatch(HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  HINSTANCE__ *pHVar3;
  int iVar4;
  
  if ((param_2 == 0) && (DAT_180004040 < 1)) {
    iVar4 = 0;
  }
  else {
    if (param_2 - 1 < 2) {
      if ((DAT_180003150 != 0) &&
         (iVar4 = (*(code *)PTR__guard_dispatch_icall_1800030f8)(), iVar4 == 0)) {
        return 0;
      }
      uVar1 = FUN_180001330(param_1,param_2,(longlong)param_3);
      if ((int)uVar1 == 0) {
        return 0;
      }
    }
    uVar2 = DllMain(param_1,param_2);
    iVar4 = (int)uVar2;
    if ((param_2 == 1) && (iVar4 == 0)) {
      pHVar3 = param_1;
      DllMain(param_1,0);
      FUN_180001498(CONCAT71((int7)((ulonglong)pHVar3 >> 8),param_3 != (void *)0x0));
      if (DAT_180003150 != 0) {
        (*(code *)PTR__guard_dispatch_icall_1800030f8)(param_1,0,param_3);
      }
    }
    if ((param_2 == 0) || (param_2 == 3)) {
      uVar1 = FUN_180001330(param_1,param_2,(longlong)param_3);
      iVar4 = 0;
      if ((int)uVar1 != 0) {
        if (DAT_180003150 == 0) {
          iVar4 = 1;
        }
        else {
          iVar4 = (*(code *)PTR__guard_dispatch_icall_1800030f8)(param_1,param_2,param_3);
        }
      }
    }
  }
  return iVar4;
}



//==== 180001650 entry size=61

void entry(HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  if (param_2 == 1) {
    __security_init_cookie();
  }
  dllmain_dispatch(param_1,param_2,param_3);
  return;
}



//==== 180001690 __raise_securityfailure size=52

/* Library Function - Single Match
    __raise_securityfailure
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __raise_securityfailure(_EXCEPTION_POINTERS *param_1)

{
  HANDLE pvVar1;
  
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  UnhandledExceptionFilter(param_1);
  pvVar1 = GetCurrentProcess();
                    /* WARNING: Could not recover jumptable at 0x0001800016bd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  TerminateProcess(pvVar1,0xc0000409);
  return;
}



//==== 1800016c4 FUN_1800016c4 size=210

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1800016c4(void)

{
  code *pcVar1;
  BOOL BVar2;
  undefined1 *puVar3;
  undefined1 auStack_38 [8];
  undefined1 auStack_30 [48];
  
  BVar2 = IsProcessorFeaturePresent(0x17);
  puVar3 = auStack_38;
  if (BVar2 != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(2);
    puVar3 = auStack_30;
  }
  *(undefined8 *)(puVar3 + -8) = 0x1800016ef;
  capture_previous_context((PCONTEXT)&DAT_1800040f0);
  _DAT_180004060 = *(undefined8 *)(puVar3 + 0x38);
  _DAT_180004188 = puVar3 + 0x40;
  _DAT_180004170 = *(undefined8 *)(puVar3 + 0x40);
  _DAT_180004050 = 0xc0000409;
  _DAT_180004054 = 1;
  _DAT_180004068 = 1;
  DAT_180004070 = 2;
  *(undefined8 *)(puVar3 + 0x20) = DAT_180004008;
  *(undefined8 *)(puVar3 + 0x28) = DAT_180004000;
  *(undefined8 *)(puVar3 + -8) = 0x180001791;
  DAT_1800041e8 = _DAT_180004060;
  __raise_securityfailure((_EXCEPTION_POINTERS *)&PTR_DAT_180003158);
  return;
}



//==== 180001798 capture_previous_context size=113

/* Library Function - Single Match
    capture_previous_context
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void capture_previous_context(PCONTEXT param_1)

{
  DWORD64 ControlPc;
  PRUNTIME_FUNCTION FunctionEntry;
  int iVar1;
  DWORD64 local_res8;
  ulonglong local_res10;
  PVOID local_res18 [2];
  
  RtlCaptureContext();
  ControlPc = param_1->Rip;
  iVar1 = 0;
  do {
    FunctionEntry = RtlLookupFunctionEntry(ControlPc,&local_res8,(PUNWIND_HISTORY_TABLE)0x0);
    if (FunctionEntry == (PRUNTIME_FUNCTION)0x0) {
      return;
    }
    RtlVirtualUnwind(0,local_res8,ControlPc,FunctionEntry,param_1,local_res18,&local_res10,
                     (PKNONVOLATILE_CONTEXT_POINTERS)0x0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  return;
}



//==== 18000180c __security_init_cookie size=172

/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl __security_init_cookie(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  _FILETIME local_res10;
  LARGE_INTEGER local_res18;
  
  if (DAT_180004008 == 0x2b992ddfa232) {
    local_res10.dwLowDateTime = 0;
    local_res10.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res10);
    local_res8 = local_res10;
    DVar1 = GetCurrentThreadId();
    local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res18);
    DAT_180004008 =
         ((ulonglong)local_res18.s.LowPart << 0x20 ^
          CONCAT44(local_res18.s.HighPart,local_res18.s.LowPart) ^ (ulonglong)local_res8 ^
         (ulonglong)&local_res8) & 0xffffffffffff;
    if (DAT_180004008 == 0x2b992ddfa232) {
      DAT_180004008 = 0x2b992ddfa233;
    }
  }
  DAT_180004000 = ~DAT_180004008;
  return;
}



//==== 1800018b8 DllMain size=35

/* Library Function - Single Match
    DllMain
   
   Library: Visual Studio 2019 Release */

undefined8 DllMain(HMODULE param_1,int param_2)

{
  if ((param_2 == 1) && (DAT_180003150 == 0)) {
    DisableThreadLibraryCalls(param_1);
  }
  return 1;
}



//==== 1800018dc FUN_1800018dc size=14

void FUN_1800018dc(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001800018e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1800045c0);
  return;
}



//==== 1800018ec FUN_1800018ec size=12

void FUN_1800018ec(void)

{
  __std_type_info_destroy_list(&DAT_1800045c0);
  return;
}



//==== 1800018f8 FUN_1800018f8 size=8

undefined * FUN_1800018f8(void)

{
  return &DAT_1800045d0;
}



//==== 180001900 FUN_180001900 size=8

undefined * FUN_180001900(void)

{
  return &DAT_1800045d8;
}



//==== 180001908 FUN_180001908 size=27

void FUN_180001908(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1800018f8();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_180001900();
  *puVar1 = *puVar1 | 2;
  return;
}



//==== 180001924 __scrt_acquire_startup_lock size=57

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

ulonglong __scrt_acquire_startup_lock(void)

{
  bool bVar1;
  undefined7 extraout_var;
  ulonglong uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  uVar2 = CONCAT71(extraout_var,bVar1);
  if ((int)uVar2 == 0) {
LAB_180001952:
    uVar2 = uVar2 & 0xffffffffffffff00;
  }
  else {
    do {
      uVar2 = 0;
      LOCK();
      bVar1 = DAT_1800045e8 == 0;
      if (bVar1) {
        DAT_1800045e8 = *(ulonglong *)((longlong)Self + 8);
      }
      else {
        uVar2 = DAT_1800045e8;
      }
      UNLOCK();
      if (bVar1) goto LAB_180001952;
    } while (*(ulonglong *)((longlong)Self + 8) != uVar2);
    uVar2 = CONCAT71((int7)(uVar2 >> 8),1);
  }
  return uVar2;
}



//==== 180001960 __scrt_dllmain_after_initialize_c size=52

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Library: Visual Studio 2019 Release */

undefined8 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  ulonglong uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar3 = FUN_180001fcc();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = __isa_available_init();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



//==== 180001994 FUN_180001994 size=21

bool FUN_180001994(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_180001adc(0);
  return (char)uVar1 != '\0';
}



//==== 1800019ac FUN_1800019ac size=40

undefined1 FUN_1800019ac(void)

{
  char cVar1;
  
  cVar1 = FUN_180002024();
  if (cVar1 != '\0') {
    cVar1 = FUN_180002024();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_180002024();
  }
  return 0;
}



//==== 1800019d4 FUN_1800019d4 size=21

undefined1 FUN_1800019d4(void)

{
  FUN_180002024();
  FUN_180002024();
  return 1;
}



//==== 1800019ec __scrt_dllmain_exception_filter size=96

/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_exception_filter
               (undefined8 param_1,int param_2,undefined8 param_3,undefined *param_4,
               undefined4 param_5,undefined8 param_6)

{
  bool bVar1;
  undefined7 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (((int)CONCAT71(extraout_var,bVar1) == 0) && (param_2 == 1)) {
    (*(code *)PTR__guard_dispatch_icall_1800030f8)(param_1,0,param_3);
  }
  _seh_filter_dll(param_5,param_6);
  return;
}



//==== 180001a4c __scrt_dllmain_uninitialize_c size=48

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    _execute_onexit_table(&DAT_1800045f8);
    return;
  }
  uVar2 = FUN_180002028();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}



//==== 180001a7c FUN_180001a7c size=20

void FUN_180001a7c(void)

{
  FUN_180002024();
  FUN_180002024();
  return;
}



//==== 180001a90 __scrt_initialize_crt size=73

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Library: Visual Studio 2019 Release */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1800045f0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_180002024();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_180002024();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_180002024();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}



//==== 180001adc FUN_180001adc size=138

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_180001adc(uint param_1)

{
  bool bVar1;
  ulonglong in_RAX;
  undefined7 extraout_var;
  
  if (DAT_1800045f1 == '\0') {
    if (1 < param_1) {
                    /* WARNING: Subroutine does not return */
      FUN_180001c60(5);
    }
    bVar1 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar1) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      _DAT_1800045f8 = _DAT_180003170;
      uRam0000000180004600 = _UNK_180003178;
      _DAT_180004608 = 0xffffffffffffffff;
      _DAT_180004610 = _DAT_180003170;
      uRam0000000180004618 = _UNK_180003178;
      _DAT_180004620 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1800045f8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_180004610), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1800045f1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}



//==== 180001b68 __scrt_is_nonwritable_in_current_image size=150

/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Library: Visual Studio 2019 Release */

ulonglong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  longlong lVar3;
  longlong lVar4;
  
  uVar1 = 0x5a4d;
  if (((IMAGE_DOS_HEADER_180000000.e_magic == (char  [2])0x5a4d) &&
      (lVar3 = (longlong)(int)IMAGE_DOS_HEADER_180000000.e_lfanew,
      *(int *)(lVar3 + 0x180000000) == 0x4550)) &&
     (uVar1 = 0x20b, *(short *)((longlong)IMAGE_DOS_HEADER_180000000.e_res_4_ + lVar3 + -4) == 0x20b
     )) {
    lVar4 = lVar3 + 0x180000018 +
            (ulonglong)*(ushort *)((longlong)IMAGE_DOS_HEADER_180000000.e_res_4_ + lVar3 + -8);
    uVar1 = (ulonglong)*(ushort *)(IMAGE_DOS_HEADER_180000000.e_magic + lVar3 + 6);
    lVar3 = lVar4 + uVar1 * 0x28;
    for (; lVar4 != lVar3; lVar4 = lVar4 + 0x28) {
      if (((ulonglong)*(uint *)(lVar4 + 0xc) <= param_1 - 0x180000000U) &&
         (uVar1 = (ulonglong)(*(int *)(lVar4 + 8) + *(uint *)(lVar4 + 0xc)),
         param_1 - 0x180000000U < uVar1)) goto LAB_180001bde;
    }
    lVar4 = 0;
LAB_180001bde:
    if (lVar4 == 0) {
      uVar1 = uVar1 & 0xffffffffffffff00;
    }
    else {
      uVar2 = (uint7)(uVar1 >> 8);
      if (*(int *)(lVar4 + 0x24) < 0) {
        uVar1 = (ulonglong)uVar2 << 8;
      }
      else {
        uVar1 = CONCAT71(uVar2,1);
      }
    }
  }
  else {
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  return uVar1;
}



//==== 180001c00 __scrt_release_startup_lock size=36

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_1800045e8 = 0;
    UNLOCK();
  }
  return;
}



//==== 180001c24 __scrt_uninitialize_crt size=41

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1800045f0 == '\0') || (param_2 == '\0')) {
    FUN_180002024();
    FUN_180002024();
  }
  return 1;
}



//==== 180001c50 FUN_180001c50 size=8

undefined * FUN_180001c50(void)

{
  return &DAT_180004640;
}



//==== 180001c58 FUN_180001c58 size=8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180001c58(void)

{
  _DAT_180004628 = 0;
  return;
}



//==== 180001c60 FUN_180001c60 size=331

void FUN_180001c60(undefined4 param_1)

{
  code *pcVar1;
  BOOL BVar2;
  LONG LVar3;
  PRUNTIME_FUNCTION FunctionEntry;
  undefined1 *puVar4;
  undefined8 unaff_retaddr;
  undefined8 local_res10;
  undefined1 local_res18 [8];
  undefined1 local_res20 [8];
  undefined1 auStack_5c8 [8];
  undefined1 auStack_5c0 [232];
  undefined1 local_4d8 [152];
  undefined1 *local_440;
  DWORD64 local_3e0;
  
  BVar2 = IsProcessorFeaturePresent(0x17);
  puVar4 = auStack_5c8;
  if (BVar2 != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(param_1);
    puVar4 = auStack_5c0;
  }
  *(undefined8 *)(puVar4 + -8) = 0x180001c94;
  FUN_180001c58();
  *(undefined8 *)(puVar4 + -8) = 0x180001ca5;
  memset(local_4d8,0,0x4d0);
  *(undefined8 *)(puVar4 + -8) = 0x180001caf;
  RtlCaptureContext(local_4d8);
  *(undefined8 *)(puVar4 + -8) = 0x180001cc9;
  FunctionEntry = RtlLookupFunctionEntry(local_3e0,&local_res10,(PUNWIND_HISTORY_TABLE)0x0);
  if (FunctionEntry != (PRUNTIME_FUNCTION)0x0) {
    *(undefined8 *)(puVar4 + 0x38) = 0;
    *(undefined1 **)(puVar4 + 0x30) = local_res18;
    *(undefined1 **)(puVar4 + 0x28) = local_res20;
    *(undefined1 **)(puVar4 + 0x20) = local_4d8;
    *(undefined8 *)(puVar4 + -8) = 0x180001d0a;
    RtlVirtualUnwind(0,local_res10,local_3e0,FunctionEntry,*(PCONTEXT *)(puVar4 + 0x20),
                     *(PVOID **)(puVar4 + 0x28),*(PDWORD64 *)(puVar4 + 0x30),
                     *(PKNONVOLATILE_CONTEXT_POINTERS *)(puVar4 + 0x38));
  }
  local_440 = local_res18 + -0x10;
  *(undefined8 *)(puVar4 + -8) = 0x180001d3c;
  memset(puVar4 + 0x50,0,0x98);
  *(undefined8 *)(puVar4 + 0x60) = unaff_retaddr;
  *(undefined4 *)(puVar4 + 0x50) = 0x40000015;
  *(undefined4 *)(puVar4 + 0x54) = 1;
  *(undefined8 *)(puVar4 + -8) = 0x180001d5e;
  BVar2 = IsDebuggerPresent();
  *(undefined1 **)(puVar4 + 0x40) = puVar4 + 0x50;
  *(undefined1 **)(puVar4 + 0x48) = local_4d8;
  *(undefined8 *)(puVar4 + -8) = 0x180001d7f;
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  *(undefined8 *)(puVar4 + -8) = 0x180001d8a;
  LVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(puVar4 + 0x40));
  if ((LVar3 == 0) && (BVar2 != 1)) {
    *(undefined8 *)(puVar4 + -8) = 0x180001d9a;
    FUN_180001c58();
  }
  return;
}



//==== 180001dac FUN_180001dac size=60

void FUN_180001dac(void)

{
  longlong *plVar1;
  
  for (plVar1 = &DAT_180003550; plVar1 < &DAT_180003550; plVar1 = plVar1 + 1) {
    if (*plVar1 != 0) {
      (*(code *)PTR__guard_dispatch_icall_1800030f8)();
    }
  }
  return;
}



//==== 180001de8 FUN_180001de8 size=60

void FUN_180001de8(void)

{
  longlong *plVar1;
  
  for (plVar1 = &DAT_180003560; plVar1 < &DAT_180003560; plVar1 = plVar1 + 1) {
    if (*plVar1 != 0) {
      (*(code *)PTR__guard_dispatch_icall_1800030f8)();
    }
  }
  return;
}



//==== 180001e24 _guard_check_icall size=3

void _guard_check_icall(void)

{
  return;
}



//==== 180001e28 __isa_available_init size=417

/* WARNING: Removing unreachable block (ram,0x000180001ee7) */
/* WARNING: Removing unreachable block (ram,0x000180001e62) */
/* WARNING: Removing unreachable block (ram,0x000180001e3b) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __isa_available_init
   
   Library: Visual Studio 2019 Release */

undefined8 __isa_available_init(void)

{
  int *piVar1;
  uint *puVar2;
  longlong lVar3;
  uint uVar4;
  undefined8 uVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  byte in_XCR0;
  
  piVar1 = (int *)cpuid_basic_info(0);
  uVar8 = 0;
  puVar2 = (uint *)cpuid_Version_info(1);
  uVar4 = puVar2[3];
  if ((piVar1[1] == 0x756e6547 && piVar1[3] == 0x6c65746e) && piVar1[2] == 0x49656e69) {
    _DAT_180004020 = 0xffffffffffffffff;
    uVar7 = *puVar2 & 0xfff3ff0;
    if ((((uVar7 == 0x106c0) || (uVar7 == 0x20660)) || (uVar7 == 0x20670)) ||
       ((uVar7 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar7 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_180004638 = DAT_180004638 | 1;
    }
  }
  if (6 < *piVar1) {
    lVar3 = cpuid_Extended_Feature_Enumeration_info(7);
    uVar8 = *(uint *)(lVar3 + 4);
    if ((uVar8 >> 9 & 1) != 0) {
      DAT_180004638 = DAT_180004638 | 2;
    }
  }
  _DAT_180004018 = 1;
  DAT_18000401c = 2;
  if ((uVar4 >> 0x14 & 1) != 0) {
    _DAT_180004018 = 2;
    DAT_18000401c = 6;
    if (((uVar4 >> 0x1b & 1) != 0) && ((uVar4 >> 0x1c & 1) != 0)) {
      uVar5 = xinuse(0);
      bVar6 = in_XCR0 & (byte)uVar5;
      if ((bVar6 & 6) == 6) {
        _DAT_180004018 = 3;
        DAT_18000401c = 0xe;
        if ((uVar8 & 0x20) != 0) {
          _DAT_180004018 = 5;
          DAT_18000401c = 0x2e;
          if (((uVar8 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
            DAT_18000401c = 0x6e;
            _DAT_180004018 = 6;
          }
        }
      }
    }
  }
  return 0;
}



//==== 180001fcc FUN_180001fcc size=6

undefined8 FUN_180001fcc(void)

{
  return 1;
}



//==== 180001fd4 __scrt_is_ucrt_dll_in_use size=12

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_180004030 != 0;
}



//==== 180002024 FUN_180002024 size=3

undefined1 FUN_180002024(void)

{
  return 1;
}



//==== 180002028 FUN_180002028 size=3

undefined8 FUN_180002028(void)

{
  return 0;
}



//==== 18000202c __GSHandlerCheck size=29

/* Library Function - Single Match
    __GSHandlerCheck
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8
__GSHandlerCheck(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4);
  return 1;
}



//==== 18000204c __GSHandlerCheckCommon size=91

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* Library Function - Single Match
    __GSHandlerCheckCommon
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

ulonglong __GSHandlerCheckCommon(undefined8 param_1,longlong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  uVar2 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8);
  uVar1 = *(ulonglong *)(param_2 + 8);
  if ((*(byte *)(uVar2 + 3 + uVar1) & 0xf) != 0) {
    uVar1 = (ulonglong)(*(byte *)(uVar2 + 3 + uVar1) & 0xfffffff0);
  }
  return uVar1;
}



//==== 1800020c0 _guard_dispatch_icall size=2

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001800020c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}



//==== 1800020e6 FUN_1800020e6 size=22

void FUN_1800020e6(undefined8 param_1,longlong param_2)

{
  __scrt_release_startup_lock(*(char *)(param_2 + 0x40));
  return;
}



//==== 1800020fd FUN_1800020fd size=24

void FUN_1800020fd(undefined8 param_1,longlong param_2)

{
  __scrt_release_startup_lock(*(char *)(param_2 + 0x20));
  return;
}



//==== 180002116 FUN_180002116 size=19

void FUN_180002116(void)

{
  FUN_180001a7c();
  return;
}



//==== 18000212a FUN_18000212a size=53

void FUN_18000212a(undefined8 *param_1,longlong param_2)

{
  __scrt_dllmain_exception_filter
            (*(undefined8 *)(param_2 + 0x60),*(int *)(param_2 + 0x68),
             *(undefined8 *)(param_2 + 0x70),FUN_180001330,*(undefined4 *)*param_1,param_1);
  return;
}



//==== 180002160 FUN_180002160 size=23

bool FUN_180002160(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}


