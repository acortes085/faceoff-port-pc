# Traductor estático 68000 -> C para el motor del partido de Face-Off.
# Entrada: listados de FuncAsm (Ghidra) y la imagen de memoria (para las tablas de saltos).
# Uso: python traductor.py imagen.bin salida.inc envolturas.txt listado1.txt [listado2.txt ...]
#   envolturas.txt: direcciones (hex) de funciones portadas a mano: se llaman como h_XXXX()
import sys, re, struct

imagen = open(sys.argv[1], 'rb').read()
salida = sys.argv[2]
envueltas = set(int(x, 16) for x in open(sys.argv[3]).read().split())
funcs = {}
for lst in sys.argv[4:]:
    txt = open(lst, encoding='utf-8', errors='replace').read()
    for b in re.split(r'\n(?=;===== )', txt):
        m = re.match(r';===== ([0-9a-f]+)', b)
        if not m: continue
        f = int(m.group(1), 16)
        ins = []
        for l in b.splitlines()[1:]:
            mm = re.match(r'([0-9a-f]{8})  (\S+)\s*(.*?)\s*$', l)
            if mm: ins.append((int(mm.group(1), 16), mm.group(2), mm.group(3)))
        if ins and f not in funcs: funcs[f] = ins

raices = [int(x, 16) for x in sys.argv[0:0]]  # (no usado)

def rw16(a): return struct.unpack('>H', imagen[a:a+2])[0]
def rs16(a): return struct.unpack('>h', imagen[a:a+2])[0]

def num(s):
    s = s.strip()
    neg = s.startswith('-')
    if neg: s = s[1:]
    v = int(s, 16) if s.startswith('0x') else int(s)
    return -v if neg else v

def split_ops(s):
    if not s: return []
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '({': depth += 1
        if ch in ')}': depth -= 1
        if ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out

MASK = {1: '0xFFu', 2: '0xFFFFu', 4: '0xFFFFFFFFu'}
CT = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
ST = {1: 'int8_t', 2: 'int16_t', 4: 'int32_t'}
SIGN = {1: '0x80u', 2: '0x8000u', 4: '0x80000000u'}
RD = {1: 'm_rd8', 2: 'm_rd16', 4: 'm_rd32'}
WR = {1: 'm_wr8', 2: 'm_wr16', 4: 'm_wr32'}

def regnum(r):
    if r == 'SP': return ('A', 7)
    return (r[0], int(r[1]))

class Op:
    pass

def parse_op(s, addr):
    o = Op(); o.s = s
    m = re.match(r'^(D[0-7]|A[0-7]|SP)([bwl])?$', s)
    if m:
        o.k, o.n = regnum(m.group(1)); o.k = 'D' if o.k == 'D' else 'A'; return o
    m = re.match(r'^#(-?(0x[0-9a-f]+|\d+))$', s)
    if m: o.k = 'imm'; o.v = num(m.group(1)); return o
    m = re.match(r'^\((-?0x[0-9a-f]+)\)\.[wl]$', s)
    if m: o.k = 'abs'; o.v = num(m.group(1)) & 0xFFFFFFFF; return o
    m = re.match(r'^\((A[0-7]|SP)\)$', s)
    if m: o.k = 'ind'; o.n = regnum(m.group(1))[1]; return o
    m = re.match(r'^\((A[0-7]|SP)\)\+$', s)
    if m: o.k = 'post'; o.n = regnum(m.group(1))[1]; return o
    m = re.match(r'^-\((A[0-7]|SP)\)$', s)
    if m: o.k = 'pre'; o.n = regnum(m.group(1))[1]; return o
    m = re.match(r'^\((-?(?:0x[0-9a-f]+|\d+)),(A[0-7]|SP)\)$', s)
    if m: o.k = 'disp'; o.v = num(m.group(1)); o.n = regnum(m.group(2))[1]; return o
    m = re.match(r'^\((-?(?:0x[0-9a-f]+|\d+)),(A[0-7]|SP),([DA][0-7])([wl]?)\*0x([1248])\)$', s)
    if m:
        o.k = 'idx'; o.v = num(m.group(1)); o.n = regnum(m.group(2))[1]
        o.xk, o.xn = regnum(m.group(3)); o.xw = m.group(4) or 'l'; o.sc = int(m.group(5)); return o
    m = re.match(r'^\((-?(?:0x[0-9a-f]+|\d+)),PC,([DA][0-7])([wl]?)\*0x([1248])\)$', s)
    if m:
        o.k = 'pcidx'; o.v = num(m.group(1)); o.xk, o.xn = regnum(m.group(2)); o.xw = m.group(3) or 'l'; o.sc = int(m.group(4)); return o
    m = re.match(r'^\((-?(?:0x[0-9a-f]+|\d+)),PC\)$', s)
    if m: o.k = 'abs'; o.v = (addr + 2 + num(m.group(1))) & 0xFFFFFFFF; return o
    m = re.match(r'^(0x[0-9a-f]+)(\.l)?$', s)
    if m: o.k = 'abs'; o.v = int(m.group(1), 16); o.target = True; return o
    m = re.match(r'^-(0x[0-9a-f]+|\d+)$', s)
    if m: o.k = 'imm'; o.v = num(s); return o
    m = re.match(r'^\{(.*)\}$', s)
    if m:
        o.k = 'list'; o.regs = [regnum(r.rstrip('wl')) for r in m.group(1).split()]; return o
    if s in ('SR', 'CCR'): o.k = s; return o
    raise Exception('operando desconocido: %r en %x' % (s, addr))

