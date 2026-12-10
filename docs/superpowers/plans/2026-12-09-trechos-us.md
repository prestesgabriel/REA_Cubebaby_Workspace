# Trechos de DLY/REV em µs — plano de implementação

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** a variação `--trechos` do diagnóstico mede os trechos de DLY/REV em µs (relógio que funciona no pedal) em vez de ciclos `CYCCNT` (que o chip não tem).

**Architecture:** as macros `CB2_TR_*` de `diag_200.h` passam a usar `cb2_diag_marca()`/`cb2_diag_desde()`; o código do `CYCCNT` sai; `modo_diag` ganha o bit 20; `cube-diag200.ps1` mostra µs. Uma suíte nova compila a variação e confere o binário.

**Tech Stack:** C (arm-none-eabi 15.3.rel2, Cortex-M4), Node (testes), PowerShell 5.1.

**Spec:** `docs/superpowers/specs/2026-12-09-trechos-us-design.md`

## Global Constraints
- Build de produção (`CB2_DIAG=0`) sem mudança: `saidas/cubebaby_plus_200/firmware.up` igual antes/depois (SHA256).
- Nenhuma escrita nova no hardware: o diagnóstico só lê o SysTick (o N1 já é ligado pelo `cb2_diag_n1_relogio`).
- Nenhuma gravação no pedal neste plano. Commit só quando Gabriel pedir (regra 7 do `AGENTS.md`): os passos de commit ficam como "preparar".
- Node do PC: `C:\Users\prest\tools\node\node.exe` (aqui: `N`).

## Review Focus
1. 1ª chamada antes de o relógio do N1 ser conferido: os trechos saem em resolução de ms; a 2ª chamada sobrescreve (slots = última chamada). O script tem de avisar que vale a última chamada.
2. Volta do SysTick do N1 (24 bits, 16,7 s): `cb2_diag_desde` já mascara; cada delta é < 1 s.
3. DLY/REV rodando no N0 (outra cadeia): `cb2_diag_marca` cai em `cb2_diag_us()` (µs pelo SysTick do N0): continua em µs.
4. Diagnóstico antigo (bit 20 = 0, ex. `56D81013`) lido pelo script novo: mostra o texto de ciclos de antes.
5. Custo das marcas dentro do laço (leitura do SysTick + `cb2_diag()`): pequeno perto de 131 ms; anotar no registro.

---

### Task 1: trechos em µs no firmware de diagnóstico

**Files:**
- Modify: `firmware-novo/sistema/base/diag_200.h` (comentário do topo linha ~21, comentário de `modo_diag` ~97, `cb2_diag_iniciar` ~183, bloco `#if CB2_DIAG_TRECHOS` ~235-277, macros ~280-293)
- Modify: `firmware-novo/sistema/base/ganchos_200.c:106,235` (remover `CB2_TR_CICLOS_INI();`)
- Modify: `firmware-novo/versoes/diag200-construir.js:8` (comentário: "µs" em vez de "CICLOS")
- Create: `firmware-novo/testes/teste-diag200-trechos.js`
- Modify: `ferramentas/testes/rodar-todos.js` (registrar a suíte, nome contendo "Cube Baby Plus 2.0" para exigir o ARM)

**Interfaces:**
- Consumes: `construir(saida, espera, op)` de `diag200-construir.js` → `{ codigo: Buffer, setores }`; `cb2_diag_marca(void) -> uint32_t`, `cb2_diag_desde(uint32_t) -> uint32_t`.
- Produces: `modo_diag` bit 20 = 1 quando `CB2_DIAG_TRECHOS`; slots +0x40..+0x67 em µs.

