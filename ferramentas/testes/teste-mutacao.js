// Teste de MUTAÇÃO: planta, um de cada vez, defeitos perigosos no cube-rom.ps1 e confere que a suíte de integração os pega.
// O arquivo original é copiado antes e devolvido depois de cada mutação (conferido por SHA256). Nenhum hardware é acessado.
// Uso: node teste-mutacao.js <pasta temporária>
'use strict';
const fs = require('fs'), path = require('path'), crypto = require('crypto'), { spawnSync } = require('child_process');
const PS = path.resolve(__dirname, '..', 'cube-rom.ps1'), tmp = process.argv[2]; if (!tmp) { console.log('uso: node teste-mutacao.js <pasta temporária>'); process.exit(2); }
fs.mkdirSync(tmp, { recursive: true });
const ORIG = fs.readFileSync(PS); const SHA = crypto.createHash('sha256').update(ORIG).digest('hex');
let falhas = 0; const ok = (c, m) => { console.log((c ? 'OK     ' : 'FALHOU ') + m); if (!c) falhas++; };
const mutacoes = [
  ['gancho gravado ANTES do código', '$ordem = @($setores | Where-Object { $_ -ne 0x46000 -and $_ -ne 0x49000 }) + @($setores | Where-Object { $_ -eq 0x46000 -or $_ -eq 0x49000 })', '$ordem = @($setores | Where-Object { $_ -eq 0x46000 -or $_ -eq 0x49000 }) + @($setores | Where-Object { $_ -ne 0x46000 -and $_ -ne 0x49000 })'],
  ['gravar-patch não confere o setor depois de gravar', 'if (-not ($crc -eq [RomMode]::Crc16($n, 0, 4096) -and (Igual $r1 $n) -and (Igual $r2 $n))) { throw ("setor 0x{0:x5} NAO conferiu (CRC 0x{1:x4}). Copia anterior', 'if ($false) { throw ("setor 0x{0:x5} NAO conferiu (CRC 0x{1:x4}). Copia anterior'],
  ['restaurar não confere o setor depois de gravar', 'if (-not ($crc -eq [RomMode]::Crc16($n, 0, 4096) -and (Igual $r1 $n) -and (Igual $r2 $n))) { throw ("setor 0x{0:x5} NAO conferiu (CRC 0x{1:x4}). Rode de novo', 'if ($false) { throw ("setor 0x{0:x5} NAO conferiu (CRC 0x{1:x4}). Rode de novo'],
  ['gravar-patch aceita gancho fora do código novo', '$alvo -lt 0xC50000 -or $alvo -ge 0xC60000', '$alvo -lt 0x0'],
  ['restaurar não lê o setor 2x antes de gravar', "if (-not (Igual $a1 $a2)) { throw (\"as 2 leituras do setor 0x{0:x5} diferem. Parei antes de gravar este setor.\" -f $s) }\n    if ((Igual $a1 $n) -and -not $Forcar)", "if ($false) { }\n    if ((Igual $a1 $n) -and -not $Forcar)"],
  ['restaurar pula a conferência final da área toda', 'if (-not (Igual $ms.ToArray() $fab0)) { throw', 'if ($false) { throw'],
  ['restaurar grava o setor 0 junto com a área de código', "$secs = @(for ($s = 0x1000; $s -lt 0x60000; $s += 0x1000) { $s })", "$secs = @(for ($s = 0x0; $s -lt 0x60000; $s += 0x1000) { $s })"],
];
try {
  for (const [nome, de, para] of mutacoes) {
    const txt = ORIG.toString('utf8'); if (txt.split(de).length !== 2) { ok(false, 'mutação não aplicável (texto não encontrado): ' + nome); continue; }
    fs.writeFileSync(PS, txt.replace(de, () => para));
    const d = path.join(tmp, 'm' + mutacoes.findIndex((m) => m[0] === nome)); fs.mkdirSync(d, { recursive: true });
    const r = spawnSync(process.execPath, [path.join(__dirname, 'teste-integracao-flash.js'), d], { encoding: 'utf8' });
    const quebrados = ((r.stdout || '').match(/^FALHOU .*/gm) || []);
    ok(r.status !== 0 && quebrados.length > 0, `defeito "${nome}" foi PEGO por ${quebrados.length} teste(s)` + (quebrados[0] ? ': ' + quebrados[0].slice(7, 90) : ''));
    fs.writeFileSync(PS, ORIG);
  }
} finally { fs.writeFileSync(PS, ORIG); }
ok(crypto.createHash('sha256').update(fs.readFileSync(PS)).digest('hex') === SHA, 'cube-rom.ps1 devolvido ao original (SHA256 igual)');
console.log(falhas ? `${falhas} FALHA(S)` : 'TODOS OS TESTES OK'); process.exit(falhas ? 1 : 0);