def reg(o):
    return ('D[%d]' if o.k == 'D' else 'A[%d]') % o.n

def step(n, size):
    return 2 if (n == 7 and size == 1) else size

def ea(o, size, pre):
    """Devuelve la expresión de la dirección; añade a pre el código previo (predecremento)
    y devuelve también el código posterior (postincremento)."""
    post = []
    if o.k == 'abs': return '0x%Xu' % o.v, post
    if o.k == 'ind': return 'A[%d]' % o.n, post
    if o.k == 'post':
        pre.append('uint32_t e%d = A[%d];' % (len(pre), o.n))
        v = 'e%d' % (len(pre) - 1)
        post.append('A[%d] += %d;' % (o.n, step(o.n, size)))
        return v, post
    if o.k == 'pre':
        pre.append('A[%d] -= %d;' % (o.n, step(o.n, size)))
        return 'A[%d]' % o.n, post
    if o.k == 'disp': return '(A[%d] + (uint32_t)(%d))' % (o.n, o.v), post
    if o.k in ('idx', 'pcidx'):
        x = ('D[%d]' if o.xk == 'D' else 'A[%d]') % o.xn
        if o.xw == 'w': x = '(uint32_t)(int32_t)(int16_t)%s' % x
        base = '(A[%d] + (uint32_t)(%d))' % (o.n, o.v) if o.k == 'idx' else '0x%Xu' % (o.v & 0xFFFFFFFF)
        return '(%s + %s * %d)' % (base, x, o.sc), post
    raise Exception('sin dirección: ' + o.s)

def rd(o, size, pre, post):
    if o.k == 'D': return '(%s)%s' % (CT[size], reg(o))
    if o.k == 'A': return '(%s)%s' % (CT[size], reg(o))
    if o.k == 'imm': return '(%s)0x%Xu' % (CT[size], o.v & int(MASK[size][:-1], 16))
    a, p = ea(o, size, pre); post.extend(p)
    return '%s(%s)' % (RD[size], a)

def rmw(o, size, pre):
    """para leer-modificar-escribir: devuelve (lectura, función de escritura, post)"""
    if o.k in ('D', 'A'):
        r = reg(o)
        if o.k == 'A':
            return '(%s)%s' % (CT[size], r), (lambda v: '%s = %s;' % (r, v)), []
        if size == 4: return r, (lambda v: '%s = %s;' % (r, v)), []
        m = MASK[size]
        return '(%s)%s' % (CT[size], r), (lambda v: '%s = (%s & ~%s) | ((uint32_t)(%s) & %s);' % (r, r, m, v, m)), []
    a, post = ea(o, size, pre)
    pre.append('uint32_t ad = %s;' % a)
    return '%s(ad)' % RD[size], (lambda v: '%s(ad, (%s)(%s));' % (WR[size], CT[size], v)), post

def wr(o, size, val, pre, post):
    if o.k == 'D':
        if size == 4: return '%s = %s;' % (reg(o), val)
        m = MASK[size]
        return '%s = (%s & ~%s) | ((uint32_t)(%s) & %s);' % (reg(o), reg(o), m, val, m)
    if o.k == 'A': return '%s = %s;' % (reg(o), val)
    a, p = ea(o, size, pre); post.extend(p)
    return '%s(%s, (%s)(%s));' % (WR[size], a, CT[size], val)

