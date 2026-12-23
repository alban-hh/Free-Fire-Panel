
//==== 180001000 FUN_180001000 size=8

undefined * FUN_180001000(void)

{
  return &DAT_1800088e0;
}



//==== 180001010 FUN_180001010 size=92

int FUN_180001010(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  ulonglong *puVar2;
  undefined8 local_res20;
  
  local_res20 = param_4;
  puVar2 = (ulonglong *)FUN_180001000();
  iVar1 = __stdio_common_vsprintf(*puVar2 | 2,param_1,param_2,param_3,0,&local_res20);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  return iVar1;
}



//==== 180001070 FUN_180001070 size=98

int FUN_180001070(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined1 param_5)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_180001000();
  iVar1 = __stdio_common_vsnprintf_s(*puVar2,param_1,param_2,param_3,param_4,0,&param_5);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  return iVar1;
}



//==== 1800010e0 FUN_1800010e0 size=253

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_1800010e0(undefined1 param_1)

{
  BOOL BVar1;
  undefined1 auStack_4b8 [32];
  SHELLEXECUTEINFOA local_488;
  CHAR local_418 [1024];
  ulonglong local_18;
  
  local_18 = DAT_180008000 ^ (ulonglong)auStack_4b8;
  FUN_180001070(local_418,0x400,0xffffffffffffffff,"/c %s",param_1);
  local_488.cbSize = 0x70;
  local_488.u._4_4_ = 0;
  local_488.hProcess._0_4_ = 0;
  local_488.hProcess._4_4_ = 0;
  local_488.hwnd._4_4_ = 0;
  local_488.lpVerb._0_4_ = 0x80005348;
  local_488.lpVerb._4_4_ = 1;
  local_488.lpDirectory._0_4_ = 0;
  local_488.lpFile._0_4_ = 0x80005350;
  local_488.lpFile._4_4_ = 1;
  local_488.lpParameters = local_418;
  local_488._52_8_ = 0;
  local_488._60_8_ = 0;
  local_488._4_8_ = 0x440;
  local_488._68_8_ = 0;
  local_488._76_8_ = 0;
  local_488._44_8_ = 0;
  local_488._84_8_ = 0;
  local_488._92_8_ = 0;
  BVar1 = ShellExecuteExA(&local_488);
  if ((BVar1 != 0) &&
     ((HANDLE)CONCAT44(local_488.hProcess._4_4_,local_488.hProcess._0_4_) != (HANDLE)0x0)) {
    WaitForSingleObject((HANDLE)CONCAT44(local_488.hProcess._4_4_,local_488.hProcess._0_4_),5000);
    CloseHandle((HANDLE)CONCAT44(local_488.hProcess._4_4_,local_488.hProcess._0_4_));
  }
  return;
}



//==== 1800011e0 FUN_1800011e0 size=671

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_1800011e0(void)

{
  BOOL BVar1;
  HANDLE pvVar2;
  ulonglong uVar3;
  undefined1 auStack_388 [32];
  _MEMORYSTATUSEX local_368;
  CHAR local_328 [272];
  undefined1 local_218 [512];
  ulonglong local_18;
  
  local_18 = DAT_180008000 ^ (ulonglong)auStack_388;
  local_368.dwLength = 0x40;
  local_368.dwMemoryLoad = 0;
  local_368.ullTotalPhys._0_4_ = 0;
  local_368.ullTotalPhys._4_4_ = 0;
  local_368.ullAvailPhys._0_4_ = 0;
  local_368._52_8_ = 0;
  uVar3 = 8;
  local_368._20_8_ = 0;
  local_368._28_8_ = 0;
  local_368.ullAvailExtendedVirtual._4_4_ = 0;
  local_368._36_8_ = 0;
  local_368._44_8_ = 0;
  BVar1 = GlobalMemoryStatusEx(&local_368);
  if (BVar1 != 0) {
    uVar3 = CONCAT44(local_368.ullTotalPhys._4_4_,(undefined4)local_368.ullTotalPhys) >> 0x1e;
  }
  if (DAT_180008298 < 5) {
    DAT_180008294 = 0xa8;
    if (7 < uVar3) {
      DAT_180008294 = 0xb9;
    }
  }
  else if (DAT_180008298 < 9) {
    DAT_180008294 = 0xf0;
    if (0xf < uVar3) {
      DAT_180008294 = 0x118;
    }
  }
  else {
    DAT_180008294 = 0x162;
  }
  if (DAT_180008890 != 0) {
    *(undefined4 *)(DAT_180008890 + 0xc) = DAT_180008294;
  }
  FUN_1800010e0(0x70);
  FUN_1800010e0(0x90);
  FUN_1800010e0(0xb0);
  FUN_1800010e0(0xd0);
  FUN_1800010e0(0xe8);
  FUN_1800010e0(8);
  FUN_1800010e0(0x30);
  FUN_1800010e0(0x58);
  FUN_1800010e0(0x80);
  FUN_1800010e0(0x10);
  FUN_1800010e0(0x30);
  FUN_1800010e0(0x70);
  FUN_1800010e0(0xb0);
  FUN_1800010e0(0x30);
  FUN_1800010e0(0xb0);
  FUN_1800010e0(0x50);
  timeBeginPeriod(1);
  pvVar2 = GetCurrentProcess();
  SetPriorityClass(pvVar2,0x80);
  pvVar2 = GetCurrentProcess();
  SetProcessPriorityBoost(pvVar2,0);
  pvVar2 = GetCurrentThread();
  SetThreadPriority(pvVar2,2);
  FUN_1800010e0(0xe0);
  FUN_1800010e0(0x30);
  FUN_1800010e0(0x80);
  FUN_1800010e0(0xd0);
  GetModuleFileNameA((HMODULE)0x0,local_328,0x104);
  FUN_180001010(local_218,0x200,
                "reg add \"HKCU\\Software\\Microsoft\\Direct3D\\Shims\\EnableOverlays\" /v \"%s\" /t REG_DWORD /d 0 /f >nul 2>&1"
                ,local_328);
  FUN_1800010e0((char)local_218);
  FUN_180001010(local_218,0x200,
                "reg add \"HKCU\\Software\\Microsoft\\DirectX\\GraphicsSettings\" /v \"%s\" /t REG_SZ /d \"HighPerformance\" /f >nul 2>&1"
                ,local_328);
  FUN_1800010e0((char)local_218);
  FUN_1800010e0(0xe0);
  FUN_1800010e0(0x60);
  FUN_1800010e0(0xd0);
  FUN_1800010e0(0x60);
  FUN_1800010e0(0xd8);
  return;
}



//==== 180001480 FUN_180001480 size=142

uint FUN_180001480(void)

{
  DWORD DVar1;
  uint uVar2;
  __time64_t _Var3;
  ULONGLONG UVar4;
  uint *puVar5;
  
  puVar5 = (uint *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
                   4);
  uVar2 = *puVar5;
  if (uVar2 == 0) {
    _Var3 = _time64((__time64_t *)0x0);
    UVar4 = GetTickCount64();
    DVar1 = GetCurrentThreadId();
    uVar2 = DVar1 ^ (uint)UVar4 ^ (uint)_Var3;
  }
  uVar2 = uVar2 << 0xd ^ uVar2;
  uVar2 = uVar2 >> 0x11 ^ uVar2;
  uVar2 = uVar2 << 5 ^ uVar2;
  *puVar5 = uVar2;
  return uVar2 % 100;
}



//==== 180001510 FUN_180001510 size=182

int FUN_180001510(byte *param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  byte *pbVar5;
  
  if ((param_1 != (byte *)0x0) && (bVar1 = *param_1, bVar1 != 0)) {
    pbVar5 = param_1 + 3;
    do {
      if ((((bVar1 + 0xba & 0xdf) == 0) && ((pbVar5[-2] + 0xb0 & 0xdf) == 0)) &&
         ((pbVar5[-1] + 0xad & 0xdf) == 0)) {
        bVar1 = *pbVar5;
        pbVar4 = pbVar5;
        while (((bVar1 != 0 && (bVar1 < 0x3e)) &&
               ((0x2400000100000200U >> ((ulonglong)bVar1 & 0x3f) & 1) != 0))) {
          bVar1 = pbVar4[1];
          pbVar4 = pbVar4 + 1;
        }
        bVar1 = *pbVar4;
        if ((byte)(bVar1 - 0x30) < 10) {
          iVar3 = 0;
          do {
            if ('9' < (char)bVar1) break;
            pbVar4 = pbVar4 + 1;
            iVar2 = (int)(char)bVar1;
            bVar1 = *pbVar4;
            iVar3 = iVar2 + (iVar3 * 5 + -0x18) * 2;
          } while ('/' < (char)bVar1);
          if (iVar3 - 1U < 2000) {
            return iVar3;
          }
        }
      }
      bVar1 = pbVar5[-2];
      pbVar5 = pbVar5 + 1;
    } while (bVar1 != 0);
  }
  return -1;
}



//==== 1800015d0 FUN_1800015d0 size=509

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1800015d0(undefined8 param_1,byte *param_2,longlong param_3,char *param_4,
                       undefined8 param_5,undefined8 param_6)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  ulonglong uVar4;
  bool bVar5;
  
  LOCK();
  bVar5 = DAT_1800088a0 == 0;
  if (bVar5) {
    DAT_1800088a0 = 1;
  }
  UNLOCK();
  if (bVar5) {
    if (((param_4 != (char *)0x0) && (param_2 != (byte *)0x0)) && (param_3 != 0)) {
      bVar5 = false;
      pcVar3 = strstr(param_4,"FPS");
      if (((pcVar3 != (char *)0x0) || (pcVar3 = strstr(param_4,"fps"), pcVar3 != (char *)0x0)) ||
         (pcVar3 = strstr(param_4,"Fps"), pcVar3 != (char *)0x0)) {
        bVar5 = true;
      }
      if (bVar5) {
        (*DAT_180008898)();
        if ((DAT_1800088a8 == 0) && (iVar1 = FUN_180001510(param_2), iVar1 - 1U < 999)) {
          _DAT_1800088ac = iVar1;
          if (DAT_180008890 != 0) {
            *(int *)(DAT_180008890 + 4) = iVar1;
          }
          LOCK();
          DAT_1800088a8 = 1;
          UNLOCK();
        }
        uVar2 = FUN_180001480();
        if ((int)uVar2 < 0x55) {
          uVar2 = FUN_180001480();
          uVar2 = uVar2 & 0x80000003;
          if ((int)uVar2 < 0) {
            uVar2 = (uVar2 - 1 | 0xfffffffc) + 1;
          }
          iVar1 = DAT_180008294 - uVar2;
        }
        else {
          uVar2 = FUN_180001480();
          iVar1 = (DAT_180008294 - (int)uVar2 % 7) + -6;
        }
        if (DAT_180008890 != 0) {
          *(int *)(DAT_180008890 + 8) = iVar1;
        }
        uVar2 = FUN_180001070(param_2,param_3,0xffffffffffffffff,"FPS %3d",(char)iVar1);
        if ((int)uVar2 < 0) {
          uVar2 = (int)param_3 - 1;
        }
        LOCK();
        DAT_1800088a0 = 0;
        UNLOCK();
        return (ulonglong)uVar2;
      }
    }
    LOCK();
    DAT_1800088a0 = 0;
    UNLOCK();
  }
  uVar4 = (*DAT_180008898)(param_1,param_2,param_3,param_4,param_5,param_6);
  return uVar4;
}



//==== 180001820 FUN_180001820 size=540

void FUN_180001820(HMODULE param_1)

