$ErrorActionPreference = 'Stop'
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$DefaultRom = Join-Path $ProjectRoot 'Klonoa Heroes - Densetsu no Star Medal (Japan).gba'
$DefaultBios = $null
$Toolchain = $null
$SdlRoot = $null
$CMake = 'cmake'
$Ninja = 'ninja'
if (Test-Path -LiteralPath "$ProjectRoot\.local.ps1") { . "$ProjectRoot\.local.ps1" }

function Assert-Rom([string]$Path) {
    $bytes = [IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Path).Path)
    if ($bytes.Length -ne 16777216 -or
        [Text.Encoding]::ASCII.GetString($bytes, 0xA0, 12).TrimEnd([char]0) -ne 'KLONOAHEROES' -or
        [Text.Encoding]::ASCII.GetString($bytes, 0xAC, 6) -ne 'AK7JAF' -or
        (Get-FileHash -LiteralPath $Path -Algorithm SHA1).Hash.ToLowerInvariant() -ne '323465c8a36517a1e8b0dde2d500bbcd4c396d4e') {
        throw 'Expected Japan KLONOAHEROES AK7J/AF, 16 MiB, SHA1 323465c8a36517a1e8b0dde2d500bbcd4c396d4e.'
    }
}

function Assert-Bios([string]$Path) {
    if (-not $Path) { throw 'Supply -Bios or DefaultBios in private .local.ps1.' }
    if ((Get-Item -LiteralPath $Path).Length -ne 16384 -or
        (Get-FileHash -LiteralPath $Path -Algorithm SHA1).Hash.ToLowerInvariant() -ne '300c20df6731a33952ded8c436f7f186d25d3492') {
        throw 'Expected retail 16 KiB GBA BIOS, SHA1 300c20df6731a33952ded8c436f7f186d25d3492.'
    }
}

function Invoke-Logged([string]$Program, [string[]]$Arguments, [string]$Log) {
    $ErrorActionPreference = 'Continue'
    & $Program @Arguments *> $Log
    $code = $LASTEXITCODE
    $ErrorActionPreference = 'Stop'
    if ($code -ne 0) { Get-Content -LiteralPath $Log -Tail 35; throw "$Program exited $code; see $Log" }
}