COND = {'eq': 'fZ', 'ne': '!fZ', 'cs': 'fC', 'cc': '!fC', 'mi': 'fN', 'pl': '!fN', 'vs': 'fV', 'vc': '!fV',
        'hi': '(!fC && !fZ)', 'ls': '(fC || fZ)', 'ge': '(fN == fV)', 'lt': '(fN != fV)',
        'gt': '(!fZ && fN == fV)', 'le': '(fZ || fN != fV)', 't': '1', 'f': '0', 'ra': '1'}

def nz(v, size):
    return 'fN = ((%s) & %s) != 0; fZ = ((%s) & %s) == 0;' % (v, SIGN[size], v, MASK[size])

falta = set()

def tabla(ops, a):
    m = re.match(r'^\((0x[0-9a-f]+),PC,', ops)
    if not m: return []
    b0 = int(m.group(1), 16); r = []; k = 0
    while rw16(b0 + 4 * k) == 0x6000:
        r.append(b0 + 4 * k + 2 + rs16(b0 + 4 * k + 2)); k += 1
    return r

def salidas(f, ins):
    dentro = set(x for x, _, _ in ins)
    r = set()
    for a, mn, ops in ins:
        base = mn.split('.')[0]
        t = split_ops(ops)[-1] if ops else ''
        if base in ('bsr', 'jsr') and re.match(r'^0x[0-9a-f]+(\.l)?$', t): r.add(int(t.split('.')[0], 16))
        elif (base.startswith('b') and base[1:] in COND or base.startswith('db') or base == 'jmp') and re.match(r'^0x[0-9a-f]+(\.l)?$', t):
            v = int(t.split('.')[0], 16)
            if v not in dentro: r.add(v)
        if base == 'jmp':
            for v in tabla(ops, a):
                if v not in dentro: r.add(v)
    return r

