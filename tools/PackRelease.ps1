# Запуск из PowerShell после сборки Game.sln в Release | x64.
param([string]$Destination)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$build = Join-Path $root 'XYZRoguelike/x64/Release'
if (-not $Destination) { $Destination = Join-Path $root 'dist/Roguelike' }
if (Test-Path -LiteralPath $Destination) { throw "Папка уже существует. Задайте другое имя: -Destination путь" }
if (!(Test-Path -LiteralPath "$build/XYZRoguelike.exe")) { throw "Сначала соберите Release | x64." }

$vswhere = "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe"
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw "Для упаковки нужна установка инструментов C++ Visual Studio." }
$crt = Get-ChildItem "$vs/VC/Redist/MSVC/*/x64/Microsoft.VC*.CRT" -Directory |
       Sort-Object LastWriteTime -Descending | Select-Object -First 1
if (!$crt) { throw "Не найдены библиотеки Microsoft Visual C++." }

New-Item -ItemType Directory -Path $Destination | Out-Null
foreach ($file in 'XYZRoguelike.exe', 'openal32.dll') {
    Copy-Item -LiteralPath "$build/$file" -Destination $Destination
}
Copy-Item -LiteralPath "$build/Resources" -Destination $Destination -Recurse
foreach ($file in 'msvcp140.dll','vcruntime140.dll','vcruntime140_1.dll') {
    Copy-Item -LiteralPath (Join-Path $crt.FullName $file) -Destination $Destination
}
Copy-Item -LiteralPath "$root/SFML/SFML-2.5.1/license.md" -Destination "$Destination/SFML-license.md"
Write-Output "Готово: $Destination"
