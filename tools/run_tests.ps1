param(
  [string]$CC = "gcc"
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

if (-not (Test-Path build)) { New-Item -ItemType Directory -Path build | Out-Null }
Write-Host "[build] compiling tests..."

# 组装源文件，排除 src/main.c，避免与 CuTest 冲突（multiple definition of main）
$src = Get-ChildItem src -Filter *.c | Where-Object { $_.Name -ne 'main.c' } | ForEach-Object { $_.FullName }
& $CC -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c @src Cutest/CuTest.c -o build/tests
if ($LASTEXITCODE -ne 0) { Write-Error "compile tests failed ($LASTEXITCODE)"; exit 1 }

Write-Host "[run] build/tests"
& .\build\tests
