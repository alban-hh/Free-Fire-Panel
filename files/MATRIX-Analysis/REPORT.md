# Matrix Regedit `svchost.exe`: report

I read the files without running them. Python code compiled with Nuitka can't be turned back into full source, so for that part I read its names and texts, in the order the code uses them.

- **PROVEN**: seen directly in machine code or in the file itself
- **STRONG**: the names and texts in their Python code show it, but I could not see the exact code
- **UNKNOWN**: could not tell

## Short answer

It is a real, working-looking Free Fire cheat panel, and it is **much nastier than TAPRO**.

| What | Level |
|---|---|
| Sends the game's login requests to their server (with "emulator bypass" on) | PROVEN code path |
| Their server can send code that runs on your PC | STRONG |
| Can force a blue screen when it sees analysis tools | STRONG |
| Adds itself to Defender's ignore list | STRONG |
| Collects a detailed fingerprint of your PC | STRONG |
| Steals browser passwords, cookies, wallets | **Not found** |
| Records keys or takes screenshots | **Not found** |
| Starts with Windows | **Not found** |

"Not found" is not a guarantee, because their server can send new code at any time.

## 1. What it is

- Pretends to be Windows: file name `svchost.exe`, company "Microsoft Corporation". It is **unsigned**, and 34 MB. (PROVEN)
- Really a Python 3.12 program packed with Nuitka. 1,177 files inside.
- Built 2026-12-18.
- SHA-256: `8E473CAED3BA5F752E1E085365B8188075C7031939F5BB569ED3FCA821E914D8`
- Defender flags two parts as severe: `svchost.dll` (Wacatac.H!ml) and `m_data.bin` (Kepavll!rfn). The first is a machine-learning guess, so the name alone proves little.

### Hidden programs

They sit in a fake `tcl6\4.0` folder with `.bin` names. All are really DLLs. (PROVEN)

| File | Really is |
|---|---|
| `cache_data.bin` | `Mtx.dll`: the C# ESP and aimbot. Same VM method as TAPRO (`PGMPhysRead`) |
| `cache_info.bin` | `AdbManager.dll`: changes the emulator |
| `config_data.bin` | `Qt5CoreInit.dll`: small loader for `Mtx.dll` |
| `m_data.bin` | Chams menu |
| `glcache.bin` | ReShade |
| `tcl.bin` | `MatrixMem.dll`: writes memory with a direct system call. See `HOOKING.md` |
| `proxy_native.pyd` | The traffic interceptor |
| `icon\*.dll` | Three chams DLLs and a menu library |

`Mtx.dll` exports about 50 names like `BackupData` and `GenerateReport`. They look like decoys, as only `ImportInt` is mentioned by their loader. (STRONG)

## 2. The login interception

This is the "emulator bypass" feature.

**Step 1: change the emulator** (`AdbManager.dll`, texts are PROVEN)
- Makes the emulator's system disk writable and gets root
- Installs a certificate, "Local Development CA", into Android's trusted list
- Sets the emulator's proxy to `10.0.2.2:8080`, which is your PC

**Step 2: sit in the middle** (`proxy_native.pyd`)
- With that certificate, it can open encrypted HTTPS traffic from the emulator.
- `0x180124040` checks each request for `MajorLogin` or `GetLoginData`.
- `0x180126500` sends matches to the relay function.

**Step 3: send it to them** (`0x180124190`, PROVEN)

It connects to `https://headshot.matrixregedit.com/eb.php` and sends:

| Sent as | Content |
|---|---|
| `X-Original-Method`, `X-Original-Operation`, `X-Original-Url` | What the game was asking for |
| `X-Original-Headers` | **All headers**, base64 |
| Request body | **The whole login body**, base64 |

**What it means:** their server gets what the game uses to log you in. That LIKELY includes a session token, not your Google or Facebook password.

**Why:** LIKELY so their server can change the login and hide that you are on an emulator. That is a real cheat feature, but it means trusting them with your account. What they store is UNKNOWN.

**Two extra problems**
- The certificate's private key is inside the program, the same for everyone. I checked that the key matches the certificate installed in the emulator. Someone with the key who can also get between that emulator and the internet, for example on the same Wi-Fi, could read its HTTPS traffic. (PROVEN key, LIKELY attack)
- The proxy listens on `0.0.0.0`, so other devices on your network may reach it if your firewall allows it. (PROVEN)

## 3. Their server can run code on your PC (STRONG)

- `core` has a loop called `realtime_protection`. Despite the name, it asks their server for a task list.
- Task words found: `messagebox`, `log`, `beep`, `script`, `payload`, `close_emulator`, `close_app`.
- `payload` is followed by Python's `eval`, which runs text as code. The result goes back as `output`.
- The login reply has a `payload` and `eval` too.

