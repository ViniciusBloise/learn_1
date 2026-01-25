# PowerShell UTF-8 Encoding Guide

## Problem
Unicode characters (✓, ⚠️, etc.) display as garbled text in PowerShell by default.

## Solution Options

### Option 1: Enable UTF-8 for Current Session
Run this in PowerShell before executing your program:
```powershell
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
```

### Option 2: Enable UTF-8 in Your Script
Add this at the top of your PowerShell script:
```powershell
$OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
```

### Option 3: Use ASCII Characters (Current Implementation)
Replace Unicode with ASCII equivalents in your C++ code:
- `✓` → `[OK]`
- `⚠️` → `[WARNING]`
- `❌` → `[ERROR]`
- `➤` → `>>>`
- `•` → `-` or `*`

## Permanent Solution for PowerShell 7+

Add to your PowerShell profile (`$PROFILE`):
```powershell
# Set UTF-8 encoding globally
$OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
```

To edit your profile:
```powershell
notepad $PROFILE
```

## Current Project Status

✅ **All files now use ASCII characters** for maximum compatibility
✅ **test_memory.ps1 sets UTF-8 encoding** for future Unicode support
✅ **No special configuration needed** to run the tests

## Test It

```powershell
# Run with current ASCII output
.\memory_leak_test.exe

# Or run the full test suite
.\test_memory.ps1
```

Both will display correctly in PowerShell without any additional setup!
