# Periféricos (0x40000000-0x403FFFFF) acessados pelo código e quais são alcançados a partir das raízes periódicas
# (interrupções, tarefas do FreeRTOS, núcleo 1). Só lê arquivos. Criado em 02/12/2026 para a lacuna L5 (watchdog).
# Requer llvm-objcopy e llvm-objdump (LLVM 18) e o node (para pilha-estatica.js). Uso: python3 perifericos.py <pasta_de_trabalho>
# Método: desmonta ROM (base 0), RAM lida (0x800000) e flash de fábrica 0x12000-0x50000 (base 0xC12000); pega os valores
# carregados por LDR literal e MOVW/MOVT; endereço de periférico direto ou "cela" na RAM (até +0x3C) que guarda a base.
import os, re, struct, bisect, collections, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))  # raiz (script em firmware-original/sistema/base/)
W = sys.argv[1] if len(sys.argv) > 1 else '.'
A = os.path.join(R, 'firmware-original', 'sistema', 'base')  # pilha-estatica.js e pilha/
D = os.path.join(R, 'firmware-original', 'decompilacao')
img = {'rom': (os.path.join(R, 'backup/rom/rom_0x00000-0x70000_passada1.bin'), 0, 0, 0x69000),
       'ram': (os.path.join(R, 'backup/ram-medicao-20261128/ram1_0x800000-0x83F000.bin'), 0x800000, 0, 0x3F000),
       'fl': (os.path.join(R, 'backup/rom-modo-c-studio-20261129-183939/flash_0x00000-0x80000_leitura1.bin'), 0xC12000, 0x12000, 0x3E000)}
dados = {}
for n, (f, base, ini, tam) in img.items():
    b = open(f, 'rb').read()[ini:ini + tam]; dados[n] = b
    open(os.path.join(W, n + '.bin'), 'wb').write(b)
    subprocess.run(['llvm-objcopy', '-I', 'binary', '-O', 'elf32-littlearm', '--rename-section', '.data=.text,code', n + '.bin', n + '.o'], cwd=W, check=True)
    with open(os.path.join(W, n + '.dis'), 'w') as o:
        subprocess.run(['llvm-objdump', '-d', '--triple=thumbv7em-none-eabi', n + '.o'], cwd=W, stdout=o, check=True)
funcs = sorted((int(m.group(1), 16), int(m.group(2))) for m in (re.match(r'//#### FUNC ([0-9a-f]+) size=(\d+)', l) for l in open(os.path.join(D, 'decompilado-v6-nomeado-20261128.c'), errors='replace')) if m)
st = [f[0] for f in funcs]
def fun(a):
    i = bisect.bisect_right(st, a) - 1
    return funcs[i][0] if i >= 0 and funcs[i][0] <= a < funcs[i][0] + max(funcs[i][1], 2) else None
lits = collections.defaultdict(set)
for n, (f, base, ini, tam) in img.items():
    b = dados[n]; mw = {}
    for ln in open(os.path.join(W, n + '.dis')):
        m = re.match(r'\s*([0-9a-f]+):\s+[0-9a-f ]+\t(\S+)\s*(.*)', ln)
        if not m: continue
        off, op, args, v = int(m.group(1), 16), m.group(2), m.group(3), None
        mm = re.search(r'\[pc, #-?0x[0-9a-f]+\]\s+@ 0x([0-9a-f]+)', args)
        if op.startswith('ldr') and mm and int(mm.group(1), 16) + 4 <= len(b): v = struct.unpack_from('<I', b, int(mm.group(1), 16))[0]
        m2 = re.match(r'(r\d+|ip|lr|sb|sl|fp), #(0x[0-9a-f]+|\d+)', args)
        if op.startswith('movw') and m2: mw[m2.group(1)] = int(m2.group(2), 0)
        if op.startswith('movt') and m2 and m2.group(1) in mw: v = (int(m2.group(2), 0) << 16) | mw[m2.group(1)]
        fn = fun(off + base)
        if v is not None and fn is not None: lits[fn].add(v)
ram = dados['ram']
rw = lambda a: struct.unpack_from('<I', ram, a - 0x800000)[0] if 0x800000 <= a <= 0x83F000 - 4 else None
isP = lambda v: v is not None and 0x40000000 <= v < 0x40400000
# raízes periódicas (vetores da RAM lida, tarefas criadas por xTaskCreate 0x8ED0, núcleo 1)
raizes = {'808b5d': None, '8077b9': None, '808c65': None, '80bb97': None, '809ac9': 'pilha/indiretas-nucleo0-amp.json', 'c26019': None,
          'c46ea9': None, '83568f': None, '8cf1': None, 'a62d': None, 'c49974': 'pilha/indiretas-nucleo1-efeitos.json', '804265': None,
          '8042a1': None, '80b901': None, '80b9a9': None, '808a55': None, '712d': None, '80ba61': None, '8705': None, '80461d': None,
          '805a71': None, '805a7d': None, '8045d5': None, 'b4a1': None, 'b441': None, 'b3ed': None}
alc = {}
for r, j in raizes.items():
    out = subprocess.run(['node', 'pilha-estatica.js', r] + ([j] if j else []), cwd=A, env=dict(os.environ, PILHA_LISTAR='1'), capture_output=True, text=True).stdout
    m = re.search(r'funções alcançadas \(\d+\): (.*)', out)
    alc[r] = {int(x, 16) for x in m.group(1).split()} if m else set()
res = collections.defaultdict(set)
for fn in set().union(*alc.values()):
    for v in lits.get(fn, ()):
        if isP(v): res[v & ~0xFFF].add(fn)
        elif v and 0x800000 <= v < 0x83F000:
            for k in range(0, 0x40, 4):
                w = rw(v + k)
                if isP(w) and (w & 0xFF) == 0: res[w & ~0xFFF].add(fn)
for blk in sorted(res):
    print(hex(blk), 'funções:', ' '.join(hex(f) for f in sorted(res[blk]))[:160], '| raízes:', ' '.join(sorted(r for r, l in alc.items() if l & res[blk])))