That is a **backdoor**, whatever they use it for.

## 4. Fighting back (STRONG)

- Looks for about 100 tool names in window titles and processes: Ghidra, x64dbg, dnSpy, Wireshark, Cheat Engine, VM tools.
- Reports you to `rp.php`, then calls `RtlAdjustPrivilege` and `NtRaiseHardError`. That pair is the known way to **force a blue screen**. You could lose unsaved work.
- Runs `Add-MpPreference -ExclusionPath`, so Defender skips it.
- Offers to turn off Hyper-V and related features. It asks first.
- `icon\e.bat` deletes `*svchost*` files from Temp and from Windows' record of started programs (Prefetch). This hides that it ran. (PROVEN)
- A clean-up feature (`clear_logs`) wipes the Windows Application, System and **Security** event logs, the drive's change journal and Prefetch.
- `download_pc_clean` downloads `cleanpc.bat` from Discord as `matrixclean.bat`. I did not get that file.

### How the blue screen works

It is not a bug or a driver crash. The program **asks Windows to crash**, with two built-in Windows functions:

1. `RtlAdjustPrivilege`: switches on a permission for itself. LIKELY the "shut down the PC" one, which normal programs can have too.
2. `NtRaiseHardError`: tells Windows "a fatal error happened". With the right option, Windows stops and shows a blue screen.

What leads to it (STRONG, from the order of names in their code):

1. A loop checks window titles and running programs against a list of tools.
2. On a match, it collects the window name, the program's path and hash, and your PC details.
3. It sends that to `rp.php` on their server.
4. It makes the two calls above.

- No kernel driver is needed. LIKELY no admin rights either.
- It does not damage Windows by itself, but unsaved work is lost.
- Reading the file without running it never triggers this.
- Not tested: I did not run it, so I have not seen the blue screen happen.
## 5. What it collects (STRONG)

Public IP, hardware ID, Windows user ID (SID), all usernames, motherboard, BIOS, disk, RAM and network card serials, GPU, CPU, Windows version. It also has fields for the program's path and hash.

| Page on `headshot.matrixregedit.com` | Used for |
|---|---|
| `auth.php` | Login |
| `realtime_protection.php` | Task list, see section 3 |
| `realtime_s_update.php` | Status updates |
| `rp.php`, `rp3.php` | Reports about you |
| `err.php` | Errors |
| `eb.php` | The game login relay |

Error reports have fields for `username` and `password`, meaning your panel login. **Never reuse a password there.**

### The keys inside the program

The app itself is not encrypted, only packed. I unpacked it without any key. These keys are for other things:

| Key | Used for | How sure |
|---|---|---|
| AES-GCM key | Messages between the menu and their server, such as login and PC details | STRONG |
| Fernet key | Hiding their cheat patterns (the bytes they search for) inside the program | STRONG |
| Certificate private key | Opening the emulator's HTTPS traffic, see section 2 | PROVEN |

**The mistake:** the first two use the same key to lock and unlock. The key is inside every copy, so anyone with the file can take it out. It only stops people who don't look. I did not test the first two keys on real messages or patterns.

## 6. Traces it leaves

- `C:\Windows\System32\d3d11.11.dll`, `d3d11.2.dll`, `tstchams.3.dll`
- `C:\Windows\tmplog.dat`
- Registry `SOFTWARE\mpro` and `SOFTWARE\mxpo`
- Firewall rules `PNMTX` and `PNMTX2` (network pause feature)
- `opengl32.dll`, `cimgui.dll`, `Qt5CoreInit.dll`, `Qt5CoreUi.dll` copied elsewhere, LIKELY the emulator folder
- In the emulator: certificate `3ce23e82.0` and proxy `10.0.2.2:8080`

## 7. Matrix or TAPRO?

| | TAPRO | Matrix |
|---|---|---|
| Skill | Glued together | More skilled |
| Hides as | `RuntimeBroker.exe` (lag tool) | `svchost.exe` |
| Relays game login | Not found | **Yes** |
| Server can run code | Can swap its downloads | **Directly, with `eval`** |
| Blue screen code | Not found | **Yes** |

Both include chams by the same developer name, `D0NN3T`.

## 8. If someone ran it

1. Go back to a clean snapshot, or reinstall. Deleting files is not enough, because the server could have run anything.
2. From a clean device, log out all sessions and change the password of the account linked to the game.
3. Delete the emulator instance and make a new one.

## 9. Not checked

- What their server does or sends. I sent it nothing except the file download.
- `cleanpc.bat`
- The exact Python code. Nuitka turned it into machine code.
- Most of `Mtx.dll`
