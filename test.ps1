# Uruchamia testy jednostkowe modelu. Najpierw skompiluj: .\build.ps1
# Uruchomienie: .\test.ps1        Kod wyjscia: 0 = wszystko przeszlo, 1 = blad

$testy = Join-Path $PSScriptRoot 'build\testy.exe'
if (-not (Test-Path $testy)) {
    Write-Host "Brak build\testy.exe - najpierw uruchom .\build.ps1"
    exit 1
}

& $testy
if ($LASTEXITCODE -ne 0) {
    Write-Host "`nTESTY NIE PRZESZLY"
    exit 1
}
Write-Host "`nWszystkie testy przeszly."
exit 0
