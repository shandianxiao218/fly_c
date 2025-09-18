param(
  [string]$CC = "gcc"
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

if (-not (Test-Path build)) { New-Item -ItemType Directory -Path build | Out-Null }
Write-Host "[build] compiling tests..."
& $CC -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests
Write-Host "[run] build/tests"
& .\build\tests