{
  __time64_t _Var1;
  undefined8 *puVar2;
  HMODULE hModule;
  undefined8 uVar3;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  FARPROC pFVar7;
  bool bVar8;
  undefined1 auStackY_98 [32];
  char *local_68 [3];
  _SYSTEM_INFO local_50;
  ulonglong local_20;
  
  local_20 = DAT_180008000 ^ (ulonglong)auStackY_98;
  GetSystemInfo(&local_50);
  DAT_180008298 = local_50.dwNumberOfProcessors;
  _Var1 = _time64((__time64_t *)0x0);
  srand((uint)_Var1);
  iVar4 = 0;
  while (DAT_180008890 == (undefined8 *)0x0) {
    DAT_1800088b0 = OpenFileMappingA(0xf001f,0,"Local\\FpsAimSharedMem");
    if (DAT_1800088b0 != (HANDLE)0x0) {
      puVar2 = MapViewOfFile(DAT_1800088b0,0xf001f,0,0,0x10);
      DAT_180008890 = puVar2;
      if (puVar2 != (undefined8 *)0x0) {
        *puVar2 = 1;
        *(undefined4 *)((longlong)puVar2 + 0xc) = DAT_180008294;
        *(undefined4 *)(puVar2 + 1) = 0;
        break;
      }
      CloseHandle(DAT_1800088b0);
      DAT_1800088b0 = (HANDLE)0x0;
    }
    Sleep(100);
    iVar4 = iVar4 + 1;
    if (0x31 < iVar4) {
                    /* WARNING: Subroutine does not return */
      FreeLibraryAndExitThread(param_1,0);
    }
  }
  FUN_1800011e0();
  Sleep(0x5dc);
  hModule = GetModuleHandleA("ucrtbase.dll");
  if ((hModule != (HMODULE)0x0) ||
     (hModule = GetModuleHandleA("msvcrt.dll"), hModule != (HMODULE)0x0)) {
    pFVar7 = (FARPROC)0x0;
    local_68[0] = "__stdio_common_vsprintf";
    lVar5 = 0;
    local_68[1] = "_vsnprintf";
    local_68[2] = "vsnprintf";
    do {
      if (pFVar7 != (FARPROC)0x0) goto LAB_1800019a4;
      pFVar7 = GetProcAddress(hModule,local_68[lVar5]);
      lVar5 = lVar5 + 1;
    } while (lVar5 < 3);
    if (pFVar7 != (FARPROC)0x0) {
LAB_1800019a4:
      uVar6 = 0;
      LOCK();
      bVar8 = DAT_1800088d8 == 0;
      if (bVar8) {
        DAT_1800088d8 = 1;
      }
      UNLOCK();
      while (!bVar8) {
        Sleep((uint)(0x1f < uVar6));
        uVar6 = uVar6 + 1;
        LOCK();
        bVar8 = DAT_1800088d8 == 0;
        if (bVar8) {
          DAT_1800088d8 = 1;
        }
        UNLOCK();
      }
      if (DAT_1800088c0 == (HANDLE)0x0) {
        DAT_1800088c0 = HeapCreate(0,0,0);
        LOCK();
        DAT_1800088d8 = 0;
        UNLOCK();
        if ((DAT_1800088c0 != (HANDLE)0x0) &&
           (uVar3 = FUN_180002d10((undefined8 *)pFVar7), (int)uVar3 == 0)) {
          FUN_180003000((longlong)pFVar7);
        }
      }
      else {
        LOCK();
        DAT_1800088d8 = 0;
        UNLOCK();
      }
    }
  }
  LoadLibraryW(L"C:\\Windows\\System32\\version.dll");
  do {
    Sleep(500);
  } while( true );
}



//==== 180001a40 FUN_180001a40 size=382

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_180001a40(HMODULE param_1,int param_2)

{
  undefined8 *puVar1;
  undefined8 *lpAddress;
  undefined4 *lpBaseAddress;
  ulonglong uVar2;
  bool bVar3;
  
  lpBaseAddress = DAT_180008890;
  if (param_2 == 1) {
    LOCK();
    UNLOCK();
    bVar3 = DAT_1800088a4 == 0;
    DAT_1800088a4 = param_2;
    if (bVar3) {
      DisableThreadLibraryCalls(param_1);
      CreateThread((LPSECURITY_ATTRIBUTES)0x0,0,FUN_180001820,param_1,0,(LPDWORD)0x0);
    }
    return 1;
  }
  if (param_2 != 0) {
    return 1;
  }
  if (DAT_180008890 != (undefined4 *)0x0) {
    *DAT_180008890 = 0;
    UnmapViewOfFile(lpBaseAddress);
    DAT_180008890 = (undefined4 *)0x0;
  }
  if (DAT_1800088b0 != (HANDLE)0x0) {
    CloseHandle(DAT_1800088b0);
    DAT_1800088b0 = (HANDLE)0x0;
  }
  uVar2 = 0;
  LOCK();
  bVar3 = DAT_1800088d8 == 0;
  if (bVar3) {
    DAT_1800088d8 = 1;
  }
  UNLOCK();
  while (!bVar3) {
    Sleep((uint)(0x1f < uVar2));
    uVar2 = uVar2 + 1;
    LOCK();
    bVar3 = DAT_1800088d8 == 0;
    if (bVar3) {
      DAT_1800088d8 = 1;
    }
    UNLOCK();
  }
  if ((DAT_1800088c0 != (HANDLE)0x0) &&
     (uVar2 = FUN_180002bc0(0), lpAddress = DAT_1800088b8, (int)uVar2 == 0)) {
    DAT_1800088b8 = (undefined8 *)0x0;
    while (lpAddress != (undefined8 *)0x0) {
      puVar1 = (undefined8 *)*lpAddress;
      VirtualFree(lpAddress,0,0x8000);
      lpAddress = puVar1;
    }
    HeapFree(DAT_1800088c0,0,DAT_1800088c8);
    HeapDestroy(DAT_1800088c0);
    DAT_1800088c0 = (HANDLE)0x0;
    DAT_1800088c8 = (LPVOID)0x0;
    _DAT_1800088d0 = 0;
  }
  LOCK();
  DAT_1800088d8 = 0;
  UNLOCK();
  return 1;
}



//==== 180001bc0 FUN_180001bc0 size=632

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180001bc0(undefined8 *param_1)

{
  DWORD DVar1;
  SIZE_T SVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  PVOID pvVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined1 auStack_b8 [32];
  _MEMORY_BASIC_INFORMATION local_98;
  _SYSTEM_INFO local_68;
  ulonglong local_38;
  
  local_38 = DAT_180008000 ^ (ulonglong)auStack_b8;
  GetSystemInfo(&local_68);
  puVar9 = local_68.lpMinimumApplicationAddress;
  if (((undefined8 *)0x40000000 < param_1) &&
     (local_68.lpMinimumApplicationAddress < param_1 + -0x8000000)) {
    puVar9 = param_1 + -0x8000000;
  }
  puVar10 = param_1 + 0x8000000;
  if (local_68.lpMaximumApplicationAddress <= param_1 + 0x8000000) {
    puVar10 = local_68.lpMaximumApplicationAddress;
  }
  puVar10 = (undefined8 *)((longlong)puVar10 - 0xfff);
  for (puVar4 = DAT_1800088b8; puVar4 != (undefined8 *)0x0; puVar4 = (undefined8 *)*puVar4) {
    if (((puVar9 <= puVar4) && (puVar4 < puVar10)) && (puVar4[1] != 0)) {
      return puVar4;
    }
  }
  uVar8 = 0x40;
  puVar3 = (undefined8 *)0x0;
  puVar4 = param_1;
  while (puVar9 <= puVar4) {
    pvVar5 = (PVOID)(ulonglong)local_68.dwAllocationGranularity;
    puVar4 = (undefined8 *)
             ((longlong)puVar4 + (-(longlong)pvVar5 - (ulonglong)puVar4 % (ulonglong)pvVar5));
    while( true ) {
      if ((puVar4 < puVar9) || (SVar2 = VirtualQuery(puVar4,&local_98,0x30), SVar2 == 0))
      goto LAB_180001cd9;
      if (local_98.State == 0x10000) break;
      if (local_98.AllocationBase < pvVar5) goto LAB_180001cd9;
      puVar4 = (undefined8 *)((longlong)local_98.AllocationBase - (longlong)pvVar5);
    }
    if (puVar4 == (undefined8 *)0x0) {
LAB_180001cd9:
      if (puVar3 == (undefined8 *)0x0) break;
      goto LAB_180001dc0;
    }
    puVar3 = VirtualAlloc(puVar4,0x1000,0x3000,0x40);
    if (puVar3 != (undefined8 *)0x0) goto LAB_180001dbb;
  }
  if (puVar10 < param_1) {
    return puVar3;
  }
  do {
    DVar1 = local_68.dwAllocationGranularity;
    uVar6 = (ulonglong)local_68.dwAllocationGranularity;
    param_1 = (undefined8 *)
              (((ulonglong)local_68.dwAllocationGranularity - (ulonglong)param_1 % uVar6) +
              (longlong)param_1);
    while( true ) {
      if ((puVar10 < param_1) || (SVar2 = VirtualQuery(param_1,&local_98,0x30), SVar2 == 0))
      goto LAB_180001dbb;
      if (local_98.State == 0x10000) break;
      uVar7 = (DVar1 - 1) + local_98.RegionSize + (longlong)local_98.BaseAddress;
      param_1 = (undefined8 *)(uVar7 - uVar7 % uVar6);
    }
  } while (((param_1 != (undefined8 *)0x0) &&
           (puVar3 = VirtualAlloc(param_1,0x1000,0x3000,0x40), puVar3 == (undefined8 *)0x0)) &&
          (param_1 <= puVar10));
LAB_180001dbb:
  if (puVar3 != (undefined8 *)0x0) {
LAB_180001dc0:
    *(undefined4 *)(puVar3 + 2) = 0;
    puVar10 = (undefined8 *)0x0;
    puVar9 = puVar3;
    do {
      puVar9 = puVar9 + 8;
      *puVar9 = puVar10;
      puVar3[1] = puVar9;
      uVar8 = uVar8 + 0x40;
      puVar10 = puVar9;
    } while (uVar8 < 0xfc1);
    *puVar3 = DAT_1800088b8;
    DAT_1800088b8 = puVar3;
  }
  return puVar3;
}



//==== 180001e40 FUN_180001e40 size=115

void FUN_180001e40(longlong *param_1)

