name: Build Geode Mod (Android)

on:
  workflow_dispatch:
  push:
    branches: [ main, principal ]

jobs:
  build-android:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4

      - name: Setup GEODE_SDK
        run: |
          rm -rf build
          SDK_DIR="$RUNNER_TEMP/geode-sdk"
          if [ ! -d "$SDK_DIR" ]; then
            git clone --depth 1 https://github.com/geode-sdk/geode.git "$SDK_DIR"
          fi
          echo "GEODE_SDK=$SDK_DIR" >> "$GITHUB_ENV"

      - name: Install Geode CLI (Linux)
        run: |
          CLI_DIR="$RUNNER_TEMP/geode-cli"
          mkdir -p "$CLI_DIR"
          URLS=$(curl -fsSL -H "User-Agent: geode-ci" "https://api.github.com/repos/geode-sdk/cli/releases/latest" \
            | grep -oE 'https://[^"]*\.(zip|tar\.gz)' || true)

          URL=$(echo "$URLS" | grep -iE 'linux' | grep -iE 'x86_64|amd64|64' | grep -vE 'arm|aarch64|mac|darwin|win' | head -n 1 || true)
          if [ -z "$URL" ]; then
            echo "No se encontro un asset Linux x86_64 valido para Geode CLI; se omite."
            exit 0
          fi

          curl -fsSL "$URL" -o "$RUNNER_TEMP/geode-cli.pkg"
          case "$URL" in
            *.zip) unzip -q -o "$RUNNER_TEMP/geode-cli.pkg" -d "$CLI_DIR" ;;
            *.tar.gz) tar -xzf "$RUNNER_TEMP/geode-cli.pkg" -C "$CLI_DIR" ;;
          esac

          BIN_PATH=$(find "$CLI_DIR" -type f -name "geode" | head -n 1 || true)
          if [ -n "$BIN_PATH" ]; then
            chmod +x "$BIN_PATH"
            if head -c 4 "$BIN_PATH" | grep -q $'\x7fELF'; then
              echo "$(dirname "$BIN_PATH")" >> "$GITHUB_PATH"
              "$BIN_PATH" --version || true
            fi
          fi

      - name: Install Newer Android NDK (Clang 19+)
        run: |
          ANDROID_SDK_ROOT="${ANDROID_SDK_ROOT:-/usr/local/lib/android/sdk}"
          SDKMANAGER=$(find "$ANDROID_SDK_ROOT/cmdline-tools" -name "sdkmanager" -type f 2>/dev/null | sort -V | tail -n 1 || true)
          if [ -z "$SDKMANAGER" ]; then
            echo "No se encontro sdkmanager en $ANDROID_SDK_ROOT/cmdline-tools"
            exit 1
          fi

          NDK_PKG=$("$SDKMANAGER" --list 2>/dev/null \
            | grep -oE 'ndk;(28|29|30)\.[0-9]+\.[0-9]+' \
            | sort -V \
            | tail -n 1 || true)

          if [ -z "$NDK_PKG" ]; then
            echo "No se encontro paquete NDK 28+ en sdkmanager"
            exit 1
          fi

          echo "Instalando $NDK_PKG..."
          yes | "$SDKMANAGER" --sdk_root="$ANDROID_SDK_ROOT" "$NDK_PKG"

          NDK_VER="${NDK_PKG#ndk;}"
          NEW_NDK="$ANDROID_SDK_ROOT/ndk/$NDK_VER"
          echo "NEW_NDK_DIR=$NEW_NDK" >> "$GITHUB_ENV"

      - name: Configure CMake (Android)
        env:
          GEODE_SDK: ${{ runner.temp }}/geode-sdk
        run: |
          NDK_DIR="${NEW_NDK_DIR:-}"
          if [ -z "$NDK_DIR" ] || [ ! -d "$NDK_DIR" ]; then
            NDK_DIR=$(ls -d /usr/local/lib/android/sdk/ndk/* 2>/dev/null | sort -V | tail -n 1)
          fi
          TOOLCHAIN="$NDK_DIR/build/cmake/android.toolchain.cmake"
          echo "Usando NDK: $NDK_DIR"
          "$NDK_DIR/toolchains/llvm/prebuilt/linux-x86_64/bin/clang" --version | head -n 1 || true
          cmake -B build -S . \
            -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN" \
            -DANDROID_ABI=arm64-v8a \
            -DANDROID_PLATFORM=android-23 \
            -DCMAKE_BUILD_TYPE=RelWithDebInfo \
            -DGEODE_SDK="$GEODE_SDK"

      - name: Build Android
        run: |
          cmake --build build --config RelWithDebInfo

      - uses: actions/upload-artifact@v4
        if: always()
        with:
          name: lookahead-autopilot-android
          path: |
            build/*.geode
            build/**/*.geode
            build/**/*.so
