# 12. Rodadas de validação dupla

> Registro de descobertas (parte do [FINDINGS](../../FINDINGS.md), que tem as regras e o índice). Estado atual do assunto: nenhuma.

- **28/11 08:00** · `VERIFICADO 2x` · 2º dump do firmware (07:48) idêntico ao 1º (SHA256 e2a30308…, 0 bytes diferentes)
  - *Fonte:* `backup\flash-dump-20261128-074837`
- **28/11 08:00** · `VERIFICADO 2x (2 métodos)` · Releitura mem 0 alinhada de 0x60000-0x80000 (07:52) = dump mem 4 (0 dif.)
  - *Fonte:* `backup\flash-dump-20261128-075215`, `Y.java`
- **28/11 08:00** · `VERIFICADO 2x` · CRC, base, blocos de RAM, config/identidade, SHA do .up recalculados
  - *Fonte:* scripts em `REA_Cubebaby_Original\analise`
  - *Estado / como validar:* CRC, SHA e config/identidade recalculados de novo em 29/11 (base e blocos de RAM não)
- **28/11 08:05** · `VERIFICADO 3x` · 3 dumps do firmware idênticos (SHA256 e2a30308…)
  - *Fonte:* `flash-dump-20261128-073728/074837/075703`
  - *Estado / como validar:* hashes reconferidos em 29/11
- **28/11 08:05** · `VERIFICADO 2x` · 2 releituras alinhadas da área de dados idênticas (SHA256 d822dd66…)
  - *Fonte:* `flash-dump-20261128-075215/080038`
- **28/11 08:05** · `VERIFICADO` · Backup novo = anteriores (exceto banco x 185728 pelo reset de fábrica); IR iguais por 2 caminhos; banco = último registro do log
  - *Fonte:* `backup\20261128-080134`
