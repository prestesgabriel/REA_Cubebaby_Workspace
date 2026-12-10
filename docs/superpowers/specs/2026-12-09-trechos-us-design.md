# Trechos de DLY/REV em µs (diagnóstico do Plus 2.0)

Aprovado por Gabriel em 09/12/2026 (desenho curto).

- **Por quê:** a variação `--trechos` (`56D81013`) gravou 0 em todos os trechos: o chip não tem `CYCCNT` (N0 e N1 = 4). DLY+REV levam ~131 ms por chamada; falta saber qual trecho.
- **O quê:** as marcas `CB2_TR_*` (4 trechos no DLY, 5 no REV) passam a usar `cb2_diag_marca()`/`cb2_diag_desde()` (µs: SysTick exato no N1, `cb2_diag_us()` no N0). Os 10 slots `blk_ult/blk_max` (+0x40..+0x67) guardam µs. Novo bit 20 de `modo_diag` = "trechos em µs". `cb2_diag_ciclos_iniciar`/`cb2_diag_ciclos` saem.
- **`cube-diag200.ps1`:** com o bit 20, mostra os trechos em µs, a soma por efeito e a comparação com `fatia13`; sem ele, o texto antigo.
- **Não-objetivos:** mudar o DSP; mexer no build de produção (`CB2_DIAG=0` tem de dar `.o` idênticos byte a byte).
- **Anti-objetivo:** qualquer escrita nova no hardware além do que o Teste B já faz (só lê o SysTick).
- **Abordagens:** (1) µs pelas funções existentes [escolhida]; (2) manter `CYCCNT` (o chip não tem); (3) tempo por função inteira (menos detalhe).
- **Limites:** 1ª chamada pode sair em ms (relógio do N1 é conferido na 2ª); o diagnóstico guarda a última chamada. Gravação só com a frase de Gabriel.
