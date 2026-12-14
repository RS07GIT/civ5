# Friend Quick-Reference Commands (Civ5TurboNet & Temp SSH)

All friend-facing PowerShell commands below avoid Markdown characters (`*`, backticks, `~`, `$_`) so they can be pasted directly through Discord/chat without getting mangled.

---

## 1. Install or Update Civ5TurboNet (Always Grabs Latest Release)

Run in normal **PowerShell** (close Civ 5 first):

```powershell
Stop-Process -Name CivilizationV* -Force -ErrorAction SilentlyContinue; $d="$env:USERPROFILE\Civ5TurboNet"; $z="$env:TEMP\Civ5TurboNet.zip"; $u=(Invoke-RestMethod "https://api.github.com/repos/RS07GIT/civ5/releases/latest").assets[0].browser_download_url; Invoke-WebRequest $u -OutFile $z; Expand-Archive $z $d -Force; Remove-Item $z; Set-Location $d; .\civ5-cli.exe install
```

---

## 2. Always Launch DirectX 11 (Required for 2x Map, 43 Civs, Zoom & Ultrawide)

### Option A — Steam Launch Options (One-Time Setup, Recommended)
In Steam: right-click **Sid Meier's Civilization V → Properties → Launch Options** and paste:

```text
"C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V\CivilizationV_DX11.exe" %command%
```

*(Bypasses the old .NET 3.5 launcher and prevents accidentally launching DX9 `CivilizationV.exe`.)*

### Option B — Launch DX11 Directly from PowerShell

```powershell
$env:SteamAppId="8930"; $env:SteamGameId="8930"; Start-Process "C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V\CivilizationV_DX11.exe" -WorkingDirectory "C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization V"
```

---

## 3. Quick Crash Report (No Remote Access Needed)

Run in normal **PowerShell** and send back the output:

```powershell
Set-Location "$env:USERPROFILE\Civ5TurboNet"; .\civ5-cli.exe analyze-crash
```

---

## 4. Temporary 0-Account Remote SSH Access (Windows OpenSSH + Pinggy)

### Step A — On YOUR PC: Generate a fresh one-time keypair

```powershell
$k = "$env:TEMP\civ5_friend_tmp"; Remove-Item $k,"$k.pub" -Force -ErrorAction SilentlyContinue; ssh-keygen -q -t ed25519 -N '""' -f "$k" -C "civ5-friend-temp"; Get-Content "$k.pub"
```

Copy the printed `ssh-ed25519 ... civ5-friend-temp` line into `<PUBLIC_KEY>` in Step B below.

### Step B — On FRIEND'S PC: Open **PowerShell as Administrator** and run

```powershell
$c = Get-WindowsCapability -Online | Where-Object Name -Match 'OpenSSH\.Server'; if ($c.State -ne 'Installed') { Add-WindowsCapability -Online -Name $c.Name | Out-Null }; Start-Service sshd; $k = "<PUBLIC_KEY>"; $enc = New-Object System.Text.UTF8Encoding($false); New-Item -ItemType Directory -Force "C:\ProgramData\ssh","$env:USERPROFILE\.ssh" | Out-Null; $ak = "C:\ProgramData\ssh\administrators_authorized_keys"; [IO.File]::WriteAllText($ak, $k, $enc); icacls $ak /inheritance:r /grant "Administrators:F" /grant "SYSTEM:F" | Out-Null; [IO.File]::WriteAllText("$env:USERPROFILE\.ssh\authorized_keys", $k, $enc); Restart-Service sshd; $pk = "$env:TEMP\pgkey"; if (!(Test-Path $pk)) { ssh-keygen -q -t ed25519 -N '""' -f "$pk" }; Write-Host "User=$env:USERNAME" -ForegroundColor Green; ssh -T -p 443 -i "$pk" -o IdentitiesOnly=yes -o StrictHostKeyChecking=no -o ServerAliveInterval=30 -R0:127.0.0.1:22 tcp@free.pinggy.io
```

Have him send back `User=...` and the `tcp://<HOST>:<PORT>` line. *(Sessions expire automatically after 60 minutes or immediately on `Ctrl+C`.)*

### Step C — On YOUR PC: Connect

```powershell
ssh -i "$env:TEMP\civ5_friend_tmp" -p <PORT> -o StrictHostKeyChecking=no <USER>@<HOST>
```

### Step D — On FRIEND'S PC: Stop & Remove ALL SSH Setup (Leaves Civ 5 & Mod Untouched)

Press **Ctrl+C** in the Pinggy window, then run in **PowerShell as Administrator**:

```powershell
Stop-Process -Name ssh -Force -ErrorAction SilentlyContinue; Stop-Service sshd -ErrorAction SilentlyContinue; foreach ($f in @("C:\ProgramData\ssh\administrators_authorized_keys","$env:USERPROFILE\.ssh\authorized_keys")) { if (Test-Path $f) { $keep = @(); foreach ($line in (Get-Content $f)) { if ($line -notmatch 'civ5-friend-temp' -and $line.Trim() -ne '') { $keep += $line } }; if ($keep.Count -gt 0) { $keep | Set-Content $f } else { Remove-Item $f -Force } } }; Remove-Item "$env:TEMP\pgkey","$env:TEMP\pgkey.pub" -Force -ErrorAction SilentlyContinue; $c = (Get-WindowsCapability -Online | Where-Object Name -Match 'OpenSSH\.Server').Name; if ($c) { Remove-WindowsCapability -Online -Name $c | Out-Null }; Write-Host "Done! SSH tunnel closed, keys deleted, and OpenSSH Server removed." -ForegroundColor Green
```

And delete the matching local private key on **YOUR PC**:

```powershell
Remove-Item "$env:TEMP\civ5_friend_tmp","$env:TEMP\civ5_friend_tmp.pub" -Force -ErrorAction SilentlyContinue
```

---

## 5. Uninstall Civ5TurboNet (Revert Civ 5 to Vanilla)

Run in normal **PowerShell**:

```powershell
Stop-Process -Name "CivilizationV_DX11","CivilizationV" -Force -ErrorAction SilentlyContinue; $cli = "$env:USERPROFILE\Civ5TurboNet\civ5-cli.exe"; if (Test-Path $cli) { & $cli uninstall }; Remove-Item "$env:USERPROFILE\Civ5TurboNet" -Recurse -Force -ErrorAction SilentlyContinue; Remove-Item "$env:USERPROFILE\Documents\My Games\Sid Meier's Civilization 5\Maps\Earth_Giant_2x_TurboNet.Civ5Map" -Force -ErrorAction SilentlyContinue
```
