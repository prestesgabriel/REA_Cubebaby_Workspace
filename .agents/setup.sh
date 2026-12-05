#!/usr/bin/env bash
set -euo pipefail

# Configuracao idempotente do ambiente na nuvem (Linux x86_64) para o REA_Cubebaby_Workspace.
# Instala PowerShell (pwsh), Arm GNU Toolchain 15.3.rel2 (exigido por ferramentas/externas.js)
# e Playwright + Chromium fora do repositorio, alem de ativar .githooks.

ARM_VERSION="15.3.rel2"
ARM_DIR="$HOME/.local/tools/arm-gnu-toolchain-${ARM_VERSION}"
ARM_BIN="${ARM_DIR}/bin"
ARM_URL="https://gitlab.arm.com/api/v4/projects/tooling%2Fgnu-toolchains-for-arm/packages/generic/gnu-toolchain/${ARM_VERSION}/arm-gnu-toolchain-${ARM_VERSION}-x86_64-arm-none-eabi.tar.xz"
ARM_SHA256="463df9665c246fa13bab2102115bbf83440661b6eb70b44f3dfd4712ca30037a"

PW_DIR="$HOME/.local/node_deps"
PW_MODULES="${PW_DIR}/node_modules"

# 1. PowerShell (pwsh)
if ! command -v pwsh >/dev/null 2>&1; then
  UBUNTU_VER="24.04"
  if [ -r /etc/os-release ]; then
    # shellcheck disable=SC1091
    . /etc/os-release
    if [ -n "${VERSION_ID:-}" ]; then
      UBUNTU_VER="${VERSION_ID}"
    fi
  fi
  TMP_DEB="$(mktemp /tmp/packages-microsoft-prod.XXXXXX.deb)"
  curl -fsSL "https://packages.microsoft.com/config/ubuntu/${UBUNTU_VER}/packages-microsoft-prod.deb" -o "$TMP_DEB"
  sudo dpkg -i "$TMP_DEB"
  rm -f "$TMP_DEB"
  sudo apt-get update -y
  sudo DEBIAN_FRONTEND=noninteractive apt-get install -y powershell
fi

# 2. Arm GNU Toolchain 15.3.rel2 (somente esta versao produz patches byte a byte iguais)
if [ ! -x "${ARM_BIN}/arm-none-eabi-gcc" ]; then
  TMP_TAR="$(mktemp /tmp/arm-gnu-toolchain-${ARM_VERSION}.XXXXXX.tar.xz)"
  curl -fsSL "$ARM_URL" -o "$TMP_TAR"
  echo "${ARM_SHA256}  ${TMP_TAR}" | sha256sum -c -
  rm -rf "$ARM_DIR"
  mkdir -p "$ARM_DIR"
  tar -xJf "$TMP_TAR" -C "$ARM_DIR" --strip-components=1
  rm -f "$TMP_TAR"
fi

# 3. Playwright + Chromium fora do repositorio (mantem git status limpo)
mkdir -p "$PW_DIR"
if [ ! -d "${PW_MODULES}/playwright" ]; then
  npm --prefix "$PW_DIR" install --no-fund --no-audit playwright
fi
"${PW_MODULES}/.bin/playwright" install chromium

# 4. Variaveis persistidas no ~/.bashrc (remove retorno antecipado em shells nao interativos)
touch "$HOME/.bashrc"
sed -i '/case \$- in/,/esac/d' "$HOME/.bashrc" 2>/dev/null || true

LINE_ARM="export CUBE_ARM_BIN=\"${ARM_BIN}\""
LINE_NODE_PATH="export NODE_PATH=\"${PW_MODULES}\""
grep -qxF "$LINE_ARM" "$HOME/.bashrc" || echo "$LINE_ARM" >> "$HOME/.bashrc"
grep -qxF "$LINE_NODE_PATH" "$HOME/.bashrc" || echo "$LINE_NODE_PATH" >> "$HOME/.bashrc"

export CUBE_ARM_BIN="$ARM_BIN"
export NODE_PATH="$PW_MODULES"

# 5. Hook de documentacao do Git
if [ -d .git ] && [ -d .githooks ]; then
  git config core.hooksPath .githooks
fi

# 6. Verificacao rapida
pwsh --version
"${ARM_BIN}/arm-none-eabi-gcc" --version | head -n 1
node -e "const e = require('./ferramentas/externas.js'); if (!e.armBin() || !e.java() || !e.powershell()) process.exit(1); const { chromium } = require('playwright'); console.log('Ambiente OK:', { armBin: e.armBin(), java: e.java(), powershell: e.powershell(), chromium: chromium.executablePath() });"
