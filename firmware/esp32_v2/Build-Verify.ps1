param(
  [string]$ArduinoCli = "arduino-cli",
  [string]$Fqbn = "esp32:esp32:lilygo_t_display:FlashSize=16M,PartitionScheme=huge_app",
  [string]$BuildDir = (Join-Path $env:TEMP "VoiceMemory_ESP32_V2_build")
)
$ErrorActionPreference = "Stop"
$sketch = Join-Path $PSScriptRoot "VoiceMemory_ESP32_V2"
if (!(Test-Path (Join-Path $sketch "partitions.csv"))) { throw "Missing partitions.csv" }
# This script compiles only. It never flashes, erases, installs or upgrades packages.
& $ArduinoCli core list
if ($LASTEXITCODE -ne 0) { throw "arduino-cli core list failed" }
Write-Host "Recommended ESP32 Core: 4.0.0 (version mismatch is not fatal)"
$libs = & $ArduinoCli lib list
if ($LASTEXITCODE -ne 0) { throw "arduino-cli lib list failed" }
foreach ($pair in @(
  @{Name="Adafruit ST7735 and ST7789 Library"; Version="1.11.0"},
  @{Name="Adafruit GFX Library"; Version="1.12.4"},
  @{Name="Adafruit BusIO"; Version="1.17.4"}
)) {
  $pattern = "^" + [regex]::Escape($pair.Name) + "\s+" + [regex]::Escape($pair.Version) + "(\s|$)"
  if (!($libs | Where-Object { $_ -match $pattern })) { Write-Warning ("Recommended library: " + $pair.Name + " " + $pair.Version + "; actual build will check availability and API compatibility") }
}
New-Item -ItemType Directory -Force -Path $BuildDir | Out-Null
$log = Join-Path $BuildDir "compile.log"
& $ArduinoCli compile --fqbn $Fqbn --build-path $BuildDir --warnings all $sketch 2>&1 | Tee-Object -FilePath $log
if ($LASTEXITCODE -ne 0) { throw "Build failed: see compile.log" }
$bin = Join-Path $BuildDir "VoiceMemory_ESP32_V2.ino.partitions.bin"
if (!(Test-Path $bin)) { throw "Partition binary missing" }
$bytes = [IO.File]::ReadAllBytes($bin)
$parts = @{}
for ($i=0; $i+32 -le $bytes.Length; $i+=32) {
  if ([BitConverter]::ToUInt16($bytes,$i) -ne 0x50aa) { break }
  $name = [Text.Encoding]::ASCII.GetString($bytes,$i+12,16).Trim([char]0)
  $parts[$name] = @{Type=$bytes[$i+2]; Sub=$bytes[$i+3]; Offset=[BitConverter]::ToUInt32($bytes,$i+4); Size=[BitConverter]::ToUInt32($bytes,$i+8)}
}
if ($parts.Count -ne 3 -or !$parts.ContainsKey("nvs") -or !$parts.ContainsKey("factory") -or !$parts.ContainsKey("voice")) { throw "Wrong partition table" }
$n=$parts["nvs"]; $a=$parts["factory"]; $v=$parts["voice"]
if ($n.Type -ne 1 -or $n.Sub -ne 2 -or $n.Offset -ne 0x9000 -or $n.Size -ne 0x5000) { throw "NVS mismatch" }
if ($a.Type -ne 0 -or $a.Sub -ne 0 -or $a.Offset -ne 0x10000 -or $a.Size -ne 0x300000) { throw "App mismatch" }
if ($v.Type -ne 1 -or $v.Sub -ne 0x40 -or $v.Offset -ne 0x400000 -or $v.Size -ne 0x800000) { throw "Voice mismatch" }
$app = Join-Path $BuildDir "VoiceMemory_ESP32_V2.ino.bin"
if (!(Test-Path $app) -or (Get-Item $app).Length -gt 0x300000) { throw "App too large or missing" }
Write-Host "PASS: compile + expected partition binary (not a device test)"
Write-Host "Output: $BuildDir"
