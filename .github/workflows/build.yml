name: Build Geode Mod

on:
  workflow_dispatch:
  push:
    branches: [ main, principal ]

jobs:
  build-windows:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v4

      - name: Setup GEODE_SDK
        shell: pwsh
        run: |
          if (Test-Path "build") { Remove-Item -Recurse -Force "build" }
          $sdkDir = "$env:RUNNER_TEMP\geode-sdk"
          if (-not (Test-Path $sdkDir)) {
            git clone --depth 1 https://github.com/geode-sdk/geode.git $sdkDir
          }
          "GEODE_SDK=$sdkDir" | Out-File -FilePath $env:GITHUB_ENV -Append
          $env:GEODE_SDK = $sdkDir
          Write-Host "GEODE_SDK=$env:GEODE_SDK"

      - name: Install Geode CLI
        shell: pwsh
        run: |
          $headers = @{ "User-Agent" = "geode-ci" }
          $release = Invoke-RestMethod -Headers $headers "https://api.github.com/repos/geode-sdk/cli/releases/latest"
          $asset = $release.assets | Where-Object { $_.name -match "win" -and $_.name -match "\.zip$" } | Select-Object -First 1
          if (-not $asset) { throw "No se encontro asset de Windows para Geode CLI" }
          Invoke-WebRequest -Uri $asset.browser_download_url -OutFile "$env:RUNNER_TEMP\geode-cli.zip"
          $cliDir = "$env:RUNNER_TEMP\geode-cli"
          Expand-Archive -Path "$env:RUNNER_TEMP\geode-cli.zip" -DestinationPath $cliDir -Force
          $exe = Get-ChildItem -Path $cliDir -Recurse -Filter "geode.exe" | Select-Object -First 1
          if (-not $exe) { throw "No se encontro geode.exe" }
          $exe.Directory.FullName | Out-File -FilePath $env:GITHUB_PATH -Append
          $env:PATH = "$($exe.Directory.FullName);$env:PATH"

      - name: Build Windows
        shell: pwsh
        run: |
          Write-Host "Usando GEODE_SDK=$env:GEODE_SDK"
          geode build

      - uses: actions/upload-artifact@v4
        if: always()
        with:
          name: lookahead-autopilot-windows
          path: |
            build/*.geode
            build/**/*.geode
