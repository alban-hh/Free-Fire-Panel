using System;
using System.Runtime.InteropServices;
using System.Threading;

namespace FakeLagConsole
{
	// Token: 0x02000003 RID: 3
	internal class Program
	{
		// Token: 0x06000010 RID: 16
		[DllImport("kernel32.dll")]
		private static extern IntPtr GetConsoleWindow();

		// Token: 0x06000011 RID: 17
		[DllImport("kernel32.dll")]
		private static extern bool FreeConsole();

		// Token: 0x06000012 RID: 18
		[DllImport("user32.dll")]
		private static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);

		// Token: 0x06000013 RID: 19
		[DllImport("user32.dll")]
		private static extern int GetWindowLong(IntPtr hWnd, int nIndex);

		// Token: 0x06000014 RID: 20
		[DllImport("user32.dll")]
		private static extern int SetWindowLong(IntPtr hWnd, int nIndex, int dwNewLong);

		// Token: 0x06000015 RID: 21
		[DllImport("user32.dll")]
		private static extern bool SetWindowPos(IntPtr hWnd, IntPtr hWndAfter, int X, int Y, int cx, int cy, uint flags);

		// Token: 0x06000016 RID: 22 RVA: 0x000024F4 File Offset: 0x000006F4
		private static void Main(string[] args)
		{
			try
			{
				Program.FreeConsole();
				IntPtr consoleWindow = Program.GetConsoleWindow();
				if (consoleWindow != IntPtr.Zero)
				{
					int num = Program.GetWindowLong(consoleWindow, -20);
					num |= 128;
					num &= -262145;
					Program.SetWindowLong(consoleWindow, -20, num);
					Program.SetWindowPos(consoleWindow, IntPtr.Zero, 0, 0, 0, 0, 23U);
					Program.ShowWindow(consoleWindow, 0);
				}
			}
			catch
			{
			}
			bool flag = false;
			for (;;)
			{
				bool flag2 = FakeLag.IsButtonDown();
				if (flag2 && !flag)
				{
					FakeLag.Start();
				}
				else if (!flag2 && flag)
				{
					FakeLag.Stop();
				}
				flag = flag2;
				Thread.Sleep(15);
			}
		}

		// Token: 0x0400000D RID: 13
		private const int SW_HIDE = 0;

		// Token: 0x0400000E RID: 14
		private const int GWL_EXSTYLE = -20;

		// Token: 0x0400000F RID: 15
		private const int WS_EX_TOOLWINDOW = 128;

		// Token: 0x04000010 RID: 16
		private const int WS_EX_APPWINDOW = 262144;

		// Token: 0x04000011 RID: 17
		private static readonly IntPtr HWND_BOTTOM = new IntPtr(1);

		// Token: 0x04000012 RID: 18
		private const uint SWP_NOSIZE = 1U;

		// Token: 0x04000013 RID: 19
		private const uint SWP_NOMOVE = 2U;

		// Token: 0x04000014 RID: 20
		private const uint SWP_NOZORDER = 4U;

		// Token: 0x04000015 RID: 21
		private const uint SWP_NOACTIVATE = 16U;
	}
}