- [ ] **Step 1: teste que falha** — `teste-diag200-trechos.js`: compila `construir(tmp, true, { ativos: 'dlyrev', trechos: true })` e confere em `r.codigo` (palavras de 32 bits LE alinhadas em 4):
  - `ok(!temLiteral(0xE0001004) && !temLiteral(0xE0001000) && !temLiteral(0xE000EDFC), 'sem DWT/CYCCNT/DEMCR no código')`
  - `ok(temLiteral(0xE000E018), 'lê o SysTick (CVR)')`
  - `ok(/CB2_DIAG_TRECHOS[^\n]*<<\s*20/.test(fonte diag_200.h), 'modo_diag bit 20 = trechos em µs')`
  - imprime `N OK, M falhas` e sai com código 1 se houver falha.
- [ ] **Step 2: rodar** `N firmware-novo/testes/teste-diag200-trechos.js` — Expected: FALHOU nas 3 primeiras verificações (hoje há `0xE0001004` e não há o bit 20).
- [ ] **Step 3: implementar** — em `diag_200.h`: `CB2_TR_DECL(n)` inicia `tr_t = cb2_diag_marca()`; `CB2_TR_MARCA(i)` soma `cb2_diag_desde(tr_t)` em `tr_acc[i]` e renova `tr_t = cb2_diag_marca()`; `CB2_TR_GRAVAR` igual; remover `cb2_diag_ciclos_iniciar`, `cb2_diag_ciclos` e `CB2_TR_CICLOS_INI`; `cb2_diag_iniciar` grava `(CB2_DIAG_TRECHOS ? 1u : 0u) << 20` além do bit 19; atualizar comentários (bytes 0/1 de `modo_diag` deixam de ser usados). Remover as 2 chamadas em `ganchos_200.c`.
- [ ] **Step 4: rodar o teste** — Expected: todas OK.
- [ ] **Step 5: produção intacta** — guardar o SHA256 de `saidas/cubebaby_plus_200/firmware.up` antes do Step 3; depois `N firmware-novo/versoes/cubebaby_plus_200/construir.js` e comparar — Expected: SHA256 igual.
- [ ] **Step 6: preparar commit** (não executar sem pedido de Gabriel).

### Task 2: `cube-diag200.ps1` mostra os trechos em µs

**Files:**
- Modify: `ferramentas/cube-diag200.ps1:5-6` (cabeçalho) e `:41-50` (bloco `if ($trechos)`)
- Modify: `firmware-novo/testes/teste-diag200-trechos.js` (verificação estática do script)

**Interfaces:**
- Consumes: `modo_diag` bit 20 (Task 1).

- [ ] **Step 1: teste que falha** — acrescentar: `ok(/-shr 20/.test(script) && /Trechos \(us/.test(script), 'script lê o bit 20 e mostra µs')` e `ok(PSParser sem erros)` (via `powershell -Command [Parser]::ParseFile`, PULADA sem PowerShell).
- [ ] **Step 2: rodar** — Expected: FALHOU na verificação do bit 20.
- [ ] **Step 3: implementar** — `$us = (($modo -shr 20) -band 1) -eq 1`. Com `$trechos -and $us`: título `Trechos (us da última chamada; um bloco de áudio tem 2.667 us):`, mesmas 2 linhas (DLY 4 trechos + soma, REV 5 + soma), mais `  DLY + REV = {soma} us; fatia13 = {0x8C} us (diferença = o resto do N1)`; sem `$us`: texto antigo de ciclos. A linha "contador de ciclos" só aparece quando `$trechos -and -not $us`.
- [ ] **Step 4: rodar o teste** — Expected: todas OK.

### Task 3: verificação completa e registro
- [ ] `N ferramentas/testes/rodar-todos.js` (sem interromper) — Expected: `TODAS AS SUÍTES OK` e `git diff ferramentas/cube-rom.ps1` vazio.
- [ ] `N firmware-novo/versoes/diag200-construir.js --espera --ativos=dlyrev --trechos` 2x — Expected: mesmo SHA256 nas 2.
- [ ] Registrar em `docs/descobertas/11-ferramentas-e-studio.md` (resultado dos testes) e em `17-plus-200-cpu-xip.md` (variação pronta, SHA256, nada gravado); rodar `checar-docs.js`.
