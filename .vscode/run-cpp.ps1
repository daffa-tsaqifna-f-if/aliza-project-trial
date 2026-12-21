
param(
    [Parameter(Mandatory = $true)]
    [string]$ActiveFile
)

$ErrorActionPreference = "Stop"

function Test-HasMain {
    param([string]$Path)

    $Source = [System.IO.File]::ReadAllText($Path)

    return [regex]::IsMatch(
        $Source,
        '(?m)^\s*(?:int|auto)\s+main\s*\('
    )
}

try {
    # Resolve project and active file paths
    $ActiveFile = (Resolve-Path -LiteralPath $ActiveFile).Path
    $ProjectRoot = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot "..")).Path

    $RootPrefix = $ProjectRoot.TrimEnd('\') + '\'

    if (-not $ActiveFile.StartsWith(
        $RootPrefix,
        [System.StringComparison]::OrdinalIgnoreCase
    )) {
        throw "Active file is outside the project workspace."
    }

    $RelativePath = $ActiveFile.Substring($RootPrefix.Length)

    # Find compiler
    $Gpp = Get-Command g++ -ErrorAction SilentlyContinue

    if ($Gpp) {
        $Compiler = $Gpp.Source
    }
    elseif (Test-Path "C:\TDM-GCC-64\bin\g++.exe") {
        $Compiler = "C:\TDM-GCC-64\bin\g++.exe"
    }
    else {
        throw "g++ was not found. Check your TDM-GCC installation."
    }

    # Determine whether this is a standalone test
    $IsTest = $RelativePath -match '(^|[\\/])\.Atestings([\\/]|$)'

    if ($IsTest) {

        Write-Host "`n[MODE] Standalone test"

        $WorkingDirectory = Split-Path -Parent $ActiveFile

        # Get C++ files in the active test folder
        $CppFiles = @(
            Get-ChildItem -LiteralPath $WorkingDirectory -Filter "*.cpp" -File |
            Sort-Object FullName
        )

        if ($CppFiles.Count -eq 0) {
            throw "No .cpp files found in the test folder."
        }

        # Select entry point
        $ActiveHasMain = Test-HasMain $ActiveFile

        $MainFiles = @(
            $CppFiles | Where-Object {
                Test-HasMain $_.FullName
            }
        )

        if ($ActiveHasMain) {
            $EntryPoint = Get-Item -LiteralPath $ActiveFile
        }
        elseif ($MainFiles.Count -eq 1) {
            $EntryPoint = $MainFiles[0]
        }
        elseif ($MainFiles.Count -gt 1) {
            $DefaultMain = @(
                $MainFiles | Where-Object {
                    $_.Name -ieq "main.cpp"
                }
            )

            if ($DefaultMain.Count -eq 1) {
                $EntryPoint = $DefaultMain[0]
            }
            else {
                throw "Multiple main() functions found. Run the desired main file directly."
            }
        }
        else {
            throw "No main() function found in this test folder."
        }

        Write-Host "[ENTRY] $($EntryPoint.Name)"

        # Compile the chosen main and all helper files.
        # Other files containing main() are excluded.
        $SourceFiles = @(
            $CppFiles | Where-Object {
                $_.FullName -ieq $EntryPoint.FullName -or
                -not (Test-HasMain $_.FullName)
            }
        )

        $OutputDirectory = Join-Path $WorkingDirectory ".build"
        $OutputName = "$($EntryPoint.BaseName).exe"

    }
    else {

        Write-Host "`n[MODE] Full Aliza project"

        $WorkingDirectory = $ProjectRoot

        # Never include test projects in the main game build
        $ExcludedFolders = @(
            ".git",
            ".vscode",
            ".Atestings",
            ".build",
            "build",
            "dist",
            "out",
            "bin",
            "obj"
        )

        $CppFiles = @(
            Get-ChildItem -LiteralPath $ProjectRoot -Filter "*.cpp" -File -Recurse |
            Where-Object {
                $Relative = $_.FullName.Substring($RootPrefix.Length)
                $Parts = $Relative -split '[\\/]'

                $Excluded = $false

                foreach ($Part in $Parts) {
                    if ($ExcludedFolders -contains $Part) {
                        $Excluded = $true
                        break
                    }
                }

                -not $Excluded
            } |
            Sort-Object FullName
        )

        if ($CppFiles.Count -eq 0) {
            throw "No project .cpp files found."
        }

        $MainFiles = @(
            $CppFiles | Where-Object {
                Test-HasMain $_.FullName
            }
        )

        if ($MainFiles.Count -ne 1) {
            $Found = ($MainFiles | ForEach-Object {
                $_.FullName
            }) -join "`n"

            throw "Expected exactly one game main(). Found $($MainFiles.Count):`n$Found"
        }

        Write-Host "[ENTRY] $($MainFiles[0].Name)"
        Write-Host "[SOURCES] $($CppFiles.Count) project files"

        $SourceFiles = $CppFiles

        $OutputDirectory = Join-Path $ProjectRoot ".build"
        $OutputName = "aliza.exe"
    }

    # Create output directory
    New-Item -ItemType Directory -Force -Path $OutputDirectory |
        Out-Null

    $OutputPath = Join-Path $OutputDirectory $OutputName

    # Prepare compiler arguments
    $CompilerArgs = @(
        "-std=c++17",
        "-Wno-unknown-pragmas"
    )

    $CompilerArgs += @(
        $SourceFiles | ForEach-Object {
            $_.FullName
        }
    )

    $CompilerArgs += @("-o", $OutputPath, "-lwinmm")

    # Compile
    Write-Host "`nCompiling..."

    Push-Location $WorkingDirectory

    & $Compiler @CompilerArgs

    $CompileResult = $LASTEXITCODE

    if ($CompileResult -ne 0) {
        Pop-Location
        throw "Compilation failed. Exit code: $CompileResult"
    }

    Write-Host "`nCompilation successful!"
    Write-Host "Running $OutputName...`n"

    # Execute
    & $OutputPath

    $RunResult = $LASTEXITCODE

    Pop-Location

    exit $RunResult
}
catch {
    Write-Host "`n[ERROR] $($_.Exception.Message)" -ForegroundColor Red
    exit 1
}
