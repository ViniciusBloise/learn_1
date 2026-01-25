# Memory Leak Testing Script
# Enables UTF-8 encoding for proper display of special characters

# Set console encoding to UTF-8 for better character support
$OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

# Build and test with AddressSanitizer
# This will automatically detect memory leaks

Write-Host "Building with AddressSanitizer..." -ForegroundColor Cyan
g++ -std=c++20 -g -fsanitize=address -fno-omit-frame-pointer hello.cpp -o hello_asan.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host ""
    Write-Host "Build successful! Running tests..." -ForegroundColor Green
    $separator = "=" * 70
    Write-Host $separator -ForegroundColor Yellow
    
    .\hello_asan.exe
    
    Write-Host ""
    Write-Host $separator -ForegroundColor Yellow
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host ""
        Write-Host "No memory leaks detected!" -ForegroundColor Green
    } else {
        Write-Host ""
        Write-Host "Memory issues detected! Check output above." -ForegroundColor Red
    }
} else {
    Write-Host ""
    Write-Host "Build failed!" -ForegroundColor Red
}

# Build and test custom memory tracker
Write-Host ""
Write-Host ""
Write-Host "Building custom memory leak tester..." -ForegroundColor Cyan
g++ -std=c++20 -Wall -Wextra memory_leak_test.cpp -o memory_leak_test.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host ""
    Write-Host "Running custom memory leak tests..." -ForegroundColor Green
    .\memory_leak_test.exe
}
