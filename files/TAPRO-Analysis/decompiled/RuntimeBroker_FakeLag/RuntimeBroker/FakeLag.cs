using System;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Security.Principal;
using System.Threading;

namespace FakeLagConsole
{
	// Token: 0x02000002 RID: 2
	public static class FakeLag
	{
		// Token: 0x06000001 RID: 1
		[DllImport("kernel32.dll", CharSet = CharSet.Auto, SetLastError = true)]
		private static extern IntPtr LoadLibrary(string lpFileName);

		// Token: 0x06000002 RID: 2
		[DllImport("user32.dll")]
		private static extern short GetAsyncKeyState(int vKey);

		// Token: 0x06000003 RID: 3
		[DllImport("WinDivert.dll", CallingConvention = CallingConvention.Cdecl)]
		public static extern IntPtr WinDivertOpen(string filter, int layer, short priority, ulong flags);

		// Token: 0x06000004 RID: 4
		[DllImport("WinDivert.dll", CallingConvention = CallingConvention.Cdecl)]
		public static extern bool WinDivertClose(IntPtr handle);

		// Token: 0x06000005 RID: 5
		[DllImport("WinDivert.dll", CallingConvention = CallingConvention.Cdecl)]
		public static extern bool WinDivertRecv(IntPtr handle, byte[] pPacket, int packetLen, int flags, IntPtr pAddr, ref int readLen);

		// Token: 0x06000006 RID: 6
		[DllImport("WinDivert.dll", CallingConvention = CallingConvention.Cdecl)]
		public static extern bool WinDivertSend(IntPtr handle, byte[] pPacket, int packetLen, int flags, IntPtr pAddr);

		// Token: 0x17000001 RID: 1
		// (get) Token: 0x06000007 RID: 7 RVA: 0x00002048 File Offset: 0x00000248
		public static bool IsRunning
		{
			get
			{
				return FakeLag.isRunning;
			}
		}

		// Token: 0x06000008 RID: 8 RVA: 0x00002050 File Offset: 0x00000250
		private static bool IsAdmin()
		{
			bool flag;
			try
			{
				using (WindowsIdentity current = WindowsIdentity.GetCurrent())
				{
					flag = new WindowsPrincipal(current).IsInRole(WindowsBuiltInRole.Administrator);
				}
			}
			catch
			{
				flag = false;
			}
			return flag;
		}

		// Token: 0x06000009 RID: 9 RVA: 0x000020A4 File Offset: 0x000002A4
		public static bool IsButtonDown()
		{
			return ((int)FakeLag.GetAsyncKeyState(1) & 32768) != 0;
		}

		// Token: 0x0600000A RID: 10 RVA: 0x000020B8 File Offset: 0x000002B8
		private static void ExtractResourceIfMissing(string fileName, string destPath)
		{
			if (File.Exists(destPath))
			{
				return;
			}
			if (!Directory.Exists(FakeLag.CacheFolder))
			{
				Directory.CreateDirectory(FakeLag.CacheFolder);
			}
			Assembly executingAssembly = Assembly.GetExecutingAssembly();
			string text = executingAssembly.GetManifestResourceNames().FirstOrDefault<string>((string n) => n.EndsWith(fileName, StringComparison.OrdinalIgnoreCase));
			if (text == null)
			{
				return;
			}
			using (Stream manifestResourceStream = executingAssembly.GetManifestResourceStream(text))
			{
				using (FileStream fileStream = new FileStream(destPath, FileMode.Create, FileAccess.Write))
				{
					manifestResourceStream.CopyTo(fileStream);
				}
			}
		}

		// Token: 0x0600000B RID: 11 RVA: 0x00002164 File Offset: 0x00000364
		private static bool LoadWinDivertDll()
		{
			if (FakeLag.dllLoaded)
			{
				return true;
			}
			bool flag;
			try
			{
				FakeLag.ExtractResourceIfMissing("WinDivert.dll", FakeLag.DllPath);
				FakeLag.ExtractResourceIfMissing("WinDivert64.sys", FakeLag.SysPath);
				if (FakeLag.LoadLibrary(FakeLag.DllPath) == IntPtr.Zero)
				{
					flag = false;
				}
				else
				{
					FakeLag.dllLoaded = true;
					flag = true;
				}
			}
			catch
			{
				flag = false;
			}
			return flag;
		}

