\
        # PowerShell build script for Windows (Visual Studio)
        param(
            [string]$Config = "Release",
            [string]$Generator = "Visual Studio 17 2022",
            [string]$Platform = "x64"
        )

        $root = Split-Path -Parent $MyInvocation.MyCommand.Definition
        $build = Join-Path $root "build"
        if (!(Test-Path $build)) { New-Item -ItemType Directory -Path $build | Out-Null }
        Push-Location $build
        cmake -G "$Generator" -A $Platform ..
        cmake --build . --config $Config
        Pop-Location