def traducir(f, ins, todas):
    dentro = set(a for a, _, _ in ins)
    destinos = set()
    for a, mn, ops in ins:
        if mn.startswith('b') and mn[1:3] in COND or mn.startswith('db') or mn in ('bra.b', 'bra.w', 'bra.s'):
            t = split_ops(ops)[-1]
            if re.match(r'^0x[0-9a-f]+$', t): destinos.add(int(t, 16))
        if mn == 'jmp':
            for t in tabla(ops, a): destinos.add(t)
    out = ['static void m_%x(void) {' % f, '    M_ENTRA(0x%x);' % f]
    def llamar(t):
        if t in envueltas: return 'h_%x();' % t
        if t not in todas: falta.add(t)
        return 'm_%x();' % t
    def salto(t):
        if t in dentro: return 'goto L_%x;' % t
        return '{ %s return; }' % llamar(t)
    for i, (a, mn, ops) in enumerate(ins):
        if a in destinos: out.append('L_%x:;' % a)
        o = [parse_op(s, a) for s in split_ops(ops)]
        base, _, suf = mn.partition('.')
        size = {'b': 1, 'w': 2, 'l': 4}.get(suf, 4)
        pre, post, c = [], [], []
        cm = '/* %x %s %s */' % (a, mn, ops)
        # ---------------------------------------------------------------
        if base in ('move', 'movea') and o[0].k not in ('SR', 'CCR') and o[1].k not in ('SR', 'CCR'):
            s = rd(o[0], size, pre, post)
            if base == 'movea' or o[1].k == 'A':
                v = '(uint32_t)(int32_t)(int16_t)%s' % s if size == 2 else s
                c.append('A[%d] = %s;' % (o[1].n, v))
            else:
                pre.append('%s v = %s;' % (CT[size], s))
                c += post; post = []
                c.append(nz('v', size) + ' fV = fC = 0;')
                c.append(wr(o[1], size, 'v', pre, post))
        elif base == 'move':   # SR/CCR
            if o[1].k == 'CCR':
                v = o[0].v
                c.append('fC = %d; fV = %d; fZ = %d; fN = %d; fX = %d;' % (v & 1, (v >> 1) & 1, (v >> 2) & 1, (v >> 3) & 1, (v >> 4) & 1))
            elif o[1].k == 'SR':
                if o[0].k == 'post': c.append('A[%d] += 2;' % o[0].n)
            elif o[0].k == 'SR':
                c.append('A[7] -= 2; m_wr16(A[7], 0x2000);')
        elif base == 'moveq':
            v = o[0].v & 0xFF
            v = v - 256 if v >= 128 else v
            c.append('D[%d] = (uint32_t)(%d); fN = %d; fZ = %d; fV = fC = 0;' % (o[1].n, v, v < 0, v == 0))
        elif base == 'lea':
            a2, p = ea(o[0], 4, pre); c.append('A[%d] = %s;' % (o[1].n, a2))
        elif base == 'pea':
            a2, p = ea(o[0], 4, pre); c.append('{ uint32_t t = %s; A[7] -= 4; m_wr32(A[7], t); }' % a2)
        elif base in ('add', 'addi', 'addq', 'sub', 'subi', 'subq', 'adda', 'suba'):
            es_suma = base.startswith('add')
            if o[1].k == 'A' or base in ('adda', 'suba'):
                s = rd(o[0], size, pre, post)
                if size == 2: s = '(uint32_t)(int32_t)(int16_t)%s' % s
                if o[0].k == 'imm' and base in ('addq', 'subq'): s = '%du' % o[0].v
                c.append('A[%d] %s= %s;' % (o[1].n, '+' if es_suma else '-', s))
            else:
                s = rd(o[0], size, pre, post)
                if base in ('addq', 'subq'): s = '(%s)%du' % (CT[size], o[0].v)
                pre.append('%s s = %s;' % (CT[size], s))
                d, w, p2 = rmw(o[1], size, pre)
                pre.append('%s d = %s;' % (CT[size], d))
                if es_suma:
                    c.append('%s r = (%s)(d + s);' % (CT[size], CT[size]))
                    c.append('fC = fX = r < d; fV = ((~(d ^ s) & (d ^ r)) & %s) != 0;' % SIGN[size])
                else:
                    c.append('%s r = (%s)(d - s);' % (CT[size], CT[size]))
                    c.append('fC = fX = s > d; fV = (((d ^ s) & (d ^ r)) & %s) != 0;' % SIGN[size])
                c.append(nz('r', size)); c.append(w('r')); c += post + p2; post = []
        elif base in ('cmp', 'cmpi', 'cmpa'):
            s = rd(o[0], size, pre, post)
            if base == 'cmpa':
                if size == 2: s = '(uint32_t)(int32_t)(int16_t)%s' % s
                size = 4
                d = 'A[%d]' % o[1].n
            else:
                d = rd(o[1], size, pre, post)
            pre.append('%s s = %s; %s d = %s;' % (CT[size], s, CT[size], d))
            c.append('%s r = (%s)(d - s); fC = s > d; fV = (((d ^ s) & (d ^ r)) & %s) != 0; %s' % (CT[size], CT[size], SIGN[size], nz('r', size)))
        elif base == 'tst':
            s = rd(o[0], size, pre, post)
            c.append('{ %s v = %s; %s fV = fC = 0; }' % (CT[size], s, nz('v', size)))
        elif base in ('and', 'andi', 'or', 'ori', 'eor', 'eori'):
            op = {'a': '&', 'o': '|', 'e': '^'}[base[0]]
            if o[1].k in ('CCR', 'SR'):
                v = o[0].v
                for bit, fl in ((0, 'fC'), (1, 'fV'), (2, 'fZ'), (3, 'fN'), (4, 'fX')):
                    if op == '&' and not (v >> bit) & 1: c.append('%s = 0;' % fl)
                    if op == '|' and (v >> bit) & 1: c.append('%s = 1;' % fl)
                    if op == '^' and (v >> bit) & 1: c.append('%s = !%s;' % (fl, fl))
            else:
                s = rd(o[0], size, pre, post)
                pre.append('%s s = %s;' % (CT[size], s))
                d, w, p2 = rmw(o[1], size, pre)
                c.append('%s r = (%s)(%s %s s); %s fV = fC = 0;' % (CT[size], CT[size], d, op, nz('r', size)))
                c.append(w('r')); c += post + p2; post = []
        elif base == 'clr':
            c.append(wr(o[0], size, '0', pre, post)); c.append('fN = 0; fZ = 1; fV = fC = 0;')
        elif base in ('neg', 'not'):
            d, w, p2 = rmw(o[0], size, pre)
            pre.append('%s d = %s;' % (CT[size], d))
            if base == 'neg':
                c.append('%s r = (%s)(0 - d); fC = fX = d != 0; fV = (d & r & %s) != 0; %s' % (CT[size], CT[size], SIGN[size], nz('r', size)))
            else:
                c.append('%s r = (%s)~d; fV = fC = 0; %s' % (CT[size], CT[size], nz('r', size)))
            c.append(w('r')); c += p2
        elif base == 'ext':
            n = o[0].n
            if size == 2: c.append('D[%d] = (D[%d] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)D[%d]; %s' % (n, n, n, nz('D[%d]' % n, 2)))
            else: c.append('D[%d] = (uint32_t)(int32_t)(int16_t)D[%d]; %s' % (n, n, nz('D[%d]' % n, 4)))
            c.append('fV = fC = 0;')
        elif base == 'swap':
            n = o[0].n
            c.append('D[%d] = (D[%d] << 16) | (D[%d] >> 16); %s fV = fC = 0;' % (n, n, n, nz('D[%d]' % n, 4)))
        elif base == 'exg':
            c.append('{ uint32_t t = %s; %s = %s; %s = t; }' % (reg(o[0]), reg(o[0]), reg(o[1]), reg(o[1])))
        elif base in ('mulu', 'muls'):
            s = rd(o[0], 2, pre, post); n = o[1].n
            if base == 'mulu': c.append('D[%d] = (uint32_t)(uint16_t)D[%d] * (uint32_t)%s;' % (n, n, s))
            else: c.append('D[%d] = (uint32_t)((int32_t)(int16_t)D[%d] * (int32_t)(int16_t)%s);' % (n, n, s))
            c.append(nz('D[%d]' % n, 4) + ' fV = fC = 0;')
        elif base in ('divu', 'divs'):
            s = rd(o[0], 2, pre, post); n = o[1].n
            if base == 'divu':
                c.append('{ uint32_t dv = %s; uint32_t q = D[%d] / dv, r = D[%d] %% dv; fC = 0;' % (s, n, n))
                c.append('  if (q > 0xFFFF) fV = 1; else { D[%d] = (r << 16) | q; fV = 0; %s } }' % (n, nz('q', 2)))
            else:
                c.append('{ int32_t dv = (int16_t)%s; int32_t q = (int32_t)D[%d] / dv, r = (int32_t)D[%d] %% dv; fC = 0;' % (s, n, n))
                c.append('  if (q > 32767 || q < -32768) fV = 1; else { D[%d] = ((uint32_t)(uint16_t)r << 16) | (uint16_t)q; fV = 0; %s } }' % (n, nz('(uint32_t)q', 2)))
        elif base in ('lsl', 'lsr', 'asl', 'asr', 'rol', 'ror', 'roxl', 'roxr'):
            if len(o) == 1: cnt, dst = '1', o[0]
            elif o[0].k == 'imm': cnt, dst = str(o[0].v), o[1]
            else: cnt, dst = '(D[%d] & 63)' % o[0].n, o[1]
            d, w, p2 = rmw(dst, size, pre)
            bits = size * 8
            pre.append('uint32_t v = %s; int n = %s;' % (d, cnt))
            M = MASK[size]
            if base == 'lsl':
                c.append('fC = 0; for (int k = 0; k < n; k++) { fC = fX = (v >> %d) & 1; v = (v << 1) & %s; }' % (bits - 1, M))
            elif base == 'asl':
                c.append('fC = 0; fV = 0; for (int k = 0; k < n; k++) { uint32_t o2 = v; fC = fX = (v >> %d) & 1; v = (v << 1) & %s; if ((o2 ^ v) & %s) fV = 1; }' % (bits - 1, M, SIGN[size]))
            elif base == 'lsr':
                c.append('fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v >>= 1; }')
            elif base == 'asr':
                c.append('fC = 0; for (int k = 0; k < n; k++) { fC = fX = v & 1; v = (v >> 1) | (v & %s); }' % SIGN[size])
            elif base == 'rol':
                c.append('fC = 0; for (int k = 0; k < n; k++) { fC = (v >> %d) & 1; v = ((v << 1) | fC) & %s; }' % (bits - 1, M))
            elif base == 'ror':
                c.append('fC = 0; for (int k = 0; k < n; k++) { fC = v & 1; v = (v >> 1) | (fC ? %s : 0); }' % SIGN[size])
            elif base == 'roxl':
                c.append('fC = fX; for (int k = 0; k < n; k++) { int o2 = (v >> %d) & 1; v = ((v << 1) | fX) & %s; fC = fX = o2; }' % (bits - 1, M))
            elif base == 'roxr':
                c.append('fC = fX; for (int k = 0; k < n; k++) { int o2 = v & 1; v = (v >> 1) | (fX ? %s : 0); fC = fX = o2; }' % SIGN[size])
            if base not in ('asl',): c.append('fV = 0;')
            c.append(nz('v', size)); c.append(w('v')); c += p2
        elif base in ('btst', 'bset', 'bclr', 'bchg'):
            bsz = 4 if o[1].k == 'D' else 1
            b = str(o[0].v % (bsz * 8)) if o[0].k == 'imm' else '(D[%d] & %d)' % (o[0].n, bsz * 8 - 1)
            d, w, p2 = rmw(o[1], bsz, pre)
            pre.append('uint32_t v = %s; uint32_t bm = 1u << %s;' % (d, b))
            c.append('fZ = (v & bm) == 0;')
            if base == 'bset': c.append(w('v | bm'))
            if base == 'bclr': c.append(w('v & ~bm'))
            if base == 'bchg': c.append(w('v ^ bm'))
            c += p2
        elif re.match(r'^s(t|f|eq|ne|cs|cc|mi|pl|hi|ls|ge|lt|gt|le|vs|vc)$', base):
            c.append(wr(o[0], 1, '(%s) ? 0xFF : 0' % COND[base[1:]], pre, post))
        elif base in ('abcd', 'sbcd'):
            # solo la forma -(Ay),-(Ax)
            sa, da = o[0].n, o[1].n
            pre.append('A[%d] -= 1; A[%d] -= 1;' % (sa, da))
            pre.append('int s = m_rd8(A[%d]), d = m_rd8(A[%d]);' % (sa, da))
            if base == 'abcd':
                c.append('int lo = (d & 15) + (s & 15) + fX, hi = (d >> 4) + (s >> 4); if (lo > 9) { lo -= 10; hi++; }')
                c.append('fC = fX = hi > 9; if (hi > 9) hi -= 10;')
            else:
                c.append('int lo = (d & 15) - (s & 15) - fX, hi = (d >> 4) - (s >> 4); if (lo < 0) { lo += 10; hi--; }')
                c.append('fC = fX = hi < 0; if (hi < 0) hi += 10;')
            c.append('uint8_t r = (uint8_t)((hi << 4) | lo); if (r) fZ = 0; m_wr8(A[%d], r);' % da)
        elif base == 'movem':
            regs = None
            if o[0].k == 'list':
                regs, dst = o[0].regs, o[1]
                orden = [('D', i) for i in range(8)] + [('A', i) for i in range(8)]
                lst = [r for r in orden if r in regs]
                if dst.k == 'pre':
                    for k2, n2 in reversed(lst):
                        c.append('A[%d] -= %d; %s(A[%d], (%s)%s[%d]);' % (dst.n, size, WR[size], dst.n, CT[size], k2, n2))
                else:
                    a2, p = ea(dst, size, pre)
                    c.append('{ uint32_t ad = %s;' % a2)
                    for k2, n2 in lst: c.append('  %s(ad, (%s)%s[%d]); ad += %d;' % (WR[size], CT[size], k2, n2, size))
                    c.append('}')
            else:
                regs, src = o[1].regs, o[0]
                orden = [('D', i) for i in range(8)] + [('A', i) for i in range(8)]
                lst = [r for r in orden if r in regs]
                if src.k == 'post':
                    for k2, n2 in lst:
                        v = '%s(A[%d])' % (RD[size], src.n)
                        if size == 2: v = '(uint32_t)(int32_t)(int16_t)' + v
                        if size == 2 and k2 == 'D': c.append('D[%d] = (D[%d] & 0xFFFF0000u) | m_rd16(A[%d]); A[%d] += 2;' % (n2, n2, src.n, src.n) if False else '%s[%d] = %s; A[%d] += %d;' % (k2, n2, v, src.n, size))
                        else: c.append('%s[%d] = %s; A[%d] += %d;' % (k2, n2, v, src.n, size))
                else:
                    a2, p = ea(src, size, pre)
                    c.append('{ uint32_t ad = %s;' % a2)
                    for k2, n2 in lst:
                        v = '%s(ad)' % RD[size]
                        if size == 2: v = '(uint32_t)(int32_t)(int16_t)' + v
                        c.append('  %s[%d] = %s; ad += %d;' % (k2, n2, v, size))
                    c.append('}')
        elif base in ('bra', 'bsr') or (base.startswith('b') and base[1:] in COND):
            t = o[0].v
            if base == 'bsr': c.append(llamar(t))
            elif base == 'bra': c.append(salto(t))
            else: c.append('if (%s) %s' % (COND[base[1:]], salto(t)))
        elif base.startswith('db') and base[2:] in COND and base not in ('dbf', 'dbra'):
            n = o[0].n; t = o[1].v
            c.append('if (!(%s)) { uint16_t w = (uint16_t)(D[%d] - 1); D[%d] = (D[%d] & 0xFFFF0000u) | w; if (w != 0xFFFF) %s }' % (COND[base[2:]], n, n, n, salto(t)))
        elif base in ('dbf', 'dbra'):
            n = o[0].n; t = o[1].v
            c.append('{ uint16_t w = (uint16_t)(D[%d] - 1); D[%d] = (D[%d] & 0xFFFF0000u) | w; if (w != 0xFFFF) %s }' % (n, n, n, salto(t)))
        elif base == 'jsr':
            if o[0].k == 'abs': c.append(llamar(o[0].v))
            else: raise Exception('jsr indirecto en %x' % a)
        elif base == 'jmp':
            if o[0].k == 'abs': c.append(salto(o[0].v))
            elif o[0].k == 'pcidx':
                b0 = o[0].v; xr = ('D[%d]' if o[0].xk == 'D' else 'A[%d]') % o[0].xn
                c.append('switch ((uint16_t)%s) {' % xr)
                k = 0
                while True:
                    w0 = rw16(b0 + 4 * k)
                    if w0 != 0x6000: break
                    t = b0 + 4 * k + 2 + rs16(b0 + 4 * k + 2)
                    c.append('  case %d: %s' % (4 * k, salto(t)))
                    k += 1
                c.append('  default: printf("tabla de saltos %x: %%u\\n", (unsigned)(uint16_t)%s); return; }' % (a, xr))
            else: raise Exception('jmp indirecto en %x' % a)
        elif base in ('rts', 'rte'):
            c.append('return;')
        elif base == 'trap':
            c.append('m_trap(%d); return;' % o[0].v)
        elif base == 'nop':
            pass
        else:
            raise Exception('instrucción no soportada: %s %s en %x' % (mn, ops, a))
        cuerpo = pre + c + post
        out.append('    %s { %s }' % (cm, ' '.join(cuerpo)))
    # caída al final de la lista (el cuerpo sigue en otra función)
    a, mn, ops = ins[-1]
    if mn.split('.')[0] not in ('rts', 'rte', 'bra', 'jmp', 'trap'):
        sig = min([g for g in todas if g > a], default=None)
        out.append('    %s' % ('m_%x();' % sig if sig else '/* fin */'))
    out.append('}')
    return '\n'.join(out)

if __name__ == '__main__':
    raices = [int(x, 16) for x in open(sys.argv[3] + '.raices').read().split()]
    vis = set(); pila = list(raices)
    while pila:
        f = pila.pop()
        if f in vis or f in envueltas: continue
        vis.add(f)
        if f not in funcs: falta.add(f); continue
        pila += list(salidas(f, funcs[f]))
    lista = sorted(vis)
    todas = set(lista) | set(funcs)
    cods = []
    for f in sorted(lista):
        if f not in funcs: falta.add(f); continue
        cods.append(traducir(f, funcs[f], todas))
    with open(salida, 'w', encoding='utf-8') as fo:
        fo.write('// Generado por traductor.py a partir del desensamblado del motor: no editar a mano.\n')
        fo.write('#ifndef M_ENTRA\n#define M_ENTRA(x)\n#endif\n')
        for f in sorted(lista):
            if f in funcs: fo.write('static void m_%x(void);\n' % f)
        fo.write('\n'.join(cods) + '\n')
    if falta: print('FALTAN:', ' '.join('%x' % x for x in sorted(falta)))
