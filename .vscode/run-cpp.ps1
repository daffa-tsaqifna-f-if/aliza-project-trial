$ErrorActionPreference = "Stop"

# Get project root
$ProjectRoot = Split-Path -Parent $PSScriptRoot

# Move to project root
Set-Location $ProjectRoot

# Find all C++ source files
# Exclude test projects and build folders
$SourceFiles = Get-ChildItem -Path $ProjectRoot -Recurse -Filter "*.cpp" -File |
    Where-Object {
        $_.FullName -notmatch '[\\/](\.git|testings|build|dist|\.vscode)[\\/]'
    } |
    Sort-Object FullName |
    ForEach-Object { $_.FullName }

# Check for source files
if ($SourceFiles.Count -eq 0) {
    Write-Host "No C++ source files found."
    exit 1
}

# Output executable
$Output = Join-Path $ProjectRoot "main.exe"

Write-Host "Compiling Aliza..."

# Compile all project sources
$CompilerArgs = @(
    "-std=c++17",
    "-Wno-unknown-pragmas"
) + $SourceFiles + @(
    "-o",
    $Output
)

& g++ @CompilerArgs

# Stop if compilation failed
if ($LASTEXITCODE -ne 0) {
    Write-Host "`nCompilation failed!"
    exit $LASTEXITCODE
}

Write-Host "`nCompilation successful!"
Write-Host "Starting Aliza...`n"

# Run game
& $Output

exit $LASTEXITCODE