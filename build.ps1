# Kompiluje program (build\budzet.exe) kompilatorem MSVC.
# Uruchomienie: .\build.ps1        Kod wyjscia: 0 = sukces, 1 = blad

# vswhere to narzedzie Visual Studio, ktore znajduje jego instalacje.
$instalator = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer"
$vswhere = Join-Path $instalator 'vswhere.exe'
if (-not (Test-Path $vswhere)) {
    Write-Host "Nie znaleziono Visual Studio (brak vswhere.exe)."
    exit 1
}
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) {
    Write-Host "Visual Studio nie ma zainstalowanych narzedzi C++."
    exit 1
}

# Developer Shell ustawia PATH, INCLUDE i LIB, ktorych potrzebuje cl.exe.
$env:Path = "$instalator;$env:Path"
& "$vs\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -SkipAutomaticLocation | Out-Null

$katalog = $PSScriptRoot
New-Item -ItemType Directory -Force "$katalog\build\obj" | Out-Null

# /EHsc - wyjatki C++, /std:c++17 - wersja jezyka, /utf-8 - pliki zrodlowe w UTF-8,
# /W4 - wiecej ostrzezen, /permissive- - scisla zgodnosc ze standardem
$flagi = '/nologo', '/EHsc', '/std:c++17', '/utf-8', '/W4', '/permissive-'
$zrodla = @(Get-ChildItem "$katalog\src\*.cpp" | ForEach-Object FullName)

cl @flagi @zrodla /Fe:"$katalog\build\budzet.exe" /Fo:"$katalog\build\obj\\"
if ($LASTEXITCODE -ne 0) { Write-Host "BLAD: kompilacja nie powiodla sie."; exit 1 }

Write-Host "Kompilacja OK: build\budzet.exe"
exit 0