{
  longlong *plVar1;
  longlong *lpAddress;
  longlong *plVar2;
  
  plVar2 = (longlong *)0x0;
  plVar1 = DAT_1800088b8;
  if (DAT_1800088b8 != (longlong *)0x0) {
    while (lpAddress = plVar1, lpAddress != (longlong *)((ulonglong)param_1 & 0xfffffffffffff000)) {
      plVar1 = (longlong *)*lpAddress;
      plVar2 = lpAddress;
      if ((longlong *)*lpAddress == (longlong *)0x0) {
        return;
      }
    }
    *param_1 = lpAddress[1];
    plVar1 = lpAddress + 2;
    *(int *)plVar1 = (int)*plVar1 + -1;
    lpAddress[1] = (longlong)param_1;
    if ((int)*plVar1 == 0) {
      if (plVar2 == (longlong *)0x0) {
        DAT_1800088b8 = (longlong *)*lpAddress;
                    /* WARNING: Could not recover jumptable at 0x000180001eab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        VirtualFree(lpAddress,0,0x8000);
        return;
      }
      *plVar2 = *lpAddress;
                    /* WARNING: Could not recover jumptable at 0x000180001e95. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      VirtualFree(lpAddress,0,0x8000);
      return;
    }
  }
  return;
}



//==== 180001ec0 FUN_180001ec0 size=1718

byte FUN_180001ec0(byte *param_1,byte *param_2)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  byte bVar6;
  byte bVar7;
  byte *pbVar8;
  uint uVar9;
  uint uVar10;
  undefined2 *puVar11;
  byte bVar12;
  byte *pbVar13;
  byte *pbVar14;
  byte bVar15;
  ulonglong uVar16;
  char cVar17;
  byte bVar18;
  uint uVar19;
  byte bVar20;
  char cVar21;
  char local_res8;
  byte local_res18;
  
  puVar11 = &DAT_180008080;
  bVar6 = 0;
  cVar21 = false;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[4] = 0;
  param_2[5] = 0;
  param_2[6] = 0;
  param_2[7] = 0;
  param_2[8] = 0;
  cVar17 = '\x10';
  param_2[9] = 0;
  param_2[10] = 0;
  param_2[0xb] = 0;
  param_2[0xc] = 0;
  param_2[0xd] = 0;
  param_2[0xe] = 0;
  param_2[0xf] = 0;
  param_2[0x10] = 0;
  param_2[0x11] = 0;
  param_2[0x12] = 0;
  param_2[0x13] = 0;
  param_2[0x14] = 0;
  param_2[0x15] = 0;
  param_2[0x16] = 0;
  param_2[0x17] = 0;
  param_2[0x18] = 0;
  param_2[0x19] = 0;
  param_2[0x1a] = 0;
  param_2[0x1b] = 0;
  param_2[0x1c] = 0;
  param_2[0x1d] = 0;
  param_2[0x1e] = 0;
  param_2[0x1f] = 0;
  param_2[0x20] = 0;
  pbVar13 = param_1;
  do {
    pbVar14 = pbVar13;
    bVar1 = *pbVar14;
    uVar16 = (ulonglong)bVar1;
    pbVar13 = pbVar14 + 1;
    switch(bVar1) {
    case 0x26:
    case 0x2e:
    case 0x36:
    case 0x3e:
    case 100:
    case 0x65:
      param_2[3] = bVar1;
      bVar6 = bVar6 | 0x40;
      break;
    default:
      goto switchD_180001f46_caseD_27;
    case 0x66:
      param_2[4] = bVar1;
      bVar6 = bVar6 | 8;
      break;
    case 0x67:
      param_2[5] = bVar1;
      bVar6 = bVar6 | 0x10;
      break;
    case 0xf0:
      param_2[2] = bVar1;
      bVar6 = bVar6 | 0x20;
      break;
    case 0xf2:
      param_2[1] = bVar1;
      bVar6 = bVar6 | 2;
      break;
    case 0xf3:
      param_2[1] = bVar1;
      bVar6 = bVar6 | 4;
    }
    cVar17 = cVar17 + -1;
  } while (cVar17 != '\0');
switchD_180001f46_caseD_27:
  uVar19 = (uint)bVar6 << 0x17;
  bVar12 = 1;
  if (bVar6 != 0) {
    bVar12 = bVar6;
  }
  *(uint *)(param_2 + 0x21) = uVar19;
  if ((bVar1 & 0xf0) == 0x40) {
    uVar19 = uVar19 | 0x40000000;
    bVar6 = bVar1 >> 3 & 1;
    *(uint *)(param_2 + 0x21) = uVar19;
    param_2[7] = bVar6;
    if (bVar6 != 0) {
      cVar21 = (*pbVar13 & 0xf8) == 0xb8;
    }
    param_2[8] = bVar1 >> 2 & 1;
    param_2[10] = bVar1 & 1;
    param_2[9] = bVar1 >> 1 & 1;
    bVar6 = *pbVar13;
    pbVar13 = pbVar14 + 2;
    uVar16 = (ulonglong)bVar6;
    if ((bVar6 & 0xf0) != 0x40) goto LAB_18000201d;
LAB_180002086:
    uVar19 = uVar19 | 0x3000;
    local_res18 = (byte)uVar16;
    *(uint *)(param_2 + 0x21) = uVar19;
    uVar9 = 0;
    if ((local_res18 & 0xfd) != 0x24) goto LAB_1800020aa;
    uVar9 = 1;
    cVar17 = '\0';
  }
  else {
LAB_18000201d:
    bVar6 = (byte)uVar16;
    param_2[0xb] = bVar6;
    if (bVar6 == 0xf) {
      puVar11 = (undefined2 *)&DAT_1800080ca;
      uVar16 = (ulonglong)*pbVar13;
      param_2[0xc] = *pbVar13;
      pbVar13 = pbVar13 + 1;
    }
    else if ((0x9f < bVar6) && (bVar6 < 0xa4)) {
      cVar21 = cVar21 + '\x01';
      if ((bVar12 & 0x10) == 0) {
        bVar12 = bVar12 & 0xf7;
      }
      else {
        bVar12 = bVar12 | 8;
      }
    }
    bVar6 = (byte)uVar16;
    bVar1 = *(byte *)((longlong)puVar11 +
                     (ulonglong)((uint)uVar16 & 3) +
                     (ulonglong)*(byte *)((uVar16 >> 2) + (longlong)puVar11));
    uVar9 = (uint)bVar1;
    if (bVar1 == 0xff) goto LAB_180002086;
LAB_1800020aa:
    cVar17 = '\0';
    local_res18 = (byte)uVar16;
    if ((char)uVar9 < '\0') {
      uVar2 = *(ushort *)((ulonglong)(uVar9 & 0x7f) + (longlong)puVar11);
      uVar9 = (uint)uVar2;
      cVar17 = (char)(uVar2 >> 8);
    }
  }
  bVar1 = param_2[0xc];
  if ((bVar1 != 0) &&
     ((s_____AI____LB________ODS___DWC____1800081bc
       [(ulonglong)(byte)s_____AI____LB________ODS___DWC____1800081bc[uVar16 >> 2] +
        (ulonglong)((uint)uVar16 & 3)] & bVar12) != 0)) {
    uVar19 = uVar19 | 0x3000;
    *(uint *)(param_2 + 0x21) = uVar19;
  }
  if ((uVar9 & 1) == 0) {
    if ((bVar12 & 0x20) != 0) {
      *(uint *)(param_2 + 0x21) = uVar19 | 0x9000;
    }
  }
  else {
    bVar18 = *pbVar13;
    uVar10 = uVar19 | 1;
    param_2[0xd] = bVar18;
    bVar20 = bVar18 >> 6;
    bVar7 = bVar18 & 7;
    bVar18 = bVar18 >> 3 & 7;
    *(uint *)(param_2 + 0x21) = uVar10;
    param_2[0xe] = bVar20;
    param_2[0x10] = bVar7;
    param_2[0xf] = bVar18;
    if ((cVar17 != '\0') && ((char)(cVar17 << bVar18) < '\0')) {
      uVar10 = uVar19 | 0x3001;
      *(uint *)(param_2 + 0x21) = uVar10;
    }
    if (((bVar1 == 0) && (0xd8 < bVar6)) && (bVar6 < 0xe0)) {
      if (bVar20 == 3) {
        cVar17 = (&DAT_180008184)[(ulonglong)bVar18 + (ulonglong)(byte)(bVar6 + 0x27) * 8];
        bVar15 = bVar7;
      }
      else {
        cVar17 = (&DAT_18000817d)[(byte)(bVar6 + 0x27)];
        bVar15 = bVar18;
      }
      if ((char)(cVar17 << bVar15) < '\0') {
        uVar10 = uVar10 | 0x3000;
        *(uint *)(param_2 + 0x21) = uVar10;
      }
    }
    if ((bVar12 & 0x20) != 0) {
      if (bVar20 == 3) {
        *(uint *)(param_2 + 0x21) = uVar10 | 0x9000;
      }
      else {
        if (bVar1 == 0) {
          pbVar14 = &DAT_18000822e;
          bVar15 = bVar6 & 0xfe;
          pbVar8 = &DAT_180008246;
        }
        else {
          pbVar14 = &DAT_180008246;
          pbVar8 = &DAT_180008258;
          bVar15 = bVar6;
        }
        do {
          if (*pbVar14 == bVar15) {
            if (-1 < (char)(pbVar14[1] << bVar18)) goto LAB_180002236;
            break;
          }
          pbVar14 = pbVar14 + 2;
        } while (pbVar14 != pbVar8);
        *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x9000;
      }
    }
LAB_180002236:
    if (bVar1 == 0) {
      if (local_res18 == 0x8c) {
LAB_18000231a:
        if (5 < bVar18) goto LAB_180002320;
      }
      else {
        if (local_res18 == 0x8e) {
          if (bVar18 != 1) goto LAB_18000231a;
          goto LAB_180002320;
        }
LAB_180002297:
        if (bVar20 == 3) {
          pbVar8 = &DAT_180008267;
          pbVar14 = &DAT_180008291;
          if (bVar1 == 0) {
            pbVar14 = &DAT_180008267;
            pbVar8 = &DAT_180008258;
          }
          for (; pbVar8 != pbVar14; pbVar8 = pbVar8 + 3) {
            if (*pbVar8 == bVar6) {
              if (((pbVar8[1] & bVar12) != 0) && (-1 < (char)(pbVar8[2] << bVar18)))
              goto LAB_180002320;
              break;
            }
          }
        }
        else if (bVar1 != 0) {
          if (local_res18 == 0x50) {
LAB_180002304:
            bVar1 = bVar12 & 9;
          }
          else {
            if (local_res18 == 0xc5) goto LAB_180002320;
            if (local_res18 != 0xd6) {
              if ((local_res18 != 0xd7) && (local_res18 != 0xf7)) goto LAB_180002328;
              goto LAB_180002304;
            }
            bVar1 = bVar12 & 6;
          }
          if (bVar1 != 0) goto LAB_180002320;
        }
      }
    }
    else if (local_res18 == 0x20) {
LAB_18000226a:
      bVar20 = 3;
      if ((4 < bVar18) || (bVar18 == 1)) goto LAB_180002320;
    }
    else {
      if (local_res18 != 0x21) {
        if (local_res18 == 0x22) goto LAB_18000226a;
        if (local_res18 != 0x23) goto LAB_180002297;
      }
      bVar20 = 3;
      if ((byte)(bVar18 - 4) < 2) {
LAB_180002320:
        *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x11000;
      }
    }
LAB_180002328:
    bVar1 = pbVar13[1];
    pbVar14 = pbVar13 + 2;
    if (bVar18 < 2) {
      if (bVar6 == 0xf6) {
        uVar9 = (uint)(byte)((byte)uVar9 | 2);
      }
      else if (bVar6 == 0xf7) {
        uVar9 = (uint)(byte)((byte)uVar9 | 0x10);
      }
    }
    if (bVar20 == 0) {
      if ((bVar12 & 0x10) == 0) {
        bVar6 = 0;
        if (bVar7 == 5) {
          bVar6 = 4;
        }
      }
      else {
        bVar6 = 2;
        if (bVar7 != 6) {
          bVar6 = 0;
        }
      }
    }
    else if (bVar20 == 1) {
      bVar6 = 1;
    }
    else {
      bVar6 = 0;
      if ((bVar20 == 2) && (bVar6 = 2, (bVar12 & 0x10) == 0)) {
        bVar6 = 4;
      }
    }
    if ((bVar20 != 3) && (bVar7 == 4)) {
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 2;
      pbVar14 = pbVar13 + 3;
      param_2[0x12] = bVar1 >> 6;
      param_2[0x11] = bVar1;
      param_2[0x13] = bVar1 >> 3 & 7;
      param_2[0x14] = bVar1 & 7;
      if ((bVar1 & 7) == 5) {
        if ((bVar20 & 1) == 0) {
          bVar6 = 4;
        }
      }
    }
    pbVar8 = pbVar14 + -1;
    if (bVar6 == 1) {
      bVar1 = *pbVar8;
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x40;
      param_2[0x1d] = bVar1;
LAB_18000244e:
      pbVar13 = pbVar8 + bVar6;
    }
    else if (bVar6 == 2) {
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x80;
      *(undefined2 *)(param_2 + 0x1d) = *(undefined2 *)pbVar8;
      pbVar13 = pbVar14 + 1;
    }
    else {
      if (bVar6 != 4) goto LAB_18000244e;
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x100;
      pbVar13 = pbVar14 + 3;
      *(undefined4 *)(param_2 + 0x1d) = *(undefined4 *)pbVar8;
    }
  }
  if ((uVar9 & 0x10) == 0) goto LAB_1800024dc;
  if ((uVar9 & 0x40) == 0) {
    if (cVar21 == '\0') {
      if ((bVar12 & 8) == 0) {
        uVar4 = *(undefined4 *)pbVar13;
        *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x10;
        pbVar13 = pbVar13 + 4;
        *(undefined4 *)(param_2 + 0x15) = uVar4;
        goto LAB_1800024dc;
      }
LAB_1800024e1:
      uVar3 = *(undefined2 *)pbVar13;
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 8;
      *(undefined2 *)(param_2 + 0x15) = uVar3;
      pbVar13 = pbVar13 + 2;
    }
    else {
      uVar5 = *(undefined8 *)pbVar13;
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x20;
      *(undefined8 *)(param_2 + 0x15) = uVar5;
      pbVar13 = pbVar13 + 8;
LAB_1800024dc:
      if ((uVar9 & 4) != 0) goto LAB_1800024e1;
    }
    if ((uVar9 & 2) != 0) {
      bVar6 = *pbVar13;
      *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 4;
      param_2[0x15] = bVar6;
      pbVar13 = pbVar13 + 1;
    }
    if ((uVar9 & 0x40) == 0) {
      if ((uVar9 & 0x20) != 0) {
        bVar6 = *pbVar13;
        *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x204;
        param_2[0x15] = bVar6;
        pbVar13 = pbVar13 + 1;
      }
      goto LAB_18000253a;
    }
  }
  else if ((bVar12 & 8) != 0) {
    uVar3 = *(undefined2 *)pbVar13;
    *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x208;
    *(undefined2 *)(param_2 + 0x15) = uVar3;
    pbVar13 = pbVar13 + 2;
    goto LAB_18000253a;
  }
  uVar4 = *(undefined4 *)pbVar13;
  *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x210;
  pbVar13 = pbVar13 + 4;
  *(undefined4 *)(param_2 + 0x15) = uVar4;
LAB_18000253a:
  local_res8 = (char)param_1;
  bVar6 = (char)pbVar13 - local_res8;
  *param_2 = bVar6;
  if (bVar6 < 0x10) {
    return bVar6;
  }
  *(uint *)(param_2 + 0x21) = *(uint *)(param_2 + 0x21) | 0x5000;
  *param_2 = 0xf;
  return 0xf;
}



//==== 180002670 FUN_180002670 size=422

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180002670(HANDLE param_1,uint param_2,int param_3)

{
  BOOL BVar1;
  DWORD64 DVar2;
  byte bVar3;
  uint uVar4;
  ulonglong uVar5;
  DWORD64 *pDVar6;
  longlong lVar7;
  ulonglong uVar8;
  uint uVar9;
  undefined1 auStack_508 [32];
  _CONTEXT local_4e8;
  ulonglong local_18;
  
  local_18 = DAT_180008000 ^ (ulonglong)auStack_508;
  local_4e8.ContextFlags = 0x100001;
  BVar1 = GetThreadContext(param_1,&local_4e8);
  if (BVar1 != 0) {
    uVar9 = DAT_1800088d4;
    if (param_2 != 0xffffffff) {
      uVar9 = param_2 + 1;
    }
    uVar4 = 0;
    if (param_2 != 0xffffffff) {
      uVar4 = param_2;
    }
    if (uVar4 < uVar9) {
      lVar7 = (ulonglong)uVar4 * 0x38;
      uVar8 = (ulonglong)(uVar9 - uVar4);
      do {
        pDVar6 = (DWORD64 *)(DAT_1800088c8 + lVar7);
        if (param_3 == 0) {
          bVar3 = 0;
        }
        else if (param_3 == 1) {
          bVar3 = 1;
        }
        else {
          bVar3 = (byte)pDVar6[4] >> 2 & 1;
        }
        if (((byte)pDVar6[4] >> 1 & 1) != bVar3) {
          if (bVar3 == 0) {
            if ((((byte)pDVar6[4] & 1) == 0) || (DVar2 = *pDVar6, local_4e8.Rip != DVar2 - 5)) {
              uVar5 = 0;
              uVar9 = *(uint *)((longlong)pDVar6 + 0x24) & 0xf;
              if (uVar9 != 0) {
                do {
                  if (local_4e8.Rip ==
                      (ulonglong)*(byte *)(uVar5 + 0x30 + (longlong)pDVar6) + pDVar6[2]) {
                    DVar2 = (ulonglong)*(byte *)(uVar5 + 0x28 + (longlong)pDVar6) + *pDVar6;
                    goto LAB_180002758;
                  }
                  uVar4 = (int)uVar5 + 1;
                  uVar5 = (ulonglong)uVar4;
                } while (uVar4 < uVar9);
              }
              if (local_4e8.Rip != pDVar6[1]) goto LAB_180002756;
              DVar2 = *pDVar6;
            }
          }
          else {
            uVar5 = 0;
            uVar9 = *(uint *)((longlong)pDVar6 + 0x24) & 0xf;
            if (uVar9 != 0) {
              do {
                if (local_4e8.Rip == (ulonglong)*(byte *)(uVar5 + 0x28 + (longlong)pDVar6) + *pDVar6
                   ) {
                  DVar2 = (ulonglong)*(byte *)(uVar5 + 0x30 + (longlong)pDVar6) + pDVar6[2];
                  goto LAB_180002758;
                }
                uVar4 = (int)uVar5 + 1;
                uVar5 = (ulonglong)uVar4;
              } while (uVar4 < uVar9);
            }
LAB_180002756:
            DVar2 = 0;
          }
LAB_180002758:
          if (DVar2 != 0) {
            local_4e8.Rip = DVar2;
            SetThreadContext(param_1,&local_4e8);
          }
        }
        lVar7 = lVar7 + 0x38;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
    }
  }
  return;
}



//==== 180002820 FUN_180002820 size=368

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180002820(undefined8 *param_1)

{
  uint uVar1;
  HANDLE hHeap;
  int iVar2;
  DWORD DVar3;
  HANDLE hObject;
  LPVOID lpMem;
  uint *puVar4;
  undefined8 uVar5;
  undefined1 auStack_58 [32];
  uint local_38 [2];
  DWORD local_30;
  DWORD local_2c;
  ulonglong local_18;
  
  local_18 = DAT_180008000 ^ (ulonglong)auStack_58;
  uVar5 = 0;
  hObject = (HANDLE)CreateToolhelp32Snapshot(4,0);
  if (hObject != (HANDLE)0xffffffffffffffff) {
    local_38[0] = 0x1c;
    iVar2 = Thread32First(hObject,local_38);
    if (iVar2 != 0) {
      uVar5 = 1;
      do {
        if (((0xf < local_38[0]) && (DVar3 = GetCurrentProcessId(), local_2c == DVar3)) &&
           (DVar3 = GetCurrentThreadId(), hHeap = DAT_1800088c0, local_30 != DVar3)) {
          lpMem = (LPVOID)*param_1;
          if (lpMem == (LPVOID)0x0) {
            *(undefined4 *)(param_1 + 1) = 0x80;
            lpMem = HeapAlloc(hHeap,0,0x200);
            *param_1 = lpMem;
            if (lpMem == (LPVOID)0x0) goto LAB_180002947;
          }
          else if (*(uint *)(param_1 + 1) <= *(uint *)((longlong)param_1 + 0xc)) {
            uVar1 = *(uint *)(param_1 + 1) * 2;
            *(uint *)(param_1 + 1) = uVar1;
            lpMem = HeapReAlloc(hHeap,0,lpMem,(ulonglong)uVar1 << 2);
            if (lpMem == (LPVOID)0x0) goto LAB_180002947;
            *param_1 = lpMem;
          }
          puVar4 = (uint *)((longlong)param_1 + 0xc);
          *(DWORD *)((longlong)lpMem + (ulonglong)*puVar4 * 4) = local_30;
          *puVar4 = *puVar4 + 1;
        }
        local_38[0] = 0x1c;
        iVar2 = Thread32Next(hObject,local_38);
      } while (iVar2 != 0);
      DVar3 = GetLastError();
      if (DVar3 != 0x12) {
LAB_180002947:
        uVar5 = 0;
        if ((LPVOID)*param_1 != (LPVOID)0x0) {
          HeapFree(DAT_1800088c0,0,(LPVOID)*param_1);
          *param_1 = 0;
        }
      }
    }
    CloseHandle(hObject);
  }
  return uVar5;
}



//==== 180002990 FUN_180002990 size=244

undefined8 FUN_180002990(longlong *param_1,uint param_2,int param_3)

{
  DWORD DVar1;
  undefined8 uVar2;
  HANDLE hThread;
  uint uVar3;
  
  *param_1 = 0;
  param_1[1] = 0;
  uVar2 = FUN_180002820(param_1);
  if ((int)uVar2 == 0) {
    return 9;
  }
  if (*param_1 == 0) {
    return 0;
  }
  uVar3 = 0;
  if (*(int *)((longlong)param_1 + 0xc) != 0) {
    do {
      hThread = OpenThread(0x5a,0,*(DWORD *)(*param_1 + (ulonglong)uVar3 * 4));
      if (hThread == (HANDLE)0x0) {
LAB_180002a43:
        *(undefined4 *)((ulonglong)uVar3 * 4 + *param_1) = 0;
      }
      else {
        DVar1 = SuspendThread(hThread);
        if (DVar1 == 0xffffffff) {
          CloseHandle(hThread);
          goto LAB_180002a43;
        }
        FUN_180002670(hThread,param_2,param_3);
        CloseHandle(hThread);
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < *(uint *)((longlong)param_1 + 0xc));
  }
  return 0;
}



//==== 180002a90 FUN_180002a90 size=303

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180002a90(ulonglong param_1,int param_2)

{
  SIZE_T dwSize;
  undefined4 *puVar1;
  BOOL BVar2;
  undefined8 uVar3;
  HANDLE hProcess;
  byte bVar4;
  undefined4 *lpAddress;
  undefined4 *puVar5;
  undefined8 *puVar6;
  undefined1 auStack_48 [32];
  DWORD local_28 [2];
  ulonglong local_20;
  
  local_20 = DAT_180008000 ^ (ulonglong)auStack_48;
  puVar6 = (undefined8 *)((param_1 & 0xffffffff) * 0x38 + DAT_1800088c8);
  puVar1 = (undefined4 *)*puVar6;
  bVar4 = *(byte *)(puVar6 + 4) & 1;
  puVar5 = puVar1;
  if (bVar4 != 0) {
    puVar5 = (undefined4 *)((longlong)puVar1 + -5);
  }
  lpAddress = (undefined4 *)((longlong)puVar1 + -5);
  if (bVar4 == 0) {
    lpAddress = puVar1;
  }
  dwSize = (ulonglong)bVar4 * 2 + 5;
  BVar2 = VirtualProtect(lpAddress,dwSize,0x40,local_28);
  if (BVar2 == 0) {
    uVar3 = 10;
  }
  else {
    if (param_2 == 0) {
      bVar4 = *(byte *)(puVar6 + 4);
      *lpAddress = *(undefined4 *)(puVar6 + 3);
      if ((bVar4 & 1) == 0) {
        *(undefined1 *)(lpAddress + 1) = *(undefined1 *)((longlong)puVar6 + 0x1c);
      }
      else {
        *(undefined2 *)(lpAddress + 1) = *(undefined2 *)((longlong)puVar6 + 0x1c);
        *(undefined1 *)((longlong)lpAddress + 6) = *(undefined1 *)((longlong)puVar6 + 0x1e);
      }
    }
    else {
      *(undefined1 *)lpAddress = 0xe9;
      *(int *)((longlong)lpAddress + 1) = (*(int *)(puVar6 + 1) - (int)puVar5) + -5;
      if ((*(byte *)(puVar6 + 4) & 1) != 0) {
        *(undefined2 *)*puVar6 = 0xf9eb;
      }
    }
    VirtualProtect(lpAddress,dwSize,local_28[0],local_28);
    hProcess = GetCurrentProcess();
    FlushInstructionCache(hProcess,lpAddress,dwSize);
    bVar4 = ((char)param_2 * '\x02' ^ *(byte *)(puVar6 + 4)) & 2 ^ *(byte *)(puVar6 + 4);
    *(byte *)(puVar6 + 4) = ((char)param_2 << 2 ^ bVar4) & 4 ^ bVar4;
    uVar3 = 0;
  }
  return uVar3;
}



//==== 180002bc0 FUN_180002bc0 size=332

ulonglong FUN_180002bc0(uint param_1)

{
  byte *pbVar1;
  ulonglong uVar2;
  HANDLE hThread;
  uint uVar3;
  DWORD *pDVar4;
  ulonglong uVar5;
  uint uVar6;
  DWORD *local_18;
  uint local_c;
  
  uVar3 = 0;
  if (DAT_1800088d4 != 0) {
    pbVar1 = (byte *)(DAT_1800088c8 + 0x20);
    do {
      if ((*pbVar1 >> 1 & 1) != param_1) {
        if (uVar3 == 0xffffffff) {
          return 0;
        }
        uVar2 = FUN_180002990((longlong *)&local_18,0xffffffff,(uint)(param_1 != 0));
        uVar5 = uVar2 & 0xffffffff;
        if ((int)uVar2 != 0) {
          return uVar2;
        }
        uVar6 = DAT_1800088d4;
        if (DAT_1800088d4 <= uVar3) goto LAB_180002c8c;
        goto LAB_180002c50;
      }
      uVar3 = uVar3 + 1;
      pbVar1 = pbVar1 + 0x38;
    } while (uVar3 < DAT_1800088d4);
  }
  return 0;
LAB_180002c50:
  do {
    if ((*(byte *)((ulonglong)uVar3 * 0x38 + 0x20 + DAT_1800088c8) >> 1 & 1) != param_1) {
      uVar2 = FUN_180002a90((ulonglong)uVar3,param_1);
      uVar5 = uVar2 & 0xffffffff;
      if ((int)uVar2 != 0) break;
      uVar6 = DAT_1800088d4;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < uVar6);
LAB_180002c8c:
  if (local_18 != (DWORD *)0x0) {
    if (local_c != 0) {
      uVar2 = (ulonglong)local_c;
      pDVar4 = local_18;
      do {
        if ((*pDVar4 != 0) && (hThread = OpenThread(0x5a,0,*pDVar4), hThread != (HANDLE)0x0)) {
          ResumeThread(hThread);
          CloseHandle(hThread);
        }
        pDVar4 = pDVar4 + 1;
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    HeapFree(DAT_1800088c0,0,local_18);
  }
  return uVar5;
}



//==== 180002d10 FUN_180002d10 size=737

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180002d10(undefined8 *param_1)

{
  longlong lVar1;
  uint uVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  longlong *plVar5;
  longlong *plVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  bool bVar9;
  undefined1 auStack_78 [32];
  undefined1 local_58 [24];
  SIZE_T local_40;
  DWORD local_38;
  uint local_34;
  longlong local_30;
  longlong local_28;
  ulonglong local_20;
  
  local_20 = DAT_180008000 ^ (ulonglong)auStack_78;
  uVar8 = 0;
  uVar7 = 0;
  LOCK();
  bVar9 = DAT_1800088d8 == 0;
  if (bVar9) {
    DAT_1800088d8 = 1;
  }
  UNLOCK();
  while (!bVar9) {
    Sleep((uint)(0x1f < uVar7));
    uVar7 = uVar7 + 1;
    LOCK();
    bVar9 = DAT_1800088d8 == 0;
    if (bVar9) {
      DAT_1800088d8 = 1;
    }
    UNLOCK();
  }
  if (DAT_1800088c0 == (HANDLE)0x0) {
    uVar8 = 2;
    goto LAB_180002fc7;
  }
  VirtualQuery(param_1,(PMEMORY_BASIC_INFORMATION)local_58,0x30);
  if ((((local_38 != 0x1000) || ((local_34 & 0xf0) == 0)) ||
      (VirtualQuery(FUN_1800015d0,(PMEMORY_BASIC_INFORMATION)local_58,0x30), local_38 != 0x1000)) ||
     ((local_34 & 0xf0) == 0)) {
    uVar8 = 7;
    goto LAB_180002fc7;
  }
  uVar2 = 0;
  if (DAT_1800088d4 != 0) {
    plVar6 = DAT_1800088c8;
    do {
      if (param_1 == (undefined8 *)*plVar6) {
        if (uVar2 != 0xffffffff) {
          uVar8 = 3;
          goto LAB_180002fc7;
        }
        break;
      }
      uVar2 = uVar2 + 1;
      plVar6 = plVar6 + 7;
    } while (uVar2 < DAT_1800088d4);
  }
  puVar3 = FUN_180001bc0(param_1);
  if (puVar3 != (undefined8 *)0x0) {
    plVar6 = (longlong *)puVar3[1];
    lVar1 = *plVar6;
    *(int *)(puVar3 + 2) = *(int *)(puVar3 + 2) + 1;
    puVar3[1] = lVar1;
    if (plVar6 != (longlong *)0x0) {
      local_58._8_8_ = FUN_1800015d0;
      local_58._0_8_ = param_1;
      local_58._16_8_ = plVar6;
      uVar4 = FUN_180003180((ulonglong *)local_58);
      if ((int)uVar4 == 0) {
        uVar8 = 8;
        FUN_180001e40(plVar6);
        goto LAB_180002fc7;
      }
      if (DAT_1800088c8 == (longlong *)0x0) {
        DAT_1800088d0 = 0x20;
        DAT_1800088c8 = HeapAlloc(DAT_1800088c0,0,0x700);
        if (DAT_1800088c8 != (longlong *)0x0) goto LAB_180002efc;
      }
      else {
        if (DAT_1800088d0 <= DAT_1800088d4) {
          plVar5 = HeapReAlloc(DAT_1800088c0,0,DAT_1800088c8,(ulonglong)(DAT_1800088d0 * 2) * 0x38);
          if (plVar5 == (longlong *)0x0) goto LAB_180002e88;
          DAT_1800088d0 = DAT_1800088d0 * 2;
          DAT_1800088c8 = plVar5;
        }
LAB_180002efc:
        uVar7 = (ulonglong)DAT_1800088d4;
        DAT_1800088d4 = DAT_1800088d4 + 1;
        plVar5 = DAT_1800088c8 + uVar7 * 7;
        if (plVar5 != (longlong *)0x0) {
          *(uint *)((longlong)plVar5 + 0x24) = *(uint *)((longlong)plVar5 + 0x24) & 0xfffffff0;
          *plVar5 = local_58._0_8_;
          plVar5[1] = local_40;
          plVar5[2] = local_58._16_8_;
          *(byte *)(plVar5 + 4) = (byte)local_38 & 1 | *(byte *)(plVar5 + 4) & 0xf8;
          *(uint *)((longlong)plVar5 + 0x24) = *(uint *)((longlong)plVar5 + 0x24) | local_34 & 0xf;
          plVar5[5] = local_30;
          plVar5[6] = local_28;
          if (local_38 == 0) {
            *(undefined4 *)(plVar5 + 3) = *(undefined4 *)param_1;
            *(undefined1 *)((longlong)plVar5 + 0x1c) = *(undefined1 *)((longlong)param_1 + 4);
            DAT_180008898 = (longlong *)local_58._16_8_;
          }
          else {
            *(undefined4 *)(plVar5 + 3) = *(undefined4 *)((longlong)param_1 + -5);
            *(undefined2 *)((longlong)plVar5 + 0x1c) = *(undefined2 *)((longlong)param_1 + -1);
            *(undefined1 *)((longlong)plVar5 + 0x1e) = *(undefined1 *)((longlong)param_1 + 1);
            DAT_180008898 = (longlong *)local_58._16_8_;
          }
          goto LAB_180002fc7;
        }
      }
LAB_180002e88:
      uVar8 = 9;
      FUN_180001e40(plVar6);
      goto LAB_180002fc7;
    }
  }
  uVar8 = 9;
LAB_180002fc7:
  LOCK();
  DAT_1800088d8 = 0;
  UNLOCK();
  return uVar8;
}



//==== 180003000 FUN_180003000 size=373

ulonglong FUN_180003000(longlong param_1)

{
  longlong *plVar1;
  ulonglong uVar2;
  HANDLE hThread;
  uint uVar3;
  ulonglong uVar4;
  DWORD *pDVar5;
  bool bVar6;
  DWORD *local_18;
  uint local_c;
  
  uVar4 = 0;
  LOCK();
  bVar6 = DAT_1800088d8 == 0;
  if (bVar6) {
    DAT_1800088d8 = 1;
  }
  UNLOCK();
  while (!bVar6) {
    Sleep((uint)(0x1f < uVar4));
    uVar4 = uVar4 + 1;
    LOCK();
    bVar6 = DAT_1800088d8 == 0;
    if (bVar6) {
      DAT_1800088d8 = 1;
    }
    UNLOCK();
  }
  if (DAT_1800088c0 == (HANDLE)0x0) {
    uVar4 = 2;
  }
  else if (param_1 == 0) {
    uVar4 = FUN_180002bc0(1);
    uVar4 = uVar4 & 0xffffffff;
  }
  else {
    uVar3 = 0;
    if (DAT_1800088d4 != 0) {
      plVar1 = DAT_1800088c8;
      do {
        if (param_1 == *plVar1) {
          if (uVar3 != 0xffffffff) {
            if ((*(byte *)(DAT_1800088c8 + (ulonglong)uVar3 * 7 + 4) & 2) == 0) {
              uVar2 = FUN_180002990((longlong *)&local_18,uVar3,1);
              uVar4 = uVar2 & 0xffffffff;
              if ((int)uVar2 == 0) {
                uVar4 = FUN_180002a90((ulonglong)uVar3,1);
                uVar4 = uVar4 & 0xffffffff;
                if (local_18 != (DWORD *)0x0) {
                  if (local_c != 0) {
                    uVar2 = (ulonglong)local_c;
                    pDVar5 = local_18;
                    do {
                      if ((*pDVar5 != 0) &&
                         (hThread = OpenThread(0x5a,0,*pDVar5), hThread != (HANDLE)0x0)) {
                        ResumeThread(hThread);
                        CloseHandle(hThread);
                      }
                      pDVar5 = pDVar5 + 1;
                      uVar2 = uVar2 - 1;
                    } while (uVar2 != 0);
                  }
                  HeapFree(DAT_1800088c0,0,local_18);
                }
              }
            }
            else {
              uVar4 = 5;
            }
            goto LAB_180003151;
          }
          break;
        }
        uVar3 = uVar3 + 1;
        plVar1 = plVar1 + 7;
      } while (uVar3 < DAT_1800088d4);
    }
    uVar4 = 4;
  }
LAB_180003151:
  LOCK();
  DAT_1800088d8 = 0;
  UNLOCK();
  return uVar4;
}



//==== 180003180 FUN_180003180 size=1078

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180003180(ulonglong *param_1)

{
  char cVar1;
  byte bVar2;
  undefined7 extraout_var;
  uint uVar3;
  ulonglong uVar4;
  longlong lVar5;
  ulonglong *puVar6;
  ulonglong uVar7;
  undefined8 *puVar8;
  ulonglong *puVar9;
  ulonglong *puVar10;
  ulonglong *puVar11;
  byte *pbVar12;
  char *pcVar13;
  uint uVar14;
  bool bVar15;
  undefined1 auStack_c8 [32];
  byte local_a8;
  byte local_a7;
  undefined2 local_a0;
  undefined4 uStack_9e;
  undefined2 uStack_9a;
  undefined4 uStack_98;
  undefined2 uStack_94;
  ulonglong local_90;
  ulonglong *local_88;
  undefined2 local_80;
  undefined4 local_7e;
  undefined2 local_7a;
  byte *local_78;
  _MEMORY_BASIC_INFORMATION local_70;
  ulonglong local_40 [2];
  ulonglong local_30;
  
  local_30 = DAT_180008000 ^ (ulonglong)auStack_c8;
  local_80 = 0x15ff;
  uVar7 = 0;
  local_7e = 2;
  local_7a = 0x8eb;
  local_a8 = 0;
  local_78 = (byte *)0x0;
  local_a0 = 0x25ff;
  bVar15 = false;
  uStack_9e = 0;
  uStack_9a = 0;
  uStack_98 = 0;
  uStack_94 = 0;
  local_90 = 0x25ff0e70;
  local_88 = (ulonglong *)0x0;
  local_a7 = 0;
  param_1[4] = 0;
  puVar10 = (ulonglong *)0x0;
  do {
    puVar9 = (ulonglong *)(uVar7 + *param_1);
    uVar7 = param_1[2];
    uVar3 = (uint)local_a8;
    bVar2 = FUN_180001ec0((byte *)puVar9,(byte *)&local_70);
    uVar4 = CONCAT71(extraout_var,bVar2) & 0xffffffff;
    uVar14 = (uint)CONCAT71(extraout_var,bVar2);
    if (((uint)local_70._33_4_ >> 0xc & 1) != 0) {
      return 0;
    }
    puVar6 = puVar10;
    if (local_a7 < 5) {
      if ((local_70.AllocationBase._5_1_ & 199) == 5) {
        puVar10 = puVar9;
        puVar11 = local_40;
        for (; uVar4 != 0; uVar4 = uVar4 - 1) {
          *(byte *)puVar11 = (byte)*puVar10;
          puVar10 = (ulonglong *)((longlong)puVar10 + 1);
          puVar11 = (ulonglong *)((longlong)puVar11 + 1);
        }
        *(uint *)((longlong)local_40 +
                 ((ulonglong)(byte)local_70.BaseAddress -
                 (ulonglong)((uint)local_70._33_4_ >> 2 & 0xf)) + -4) =
             ((int)puVar9 - (uVar3 + (int)uVar7)) + local_70._29_4_;
        puVar11 = local_40;
        if ((local_70.AllocationBase._3_1_ == 0xff) && (local_70.AllocationBase._7_1_ == '\x04')) {
          bVar15 = true;
        }
      }
      else if (local_70.AllocationBase._3_1_ == 0xe8) {
        puVar11 = (ulonglong *)&local_80;
        local_78 = (byte *)((longlong)puVar9 +
                           (ulonglong)(byte)local_70.BaseAddress + (longlong)(int)local_70._21_4_);
LAB_1800033d8:
        uVar14 = 0x10;
        puVar6 = puVar10;
      }
      else {
        puVar11 = puVar9;
        if ((local_70.AllocationBase._3_1_ & 0xfd) == 0xe9) {
          lVar5 = (longlong)(char)local_70._21_1_;
          if (local_70.AllocationBase._3_1_ != 0xeb) {
            lVar5 = (longlong)(int)local_70._21_4_;
          }
          puVar6 = (ulonglong *)((longlong)puVar9 + lVar5 + (ulonglong)(byte)local_70.BaseAddress);
          if ((puVar6 < (ulonglong *)*param_1) || ((ulonglong *)((longlong)*param_1 + 5U) <= puVar6)
             ) {
            bVar15 = puVar10 <= puVar9;
            uStack_9a = SUB82(puVar6,0);
            uStack_98 = (undefined4)((ulonglong)puVar6 >> 0x10);
            uStack_94 = (undefined2)((ulonglong)puVar6 >> 0x30);
            uVar14 = 0xe;
            puVar11 = (ulonglong *)&local_a0;
            puVar6 = puVar10;
          }
          else {
            if (puVar6 <= puVar10) {
              puVar6 = puVar10;
            }
          }
        }
        else if ((((local_70.AllocationBase._3_1_ & 0xf0) == 0x70) ||
                 ((local_70.AllocationBase._3_1_ & 0xfc) == 0xe0)) ||
                ((local_70.AllocationBase._4_1_ & 0xf0) == 0x80)) {
          if (((local_70.AllocationBase._3_1_ & 0xf0) == 0x70) ||
             (lVar5 = (longlong)(int)local_70._21_4_, (local_70.AllocationBase._3_1_ & 0xfc) == 0xe0
             )) {
            lVar5 = (longlong)(char)local_70._21_1_;
          }
          puVar6 = (ulonglong *)((longlong)puVar9 + lVar5 + (ulonglong)(byte)local_70.BaseAddress);
          if ((puVar6 < (ulonglong *)*param_1) || ((ulonglong *)((longlong)*param_1 + 5U) <= puVar6)
             ) {
            if ((local_70.AllocationBase._3_1_ & 0xfc) == 0xe0) {
              return 0;
            }
            bVar2 = local_70.AllocationBase._3_1_;
            if (local_70.AllocationBase._3_1_ == 0xf) {
              bVar2 = local_70.AllocationBase._4_1_;
            }
            local_88 = puVar6;
            puVar11 = &local_90;
            local_90 = CONCAT71(local_90._1_7_,bVar2) & 0xffffffffffffff0f ^ 0x71;
            goto LAB_1800033d8;
          }
          if (puVar6 <= puVar10) {
            puVar6 = puVar10;
          }
        }
        else if ((local_70.AllocationBase._3_1_ & 0xfe) == 0xc2) {
          bVar15 = puVar10 <= puVar9;
        }
      }
    }
    else {
      uStack_9a = SUB82(puVar9,0);
      uStack_98 = (undefined4)((ulonglong)puVar9 >> 0x10);
      uStack_94 = (undefined2)((ulonglong)puVar9 >> 0x30);
      uVar14 = 0xe;
      bVar15 = true;
      puVar11 = (ulonglong *)&local_a0;
    }
    if ((puVar9 < puVar6) && (uVar14 != (byte)local_70.BaseAddress)) {
      return 0;
    }
    if (0x32 < uVar14 + local_a8) {
      return 0;
    }
    if (7 < *(uint *)((longlong)param_1 + 0x24)) {
      return 0;
    }
    *(byte *)((ulonglong)*(uint *)((longlong)param_1 + 0x24) + 0x28 + (longlong)param_1) = local_a7;
    *(byte *)((ulonglong)*(uint *)((longlong)param_1 + 0x24) + 0x30 + (longlong)param_1) = local_a8;
    bVar2 = local_a8 + (char)uVar14;
    *(int *)((longlong)param_1 + 0x24) = *(int *)((longlong)param_1 + 0x24) + 1;
    pbVar12 = (byte *)((ulonglong)local_a8 + param_1[2]);
    for (uVar7 = (ulonglong)uVar14; uVar7 != 0; uVar7 = uVar7 - 1) {
      *pbVar12 = (byte)*puVar11;
      puVar11 = (ulonglong *)((longlong)puVar11 + 1);
      pbVar12 = pbVar12 + 1;
    }
    local_a7 = local_a7 + (byte)local_70.BaseAddress;
    uVar7 = (ulonglong)local_a7;
    puVar10 = puVar6;
    local_a8 = bVar2;
  } while (!bVar15);
  if (local_a7 < 5) {
    pcVar13 = (char *)(uVar7 + *param_1);
    cVar1 = *pcVar13;
    if (((cVar1 != '\0') && (cVar1 != -0x70)) && (cVar1 != -0x34)) {
LAB_180003482:
      if (local_a7 < 2) {
        if (((cVar1 != '\0') && (cVar1 != -0x70)) && (cVar1 != -0x34)) {
          return 0;
        }
        uVar7 = 1;
        if (1 < 2 - local_a7) {
          do {
            if (pcVar13[uVar7] != cVar1) {
              return 0;
            }
            uVar3 = (int)uVar7 + 1;
            uVar7 = (ulonglong)uVar3;
          } while (uVar3 < 2 - local_a7);
        }
      }
      VirtualQuery((LPCVOID)(*param_1 - 5),&local_70,0x30);
      if ((CONCAT31(local_70.State._1_3_,(undefined1)local_70.State) == 0x1000) &&
         ((local_70._33_4_ & 0xf0000000) != 0)) {
        cVar1 = *(char *)(*param_1 - 5);
        if ((cVar1 == '\0') || ((cVar1 == -0x70 || (cVar1 == -0x34)))) {
          uVar3 = 1;
          pcVar13 = (char *)(*param_1 - 4);
          do {
            if (*pcVar13 != cVar1) {
              return 0;
            }
            uVar3 = uVar3 + 1;
            pcVar13 = pcVar13 + 1;
          } while (uVar3 < 5);
          *(undefined4 *)(param_1 + 4) = 1;
          goto LAB_180003526;
        }
      }
      return 0;
    }
    uVar7 = 1;
    if (1 < 5 - local_a7) {
      do {
        if (pcVar13[uVar7] != cVar1) goto LAB_180003482;
        uVar3 = (int)uVar7 + 1;
        uVar7 = (ulonglong)uVar3;
      } while (uVar3 < 5 - local_a7);
    }
  }
LAB_180003526:
  uVar7 = param_1[1];
  uStack_9a = (undefined2)uVar7;
  uStack_98 = (undefined4)(uVar7 >> 0x10);
  uStack_94 = (undefined2)(uVar7 >> 0x30);
  puVar8 = (undefined8 *)((ulonglong)bVar2 + param_1[2]);
  param_1[3] = (ulonglong)puVar8;
  *puVar8 = CONCAT26(uStack_9a,CONCAT42(uStack_9e,local_a0));
  *(undefined4 *)(puVar8 + 1) = uStack_98;
  *(undefined2 *)((longlong)puVar8 + 0xc) = uStack_94;
  return 1;
}



//==== 1800035d0 __security_check_cookie size=30

/* WARNING: This is an inlined function */

void __cdecl __security_check_cookie(uintptr_t _StackCookie)

{
  if ((_StackCookie == DAT_180008000) && ((short)(_StackCookie >> 0x30) == 0)) {
    return;
  }
  FUN_180003978();
  return;
}



//==== 1800035f0 FUN_1800035f0 size=80

ulonglong FUN_1800035f0(undefined8 param_1,int param_2,longlong param_3)

{
  byte bVar1;
  undefined1 uVar2;
  ulonglong uVar3;
  undefined7 extraout_var;
  
  if (param_2 == 0) {
    uVar2 = FUN_180003758(CONCAT71((int7)((ulonglong)param_1 >> 8),param_3 != 0));
    return CONCAT71(extraout_var,uVar2);
  }
  if (param_2 == 1) {
    uVar3 = FUN_180003640(param_1,param_3);
    return uVar3;
  }
  if (param_2 == 2) {
    bVar1 = FUN_180003c38();
  }
  else {
    if (param_2 != 3) {
      return 1;
    }
    bVar1 = FUN_180003c60();
  }
  return (ulonglong)bVar1;
}



//==== 180003640 FUN_180003640 size=276

undefined8 FUN_180003640(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong *plVar7;
  ulonglong uVar8;
  
  lVar4 = FUN_180003d1c(0);
  if ((char)lVar4 != '\0') {
    uVar5 = __scrt_acquire_startup_lock();
    bVar1 = true;
    if (DAT_180008838 != 0) {
                    /* WARNING: Subroutine does not return */
      FUN_180003ee0(7);
    }
    DAT_180008838 = 1;
    bVar2 = FUN_180003c20();
    if (bVar2) {
      FUN_18000402c();
      FUN_180003b70();
      FUN_180003b94();
      iVar3 = _initterm_e(&DAT_1800052c8,&DAT_1800052d0);
      if ((iVar3 == 0) && (uVar6 = __scrt_dllmain_after_initialize_c(), (char)uVar6 != '\0')) {
        _initterm(&DAT_1800052b8,&DAT_1800052c0);
        DAT_180008838 = 2;
        bVar1 = false;
      }
    }
    __scrt_release_startup_lock((char)uVar5);
    if (!bVar1) {
      plVar7 = (longlong *)FUN_180003ecc();
      if ((*plVar7 != 0) && (uVar8 = FUN_180003de4((longlong)plVar7), (char)uVar8 != '\0')) {
        (*(code *)PTR__guard_dispatch_icall_180005290)(param_1,2,param_2);
      }
      DAT_1800082a0 = DAT_1800082a0 + 1;
      return 1;
    }
  }
  return 0;
}



//==== 180003758 FUN_180003758 size=128

undefined1 FUN_180003758(undefined8 param_1)

{
  undefined1 uVar1;
  undefined8 uVar2;
  undefined7 uVar3;
  
  uVar1 = (undefined1)param_1;
  if (DAT_1800082a0 < 1) {
    uVar1 = 0;
  }
  else {
    DAT_1800082a0 = DAT_1800082a0 + -1;
    uVar2 = __scrt_acquire_startup_lock();
    if (DAT_180008838 != 2) {
                    /* WARNING: Subroutine does not return */
      FUN_180003ee0(7);
    }
    __scrt_dllmain_uninitialize_c();
    FUN_180003b80();
    FUN_180004068();
    DAT_180008838 = 0;
    uVar3 = (undefined7)((ulonglong)param_1 >> 8);
    __scrt_release_startup_lock((char)uVar2);
    uVar1 = __scrt_uninitialize_crt(CONCAT71(uVar3,uVar1),'\0');
    FUN_180003d08();
  }
  return uVar1;
}



//==== 1800037dc FUN_1800037dc size=290

ulonglong FUN_1800037dc(HMODULE param_1,int param_2,longlong param_3)

{
  uint uVar1;
  ulonglong uVar2;
  HMODULE pHVar3;
  int iVar4;
  
  if ((param_2 == 0) && (DAT_1800082a0 < 1)) {
    return 0;
  }
  if (param_2 - 1U < 2) {
    if (DAT_180005310 == 0) {
      iVar4 = 1;
    }
    else {
      iVar4 = (*(code *)PTR__guard_dispatch_icall_180005290)();
    }
    uVar1 = 0;
    if (iVar4 == 0) goto LAB_1800038ec;
    uVar2 = FUN_1800035f0(param_1,param_2,param_3);
    uVar1 = 0;
    if ((int)uVar2 == 0) goto LAB_1800038ec;
  }
  uVar1 = FUN_180001a40(param_1,param_2);
  if ((param_2 == 1) && (uVar1 == 0)) {
    pHVar3 = param_1;
    FUN_180001a40(param_1,0);
    FUN_180003758(CONCAT71((int7)((ulonglong)pHVar3 >> 8),param_3 != 0));
    if (DAT_180005310 != 0) {
      (*(code *)PTR__guard_dispatch_icall_180005290)(param_1,0,param_3);
    }
  }
  if ((param_2 == 0) || (param_2 == 3)) {
    uVar2 = FUN_1800035f0(param_1,param_2,param_3);
    uVar1 = 0;
    if ((int)uVar2 != 0) {
      if (DAT_180005310 == 0) {
        uVar1 = 1;
      }
      else {
        uVar1 = (*(code *)PTR__guard_dispatch_icall_180005290)(param_1,param_2,param_3);
      }
    }
  }
LAB_1800038ec:
  return (ulonglong)uVar1;
}



//==== 180003904 entry size=61

void entry(HMODULE param_1,int param_2,longlong param_3)

{
  if (param_2 == 1) {
    FUN_180003ac0();
  }
  FUN_1800037dc(param_1,param_2,param_3);
  return;
}



//==== 180003944 __raise_securityfailure size=52

/* Library Function - Single Match
    __raise_securityfailure
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __raise_securityfailure(_EXCEPTION_POINTERS *param_1)

{
  HANDLE pvVar1;
  
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  UnhandledExceptionFilter(param_1);
  pvVar1 = GetCurrentProcess();
                    /* WARNING: Could not recover jumptable at 0x000180003971. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  TerminateProcess(pvVar1,0xc0000409);
  return;
}



//==== 180003978 FUN_180003978 size=211

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180003978(void)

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
  *(undefined8 *)(puVar3 + -8) = 0x1800039a3;
  FUN_180003a4c((PCONTEXT)&DAT_180008350);
  _DAT_1800082c0 = *(undefined8 *)(puVar3 + 0x38);
  _DAT_1800083e8 = puVar3 + 0x40;
  _DAT_1800083d0 = *(undefined8 *)(puVar3 + 0x40);
  _DAT_1800082b0 = 0xc0000409;
  _DAT_1800082b4 = 1;
  _DAT_1800082c8 = 1;
  DAT_1800082d0 = 2;
  *(undefined8 *)(puVar3 + 0x20) = DAT_180008000;
  *(undefined8 *)(puVar3 + 0x28) = DAT_180008040;
  *(undefined8 *)(puVar3 + -8) = 0x180003a45;
  DAT_180008448 = _DAT_1800082c0;
  __raise_securityfailure((_EXCEPTION_POINTERS *)&PTR_DAT_180005318);
  return;
}



//==== 180003a4c FUN_180003a4c size=116

void FUN_180003a4c(PCONTEXT param_1)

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



//==== 180003ac0 FUN_180003ac0 size=175

void FUN_180003ac0(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_180008000 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_180008000 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_180008000 == 0x2b992ddfa232) {
      DAT_180008000 = 0x2b992ddfa233;
    }
  }
  DAT_180008040 = ~DAT_180008000;
  return;
}



//==== 180003b70 FUN_180003b70 size=14

void FUN_180003b70(void)

{
                    /* WARNING: Could not recover jumptable at 0x000180003b77. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_180008820);
  return;
}



//==== 180003b80 FUN_180003b80 size=12

void FUN_180003b80(void)

{
  __std_type_info_destroy_list(&DAT_180008820);
  return;
}



//==== 180003b8c FUN_180003b8c size=8

undefined * FUN_180003b8c(void)

{
  return &DAT_180008830;
}



//==== 180003b94 FUN_180003b94 size=27

void FUN_180003b94(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_180001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_180003b8c();
  *puVar1 = *puVar1 | 2;
  return;
}



//==== 180003bb0 __scrt_acquire_startup_lock size=57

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
LAB_180003bde:
    uVar2 = uVar2 & 0xffffffffffffff00;
  }
  else {
    do {
      uVar2 = 0;
      LOCK();
      bVar1 = DAT_180008840 == 0;
      if (bVar1) {
        DAT_180008840 = *(ulonglong *)((longlong)Self + 8);
      }
      else {
        uVar2 = DAT_180008840;
      }
      UNLOCK();
      if (bVar1) goto LAB_180003bde;
    } while (*(ulonglong *)((longlong)Self + 8) != uVar2);
    uVar2 = CONCAT71((int7)(uVar2 >> 8),1);
  }
  return uVar2;
}



//==== 180003bec __scrt_dllmain_after_initialize_c size=52

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  ulonglong uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar3 = FUN_180004340();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = FUN_1800040a8();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



//==== 180003c20 FUN_180003c20 size=21

bool FUN_180003c20(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_180003d58(0);
  return (char)uVar1 != '\0';
}



//==== 180003c38 FUN_180003c38 size=40

undefined1 FUN_180003c38(void)

{
  char cVar1;
  
  cVar1 = FUN_1800043a4();
  if (cVar1 != '\0') {
    cVar1 = FUN_1800043a4();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_1800043a4();
  }
  return 0;
}



//==== 180003c60 FUN_180003c60 size=21

undefined1 FUN_180003c60(void)

{
  FUN_1800043a4();
  FUN_1800043a4();
  return 1;
}



//==== 180003c78 __scrt_dllmain_exception_filter size=96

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
    (*(code *)PTR__guard_dispatch_icall_180005290)(param_1,0,param_3);
  }
  _seh_filter_dll(param_5,param_6);
  return;
}



//==== 180003cd8 __scrt_dllmain_uninitialize_c size=48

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
    _execute_onexit_table(&DAT_180008850);
    return;
  }
  uVar2 = FUN_1800043a8();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}



//==== 180003d08 FUN_180003d08 size=20

void FUN_180003d08(void)

{
  FUN_1800043a4();
  FUN_1800043a4();
  return;
}



//==== 180003d1c FUN_180003d1c size=58

longlong FUN_180003d1c(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_180008848 = 1;
  }
  FUN_1800040a8();
  cVar1 = FUN_1800043a4();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_1800043a4();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_1800043a4();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}



//==== 180003d58 FUN_180003d58 size=138

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_180003d58(uint param_1)

{
  bool bVar1;
  ulonglong in_RAX;
  undefined7 extraout_var;
  
  if (DAT_180008849 == '\0') {
    if (1 < param_1) {
                    /* WARNING: Subroutine does not return */
      FUN_180003ee0(5);
    }
    bVar1 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar1) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      _DAT_180008850 = _DAT_180005330;
      uRam0000000180008858 = _UNK_180005338;
      _DAT_180008860 = 0xffffffffffffffff;
      _DAT_180008868 = _DAT_180005330;
      uRam0000000180008870 = _UNK_180005338;
      _DAT_180008878 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_180008850);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_180008868), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_180008849 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}



