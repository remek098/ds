Write-Host "=== LAUNCHING DEBUG BUILD SCRIPT ===" -ForegroundColor Cyan

# Load MSVC environment if cl.exe is not in PATH (required for Ninja on Windows)
if (-not (Get-Command "cl.exe" -ErrorAction SilentlyContinue)) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $vsPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($vsPath) {
            Write-Host "Loading MSVC x64 environment..." -ForegroundColor Yellow
            $vcvars = Join-Path $vsPath "VC\Auxiliary\Build\vcvars64.bat"
            cmd /c "`"$vcvars`" && set" | ForEach-Object {
                if ($_ -match "^(.*?)=(.*)$") {
                    Set-Item -Path "env:$($matches[1])" -Value $matches[2]
                }
            }
        }
    }
}

if (-not (Test-Path "build-Debug")) {
    Write-Host "build-Debug doesn't exist. Generating CMake configuration..." -ForegroundColor Yellow
    cmake -S . -B build-Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
}

# Build all targets
cmake --build "build-Debug"

if ($LASTEXITCODE -eq 0) {
    Write-Host "=== DEBUG BUILD COMPLETED SUCCESSFULLY ===" -ForegroundColor Green
} else {
    Write-Host "=== ERROR DURING DEBUG BUILD ===" -ForegroundColor Red
    exit $LASTEXITCODE
}