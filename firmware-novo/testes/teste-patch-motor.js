// Gera o patch do motor (offline) e confere: compila sem símbolos externos, só bytes permitidos (o patch.js já recusa o resto),
// gancho no nó 0x17 apontando para motor_no_17, código num setor só, estado na RAM declarada e pilha estática do gancho <= 256 B.
// Uso: node teste-patch-motor.js <pasta temporária nova>
'use strict';
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process');
const { gerar } = require('../patch.js');
const saida = process.argv[2]; if (!saida) { console.log('uso: node teste-patch-motor.js <pasta nova>'); process.exit(2); }
let falhas = 0; const conf = (ok, txt) => { console.log((ok ? 'OK ' : 'FALHOU ') + txt); if (!ok) falhas++; };
const r = gerar(path.join(__dirname, '..', 'prototipos', 'projeto.json'), saida);
conf(r.setores.length === 2 && r.setores[0] === 0x49000 && r.setores[1] === 0x50000, 'setores a gravar = 0x49000 (gancho) e 0x50000 (código): ' + r.setores.map((s) => '0x' + s.toString(16)).join(', '));
conf(r.codigo.length <= 4096, 'código cabe em 1 setor: ' + r.codigo.length + ' B');
conf(r.novo.readUInt32LE(0x49A60) === ((r.simbolos.motor_no_17 | 1) >>> 0), 'literal do nó 0x17 (arquivo 0x49A60) = motor_no_17 | 1');
conf(r.novo.readUInt32LE(0x49A5C) === 0x00809E71, 'nó 0x13 (efeitos) intocado = 0x00809E71');
conf(/RAM do código: 0x8358A8 a 0x835AFF/.test(r.rel), 'estado na sobra testada no pedal 0x8358A8-0x835AFF (não em 0x805DA8, que reseta o pedal)');
conf(/-mfloat-abi=hard/.test(r.rel) && /-ffp-contract=off/.test(r.rel) && /-Wdouble-promotion/.test(r.rel), 'FPU por hardware, sem fusão de operações e sem double');
const P = execFileSync(process.execPath, [path.join(require('../../ferramentas/caminhos.js').ORIGINAL_BASE, 'pilha-estatica.js'), 'C50000', path.join(require('../../ferramentas/caminhos.js').ORIGINAL_BASE, 'pilha', 'indiretas-nucleo0-motor.json')],
  { encoding: 'utf8', env: { ...process.env, PILHA_UP: path.join(saida, 'firmware.up') } });
const m = P.match(/pior caso = (\d+) B/); const pend = /indiretas \((\d+)\)/.exec(P);
conf(m && +m[1] <= 256 && pend && pend[1] === '0', 'pilha estática do gancho com o motor: ' + (m ? m[1] : '?') + ' B (regra <= 256 B), chamadas por ponteiro pendentes: ' + (pend ? pend[1] : '?'));
console.log(falhas ? falhas + ' falha(s)' : 'TODOS OK'); process.exit(falhas ? 1 : 0);