//==== 180003de4 FUN_180003de4 size=150

ulonglong FUN_180003de4(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  longlong lVar3;
  longlong lVar4;
  
  uVar1 = 0x5a4d;
  if (IMAGE_DOS_HEADER_180000000.e_magic == (char  [2])0x5a4d) {
    lVar3 = (longlong)(int)IMAGE_DOS_HEADER_180000000.e_lfanew;
    if ((*(int *)(lVar3 + 0x180000000) == 0x4550) &&
       (uVar1 = 0x20b,
       *(short *)((longlong)IMAGE_DOS_HEADER_180000000.e_res_4_ + lVar3 + -4) == 0x20b)) {
      lVar4 = (ulonglong)*(ushort *)((longlong)IMAGE_DOS_HEADER_180000000.e_res_4_ + lVar3 + -8) +
              0x18 + lVar3 + 0x180000000;
      uVar1 = (ulonglong)*(ushort *)(IMAGE_DOS_HEADER_180000000.e_magic + lVar3 + 6);
      lVar3 = lVar4 + uVar1 * 0x28;
      for (; lVar4 != lVar3; lVar4 = lVar4 + 0x28) {
        if (((ulonglong)*(uint *)(lVar4 + 0xc) <= param_1 - 0x180000000U) &&
           (uVar1 = (ulonglong)(*(int *)(lVar4 + 8) + *(uint *)(lVar4 + 0xc)),
           param_1 - 0x180000000U < uVar1)) goto LAB_180003e5a;
      }
      lVar4 = 0;
LAB_180003e5a:
      if (lVar4 == 0) {
        return uVar1 & 0xffffffffffffff00;
      }
      uVar2 = (uint7)(uVar1 >> 8);
      if (*(int *)(lVar4 + 0x24) < 0) {
        return (ulonglong)uVar2 << 8;
      }
      return CONCAT71(uVar2,1);
    }
  }
  return uVar1 & 0xffffffffffffff00;
}



