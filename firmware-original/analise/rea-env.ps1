# Ambiente para usar o REA (rea-agents 6.10.1) neste PC. Uso: . .\firmware-original\analise\rea-env.ps1 ; depois: rea analyze <arquivo> --provider ghidra --json
# NAO rodar "rea setup": ele altera configuracoes de outros programas (Claude Code, VS Code, Codex...).
$env:PATH = "C:\Users\prest\tools\node;C:\Users\prest\tools\rea\node_modules\.bin;$env:PATH"
$env:GHIDRA_INSTALL_DIR = "C:\Users\prest\tools\ghidra_12.2_PUBLIC"
$env:JAVA_HOME = "C:\Users\prest\tools\jdk-25.0.5.1+2"          # o REA exige JDK 25+ para o Ghidra
$env:JAVA_TOOL_OPTIONS = "-Dapplication.settingsdir=C:\ghset"   # sem isto o Ghidra aborta (OSGi)