		// Token: 0x0600000C RID: 12 RVA: 0x000021D4 File Offset: 0x000003D4
		public static bool Start()
		{
			object obj = FakeLag.lockObj;
			bool flag2;
			lock (obj)
			{
				if (FakeLag.isRunning)
				{
					flag2 = true;
				}
				else if (!FakeLag.IsAdmin())
				{
					flag2 = false;
				}
				else if (!FakeLag.LoadWinDivertDll())
				{
					flag2 = false;
				}
				else
				{
					try
					{
						string text = "false";
						string text2 = "(udp.SrcPort >= 10011 and udp.SrcPort <= 10019) and ip and ip.Protocol == 17 and ip.Length >= 52 and ip.Length <= 1491 and not udp.SrcPort == 123 and not udp.SrcPort == 1900";
						FakeLag.handle = FakeLag.WinDivertOpen(text, 0, 0, 0UL);
						if (FakeLag.handle == IntPtr.Zero)
						{
							flag2 = false;
						}
						else
						{
							FakeLag.WinDivertClose(FakeLag.handle);
							FakeLag.handle = IntPtr.Zero;
							FakeLag.handle = FakeLag.WinDivertOpen(text2, 0, 0, 0UL);
							if (FakeLag.handle == IntPtr.Zero)
							{
								flag2 = false;
							}
							else
							{
								FakeLag.isRunning = true;
								FakeLag.recvThread = new Thread(new ThreadStart(FakeLag.Run))
								{
									IsBackground = true,
									Priority = ThreadPriority.Highest
								};
								FakeLag.recvThread.Start();
								flag2 = true;
							}
						}
					}
					catch
					{
						FakeLag.Stop();
						flag2 = false;
					}
				}
			}
			return flag2;
		}

		// Token: 0x0600000D RID: 13 RVA: 0x000022F0 File Offset: 0x000004F0
		public static void Stop()
		{
			object obj = FakeLag.lockObj;
			lock (obj)
			{
				if (FakeLag.isRunning || !(FakeLag.handle == IntPtr.Zero) || FakeLag.recvThread != null)
				{
					FakeLag.isRunning = false;
					IntPtr intPtr = FakeLag.handle;
					FakeLag.handle = IntPtr.Zero;
					if (intPtr != IntPtr.Zero)
					{
						FakeLag.WinDivertClose(intPtr);
					}
					if (FakeLag.recvThread != null)
					{
						try
						{
							FakeLag.recvThread.Join(1000);
						}
						catch
						{
						}
						FakeLag.recvThread = null;
					}
				}
			}
		}

		// Token: 0x0600000E RID: 14 RVA: 0x000023A4 File Offset: 0x000005A4
		private static void Run()
		{
			byte[] array = new byte[65535];
			IntPtr intPtr = Marshal.AllocHGlobal(64);
			int num = 0;
			try
			{
				while (FakeLag.isRunning)
				{
					IntPtr intPtr2 = FakeLag.handle;
					if (intPtr2 == IntPtr.Zero)
					{
						break;
					}
					if (!FakeLag.WinDivertRecv(intPtr2, array, array.Length, 0, intPtr, ref num))
					{
						if (!FakeLag.isRunning)
						{
							break;
						}
						Thread.SpinWait(100);
					}
					else
					{
						int num2 = 1000;
						while (num2 > 0 && FakeLag.isRunning && FakeLag.IsButtonDown())
						{
							int num3 = Math.Min(num2, 5);
							Thread.Sleep(num3);
							num2 -= num3;
						}
						IntPtr intPtr3 = FakeLag.handle;
						if (intPtr3 != IntPtr.Zero && FakeLag.isRunning)
						{
							FakeLag.WinDivertSend(intPtr3, array, num, 0, intPtr);
						}
					}
				}
			}
			finally
			{
				Marshal.FreeHGlobal(intPtr);
			}
		}

		// Token: 0x04000001 RID: 1
		private const string DllName = "WinDivert.dll";

		// Token: 0x04000002 RID: 2
		private const string SysName = "WinDivert64.sys";

		// Token: 0x04000003 RID: 3
		private const int HoldButton = 1;

		// Token: 0x04000004 RID: 4
		private const int LagMilliseconds = 1000;

		// Token: 0x04000005 RID: 5
		private static readonly string CacheFolder = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "StrikeHub", "FakeLagCache");

		// Token: 0x04000006 RID: 6
		private static readonly string DllPath = Path.Combine(FakeLag.CacheFolder, "WinDivert.dll");

		// Token: 0x04000007 RID: 7
		private static readonly string SysPath = Path.Combine(FakeLag.CacheFolder, "WinDivert64.sys");

		// Token: 0x04000008 RID: 8
		private static IntPtr handle = IntPtr.Zero;

		// Token: 0x04000009 RID: 9
		private static Thread recvThread;

		// Token: 0x0400000A RID: 10
		private static bool isRunning = false;

		// Token: 0x0400000B RID: 11
		private static bool dllLoaded = false;

		// Token: 0x0400000C RID: 12
		private static readonly object lockObj = new object();
	}
}