//==== 180003e7c __scrt_release_startup_lock size=36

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
    DAT_180008840 = 0;
    UNLOCK();
  }
  return;
}



//==== 180003ea0 __scrt_uninitialize_crt size=41

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_180008848 == '\0') || (param_2 == '\0')) {
    FUN_1800043a4();
    FUN_1800043a4();
  }
  return 1;
}



//==== 180003ecc FUN_180003ecc size=8

undefined * FUN_180003ecc(void)

{
  return &DAT_1800088f0;
}



//==== 180003ed4 FUN_180003ed4 size=11

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180003ed4(void)

{
  _DAT_180008880 = 0;
  return;
}



//==== 180003ee0 FUN_180003ee0 size=331

void FUN_180003ee0(undefined4 param_1)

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
  *(undefined8 *)(puVar4 + -8) = 0x180003f14;
  FUN_180003ed4();
  *(undefined8 *)(puVar4 + -8) = 0x180003f25;
  memset(local_4d8,0,0x4d0);
  *(undefined8 *)(puVar4 + -8) = 0x180003f2f;
  RtlCaptureContext(local_4d8);
  *(undefined8 *)(puVar4 + -8) = 0x180003f49;
  FunctionEntry = RtlLookupFunctionEntry(local_3e0,&local_res10,(PUNWIND_HISTORY_TABLE)0x0);
  if (FunctionEntry != (PRUNTIME_FUNCTION)0x0) {
    *(undefined8 *)(puVar4 + 0x38) = 0;
    *(undefined1 **)(puVar4 + 0x30) = local_res18;
    *(undefined1 **)(puVar4 + 0x28) = local_res20;
    *(undefined1 **)(puVar4 + 0x20) = local_4d8;
    *(undefined8 *)(puVar4 + -8) = 0x180003f8d;
    RtlVirtualUnwind(0,local_res10,local_3e0,FunctionEntry,*(PCONTEXT *)(puVar4 + 0x20),
                     *(PVOID **)(puVar4 + 0x28),*(PDWORD64 *)(puVar4 + 0x30),
                     *(PKNONVOLATILE_CONTEXT_POINTERS *)(puVar4 + 0x38));
  }
  local_440 = local_res18 + -0x10;
  *(undefined8 *)(puVar4 + -8) = 0x180003fbf;
  memset(puVar4 + 0x50,0,0x98);
  *(undefined8 *)(puVar4 + 0x60) = unaff_retaddr;
  *(undefined4 *)(puVar4 + 0x50) = 0x40000015;
  *(undefined4 *)(puVar4 + 0x54) = 1;
  *(undefined8 *)(puVar4 + -8) = 0x180003fe1;
  BVar2 = IsDebuggerPresent();
  *(undefined1 **)(puVar4 + 0x40) = puVar4 + 0x50;
  *(undefined1 **)(puVar4 + 0x48) = local_4d8;
  *(undefined8 *)(puVar4 + -8) = 0x180003ffe;
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  *(undefined8 *)(puVar4 + -8) = 0x180004009;
  LVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(puVar4 + 0x40));
  if ((LVar3 == 0) && (BVar2 != 1)) {
    *(undefined8 *)(puVar4 + -8) = 0x18000401a;
    FUN_180003ed4();
  }
  return;
}



