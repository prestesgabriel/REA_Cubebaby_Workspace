// Onde estão os programas externos usados pelas ferramentas e pelos testes (só localiza; não roda nada).
// No PC de Gabriel (Windows) o comportamento é o de sempre: compilador e JDK nos caminhos fixos e `powershell`.
// Em outro computador (nuvem, Codespaces, Linux), por variável de ambiente ou PATH:
//   CUBE_ARM_BIN    = pasta bin do Arm GNU Toolchain 15.3.rel2 (SÓ essa versão: os patches têm de sair byte a byte iguais
//                     aos validados, então um arm-none-eabi-gcc qualquer do PATH NÃO é aceito)
//   CUBE_JAVA       = java (senão: JDK do PC de Gabriel, senão `java` do PATH)
//   CUBE_POWERSHELL = powershell (senão: `powershell` no Windows, `pwsh` do PATH nos outros sistemas)
// Sem o programa, a função devolve null e o rodar-todos.js marca a suíte como PULADA, com o motivo.
'use strict';
const fs = require('fs'), path = require('path');
const WIN = process.platform === 'win32', EXE = WIN ? '.exe' : '';
const existe = (p) => { try { return fs.statSync(p).isFile(); } catch (e) { return false; } };
function noPath(nome) {
  for (const d of (process.env.PATH || '').split(path.delimiter)) {
    if (!d) continue;
    for (const ext of WIN ? ['.exe', '.cmd', ''] : ['']) { const p = path.join(d, nome + ext); if (existe(p)) return p; }
  }
  return null;
}
const ARM_PC_GABRIEL = 'C:/Users/prest/tools/arm-gnu-toolchain-15.3.rel2/extraido/bin';
const JAVA_PC_GABRIEL = 'C:/Users/prest/tools/jdk21/bin/java.exe';

// pasta bin do compilador ARM validado, ou null
function armBin() {
  const d = process.env.CUBE_ARM_BIN || ARM_PC_GABRIEL;
  return existe(path.join(d, 'arm-none-eabi-gcc' + EXE)) ? d : null;
}
// caminho de uma ferramenta do compilador ARM (gcc, ld, nm, size, objcopy...), ou null
function arm(nome) { const d = armBin(); return d ? path.join(d, 'arm-none-eabi-' + nome + EXE) : null; }
const ARM_FALTA = 'compilador ARM 15.3.rel2 não encontrado (no PC de Gabriel: ' + ARM_PC_GABRIEL + '; em outro computador: defina CUBE_ARM_BIN)';

function java() { if (process.env.CUBE_JAVA) return process.env.CUBE_JAVA; return existe(JAVA_PC_GABRIEL) ? JAVA_PC_GABRIEL : noPath('java'); }
function powershell() { if (process.env.CUBE_POWERSHELL) return process.env.CUBE_POWERSHELL; return WIN ? 'powershell' : noPath('pwsh'); }

module.exports = { armBin, arm, ARM_FALTA, java, powershell };
