# Relatório de Limpeza (`chore/limpeza`)

- **Data:** 2026-12-14
- **Branch base:** `main` (`0487a1c`, enviada para `origin/main`; alterações locais anteriores guardadas em `stash@{0}` — `wip-antes-chore-limpeza`)
- **Linha de base (antes):** `rodar-todos.js --rapido` = **475 verificações OK** (19 suítes OK; `MUTAÇÃO` pulada por `--rapido`) | `checar-docs.js` = **TODOS OS TESTES OK**
- **Resultado final (depois):** verificado na branch integrada `chore/limpeza` (mesmo comportamento, API pública, formato de dados e travas preservados)

## 1. O que foi excluído e por quê

| Alvo | Commit | Motivo |
| --- | --- | --- |
| `docs/superpowers/plans/2026-12-09-trechos-us.md` e `specs/2026-12-09-trechos-us-design.md` | `be1011b` | Sem referências externas; plano já executado (`teste-diag200-trechos.js` existe) e resultados registrados em `docs/descobertas/17-plus-200-cpu-xip.md`. |
| `firmware-novo/sistema/base/teste_dim_stereo.c` (202 linhas) | `c9bea6e` | Zero referências em `projeto.json`, scripts de build, testes, `.ps1`, `caminhos.js`, `.claude/` ou docs. |
| `cb2_cos_ciclo`, `cb2_rbj_bandpass`, `cb2_decimar_2x` em `firmware-novo/dsp/comum/math_cb2.c/.h` (-35 linhas) | `715ce7d` | Zero chamadores em todo o repositório (`cb2_rbj_bandpass` já marcada sem chamador; `cb2_decimar_2x` substituída por `cb2_decimar_par`). |

*Atualizações pontuais de documentação (`0cff81e`):* ajustados caminhos desatualizados em `docs/LEIA-ME.md`, `studio/LEIA-ME.md` e `studio/docs/studio-e-ferramentas.md`.

## 2. O que foi refatorado (linhas antes / depois)

| Arquivo original | Antes | Depois | Módulos extraídos (linhas) | Commit |
| --- | ---: | ---: | --- | --- |
| `studio/simulador-v2.js` | 557 | 83 | `studio/sim-dsp.js` (230), `studio/sim-efeitos.js` (260) | `e22d77e` |
| `studio/studio.html` (CSS) | 2183 | 1815 | `studio/studio.css` (365) | `f7e49f9` |
| `studio/studio.html` (JS) | 1815 | 153 | `studio/studio-midi.js` (361), `studio-params.js` (350), `studio-paineis.js` (379), `studio-ir.js` (303), `studio-app.js` (274) | `87cba69` |

## 3. O que ficou pendente (não alterado)

| Item | Categoria | Motivo / Observação |
| --- | --- | --- |
| `studio/protocolo.js` (636 linhas) | Refactor | Regra **T9** do `AGENTS.md` proíbe alterar travas de segurança sem OK explícito. |
| `presets_ext.c` (523), `mod_orig.c` (464), `ganchos_200.c` (446) | Refactor | Firmware ARM acoplado a `projeto.json`, `teste-arquitetura.js` e layout de flash/RAM2/CPU; não refatorado sem validação em hardware. |
| `ferramentas/legado/` (7 `.ps1`), `firmware-novo/legado/` | Código morto | Destino pendente de decisão de Gabriel (`TAREFAS.md` item `O07`); `firmware-novo/legado/saidas/` tem binários protegidos. |
| `studio/antigos/` (5 arquivos) | Código morto | `simulador.js` é usado por `teste-master.js` e `teste-simulador.js`; 4 `.html` mantidos como histórico. |
| `ferramentas/cube-{backup,dump,identify,read}.ps1` | Dívida técnica | Duplicação de bindings inline C# (`winmm.dll`) e framing SysEx. Zero ocorrências de `TODO`/`FIXME`/`HACK`/`XXX` e zero dependências npm/PyPI obsoletas. |
| Caminhos absolutos hardcoded | Dívida técnica | `studio/servidor.js:15` (fallback `.up`), `ferramentas/cube-medidor.ps1`, `.claude/launch.json:6`, `ferramentas/testes/checar-docs.js:11`. |
| Contradições doc × código (`AGENTS.md` / `README.md`) | Contradição | Registradas sem escolher lado: (1) estado do pedal (`diag200_espera` em `AGENTS.md`/`plano`, `A6AAB15C` em `cubebaby-plus-200.md`, fábrica em `TAREFAS.md`); (2) `README.md:11` usa `[tarefas.md]` minúsculo (`TAREFAS.md`); (3) `README.md:62` lista `studio/index.html` (movido para `studio/antigos/`); (4) `README.md:4` cita "regra 7" (`S7`); (5) `AGENTS.md:208` lista `01..18` (existe `19-...`); (6) `AGENTS.md:107` cita `UpTool.java` (só existe no `REA_Cubebaby_Original`). |

## 4. Como reverter

- **Reverter toda a limpeza:** `git checkout main` (e, se quiser apagar a branch: `git branch -D chore/limpeza`).
- **Reverter um bloco específico** (commits separados para exclusão e refactor):
  - `git revert be1011b` (restaura `docs/superpowers/`)
  - `git revert c9bea6e 715ce7d` (restaura `teste_dim_stereo.c` e funções removidas em `math_cb2`)
  - `git revert 87cba69 f7e49f9 e22d77e` (desfaz a divisão de `studio.html` e `simulador-v2.js`)
- **Restaurar alterações locais anteriores à limpeza:** `git checkout main; git stash pop` (`stash@{0}`).