//==== 18000402c FUN_18000402c size=60

void FUN_18000402c(void)

{
  longlong *plVar1;
  
  for (plVar1 = &DAT_180006258; plVar1 < &DAT_180006258; plVar1 = plVar1 + 1) {
    if (*plVar1 != 0) {
      (*(code *)PTR__guard_dispatch_icall_180005290)();
    }
  }
  return;
}



//==== 180004068 FUN_180004068 size=60

void FUN_180004068(void)

{
  longlong *plVar1;
  
  for (plVar1 = &DAT_180006268; plVar1 < &DAT_180006268; plVar1 = plVar1 + 1) {
    if (*plVar1 != 0) {
      (*(code *)PTR__guard_dispatch_icall_180005290)();
    }
  }
  return;
}



//==== 1800040a4 _guard_check_icall size=3

void _guard_check_icall(void)

{
  return;
}



//==== 1800040a8 FUN_1800040a8 size=661

/* WARNING: Removing unreachable block (ram,0x000180004199) */
/* WARNING: Removing unreachable block (ram,0x000180004189) */
/* WARNING: Removing unreachable block (ram,0x000180004164) */
/* WARNING: Removing unreachable block (ram,0x0001800040e2) */
/* WARNING: Removing unreachable block (ram,0x0001800040c0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1800040a8(void)

{
  int *piVar1;
  uint *puVar2;
  int *piVar3;
  longlong lVar4;
  uint uVar5;
  byte bVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  ulonglong in_XCR0;
  
  piVar1 = (int *)cpuid_basic_info(0);
  puVar2 = (uint *)cpuid_Version_info(1);
  uVar5 = puVar2[3];
  if ((piVar1[2] == 0x49656e69 && piVar1[3] == 0x6c65746e) && piVar1[1] == 0x756e6547) {
    uVar8 = *puVar2 & 0xfff3ff0;
    _DAT_180008060 = 0x8000;
    _DAT_180008068 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_180008888 = DAT_180008888 | 1;
    }
  }
  uVar8 = 0;
  uVar10 = 0;
  uVar11 = 0;
  uVar12 = 0;
  if (6 < *piVar1) {
    piVar3 = (int *)cpuid_Extended_Feature_Enumeration_info(7);
    uVar8 = piVar3[1];
    uVar10 = piVar3[2];
    if ((uVar8 >> 9 & 1) != 0) {
      DAT_180008888 = DAT_180008888 | 2;
    }
    if (0 < *piVar3) {
      lVar4 = cpuid_Extended_Feature_Enumeration_info(7);
      uVar11 = *(uint *)(lVar4 + 8);
    }
    if (0x23 < *piVar1) {
      lVar4 = cpuid(0x24);
      uVar12 = *(uint *)(lVar4 + 4);
    }
  }
  _DAT_180008058 = 1;
  DAT_18000805c = 2;
  uVar9 = DAT_180008050 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_180008058 = 2;
    DAT_18000805c = 6;
    uVar9 = DAT_180008050 & 0xffffffffffffffee;
  }
  DAT_180008050 = uVar9;
  if ((uVar5 >> 0x1b & 1) == 0) {
    return 0;
  }
  uVar9 = xinuse(0);
  uVar9 = in_XCR0 & uVar9 & 0xffffffff;
  if (((uVar5 >> 0x1c & 1) == 0) || (bVar6 = (byte)uVar9, (bVar6 & 6) != 6)) goto LAB_18000430a;
  _DAT_180008058 = 3;
  uVar7 = DAT_180008050;
  uVar5 = DAT_18000805c | 8;
  if ((uVar8 & 0x20) == 0) {
LAB_1800042a0:
    DAT_18000805c = uVar5;
    DAT_180008050 = uVar7;
    uVar7 = DAT_180008050;
    uVar5 = DAT_18000805c;
  }
  else {
    _DAT_180008058 = 5;
    uVar7 = DAT_180008050 & 0xfffffffffffffffd;
    uVar5 = DAT_18000805c | 0x28;
    if ((uVar8 & 0xd0030000) == 0xd0030000) {
      if ((bVar6 & 0xe0) != 0xe0) goto LAB_1800042a0;
      DAT_18000805c = DAT_18000805c | 0x68;
      _DAT_180008058 = 6;
      uVar7 = DAT_180008050 & 0xffffffffffffffd9;
      uVar5 = DAT_18000805c;
    }
  }
  DAT_18000805c = uVar5;
  DAT_180008050 = uVar7;
  if ((uVar10 >> 0x17 & 1) != 0) {
    DAT_180008050 = DAT_180008050 & 0xfffffffffeffffff;
  }
  if (((uVar11 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
    _DAT_180008884 = uVar12 & 0x400ff;
    DAT_180008050 = ~((ulonglong)(uVar12 >> 0x10 & 6) | 0x1000029) & DAT_180008050;
    if (1 < (byte)_DAT_180008884) {
      DAT_180008050 = DAT_180008050 & 0xffffffffffffffbf;
    }
  }
LAB_18000430a:
  if (((uVar11 >> 0x15 & 1) != 0) && ((uVar9 >> 0x13 & 1) != 0)) {
    DAT_180008050 = DAT_180008050 & 0xffffffffffffff7f;
  }
  return 0;
}



//==== 180004340 FUN_180004340 size=6

undefined8 FUN_180004340(void)

{
  return 1;
}



//==== 180004348 __scrt_is_ucrt_dll_in_use size=12

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_180008070 != 0;
}



//==== 1800043a4 FUN_1800043a4 size=3

undefined1 FUN_1800043a4(void)

{
  return 1;
}



//==== 1800043a8 FUN_1800043a8 size=3

undefined8 FUN_1800043a8(void)

{
  return 0;
}



//==== 1800043ac FUN_1800043ac size=29

undefined8 FUN_1800043ac(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  FUN_1800043cc(param_2,param_4);
  return 1;
}



//==== 1800043cc FUN_1800043cc size=96

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_1800043cc(undefined8 param_1,longlong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  uVar2 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8);
  uVar1 = *(ulonglong *)(param_2 + 8);
  if ((*(byte *)(uVar2 + 3 + uVar1) & 0xf) != 0) {
    uVar1 = (ulonglong)*(byte *)(uVar2 + 3 + uVar1) & 0xfffffff0;
  }
  return uVar1;
}



//==== 180004450 _guard_dispatch_icall size=2

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000180004450. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}



//==== 180004476 FUN_180004476 size=22

void FUN_180004476(undefined8 param_1,longlong param_2)

{
  __scrt_release_startup_lock(*(char *)(param_2 + 0x40));
  return;
}



//==== 18000448d FUN_18000448d size=24

void FUN_18000448d(undefined8 param_1,longlong param_2)

{
  __scrt_release_startup_lock(*(char *)(param_2 + 0x20));
  return;
}



//==== 1800044a6 FUN_1800044a6 size=19

void FUN_1800044a6(void)

{
  FUN_180003d08();
  return;
}



//==== 1800044ba FUN_1800044ba size=53

void FUN_1800044ba(undefined8 *param_1,longlong param_2)

{
  __scrt_dllmain_exception_filter
            (*(undefined8 *)(param_2 + 0x60),*(int *)(param_2 + 0x68),
             *(undefined8 *)(param_2 + 0x70),FUN_1800035f0,*(undefined4 *)*param_1,param_1);
  return;
}



//==== 1800044f0 FUN_1800044f0 size=23

bool FUN_1800044f0(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}


