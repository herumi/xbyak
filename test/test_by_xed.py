import re
import math
import sys

tREG = 0
tXMM = 1
tYMM = 2
tZMM = 3
tMASK = 4
tTMM = 5
tBSR = 6

g_xmmTbl = '''
xmm0 xmm1 xmm2 xmm3 xmm4 xmm5 xmm6 xmm7
xmm8 xmm9 xmm10 xmm11 xmm12 xmm13 xmm14 xmm15
xmm16 xmm17 xmm18 xmm19 xmm20 xmm21 xmm22 xmm23
xmm24 xmm25 xmm26 xmm27 xmm28 xmm29 xmm30 xmm31
ymm0 ymm1 ymm2 ymm3 ymm4 ymm5 ymm6 ymm7
ymm8 ymm9 ymm10 ymm11 ymm12 ymm13 ymm14 ymm15
ymm16 ymm17 ymm18 ymm19 ymm20 ymm21 ymm22 ymm23
ymm24 ymm25 ymm26 ymm27 ymm28 ymm29 ymm30 ymm31
zmm0 zmm1 zmm2 zmm3 zmm4 zmm5 zmm6 zmm7
zmm8 zmm9 zmm10 zmm11 zmm12 zmm13 zmm14 zmm15
zmm16 zmm17 zmm18 zmm19 zmm20 zmm21 zmm22 zmm23
zmm24 zmm25 zmm26 zmm27 zmm28 zmm29 zmm30 zmm31
'''.split()

g_tmmTbl = '''
tmm0 tmm1 tmm2 tmm3 tmm4 tmm5 tmm6 tmm7
'''.split()

g_bsrTbl = '''
bsr0
'''.split()

g_regTblStr = '''
eax ecx edx ebx esp ebp esi edi
ax cx dx bx sp bp si di
al cl dl bl ah ch dh bh
k1 k2 k3 k4 k5 k6 k7
rax rcx rdx rbx rsp rbp rsi rdi r8 r9 r10 r11 r12 r13 r14 r15
r16 r17 r18 r19 r20 r21 r22 r23 r24 r25 r26 r27 r28 r29 r30 r31
r8d r9d r10d r11d r12d r13d r14d r15d
r16d r17d r18d r19d r20d r21d r22d r23d r24d r25d r26d r27d r28d r29d r30d r31d
r8w r9w r10w r11w r12w r13w r14w r15w
r16w r17w r18w r19w r20w r21w r22w r23w r24w r25w r26w r27w r28w r29w r30w r31w
r8b r9b r10b r11b r12b r13b r14b r15b
r16b r17b r18b r19b r20b r21b r22b r23b r24b r25b r26b r27b r28b r29b r30b r31b
'''

g_ext8bitRegTbl = '''
spl bpl sil dil
'''.split()

g_regTbl = g_regTblStr.split()+g_ext8bitRegTbl+g_tmmTbl+g_xmmTbl+g_bsrTbl

# name -> position in its line (0-origin) for names without a trailing number
g_regIdxTbl = {}
for line in g_regTblStr.splitlines():
  for i, name in enumerate(line.split()):
    g_regIdxTbl[name] = (i, False)
for i, name in enumerate(g_ext8bitRegTbl):
  g_regIdxTbl[name] = (i + 4, True)

class Reg:
  def __init__(self, s):
    """
    name: register name
    bit:  bit length
    type: tREG, tMMX, ...
    ext8bit: True if spl, bpl, ...
    """
    self.name = s
    m = re.search(r'(\d+)', s)
    if m:
      self.idx = int(m.group(1))
      self.ext8bit = False
      if s == 'bsr0':
        self.type = tBSR
        self.bit = 1024
      elif s[0] == 'k':
        self.type = tMASK
        self.bit = 64
      elif s[0] == 'r':
        self.type = tREG
        if s[-1] == 'b':
          self.bit = 8
        elif s[-1] == 'w':
          self.bit = 16
        elif s[-1] == 'd':
          self.bit = 32
        else:
          self.bit = 64
      elif s[0] == 'x':
        self.type = tXMM
        self.bit = 128
      elif s[0] == 'y':
        self.type = tYMM
        self.bit = 256
      elif s[0] == 'z':
        self.type = tZMM
        self.bit = 512
      elif s[0] == 't':
        self.type = tTMM
        self.bit = 1024
    else:
      self.idx, self.ext8bit = g_regIdxTbl.get(s, (-1,False))
      self.type = tREG
      if self.ext8bit or s[1] in ['h', 'l']:
        self.bit = 8
      elif len(s) == 3:
        if s[0] == 'r':
          self.bit = 64
        else:
          self.bit = 32
      else:
        self.bit = 16
  def __str__(self):
    return self.name
  def __eq__(self, rhs):
    return self.name == rhs.name
  def __lt__(self, rhs):
    return self.name < rhs.name

# define global constants
for e in g_regTbl:
  globals()[e] = Reg(e)

g_maskTbl = [k1, k2, k3, k4, k5, k6, k7]

g_replaceCharTbl = '{}();|,'
g_replaceChar = str.maketrans(g_replaceCharTbl, ' '*len(g_replaceCharTbl))
g_sizeTbl = ['byte', 'word', 'dword', 'qword', 'xword', 'yword', 'zword']
g_xedSizeTbl = ['xmmword', 'ymmword', 'zmmword']
g_attrTbl = ['T_sae', 'T_rn_sae', 'T_rd_sae', 'T_ru_sae', 'T_rz_sae', 'T_z', 'T_nf', 'T_zu']
# xed <= v2026.08.23 shows 'vaddpd ymm1{rne-sae}, ymm2, ymm3' and
# xed >= v2026.11.29 shows 'vaddpd ymm1, ymm2, ymm3, {rn-sae}'.
g_attrXedTbl = {
  'sae': 'T_sae',
  'rne-sae': 'T_rn_sae',
  'rn-sae': 'T_rn_sae',
  'rd-sae': 'T_rd_sae',
  'ru-sae': 'T_ru_sae',
  'rz-sae': 'T_rz_sae',
  'z': 'T_z',
}

class Attr:
  def __init__(self, s):
    self.name = s
  def __str__(self):
    return self.name
  def __eq__(self, rhs):
    return self.name == rhs.name
  def __lt__(self, rhs):
    return self.name < rhs.name

for e in g_attrTbl:
  globals()[e] = Attr(e)

def newReg(s):
  if type(s) == str:
    return Reg(s)
  return s

class Memory:
  def __init__(self, size=0, base=None, index=None, scale=0, disp=0, broadcast=0, rip=False):
    self.size = size
    self.base = newReg(base)
    self.index = newReg(index)
    self.scale = scale
    self.disp = disp
    self.broadcast = broadcast
    self.rip = rip

  def __str__(self):
    if self.rip:
      return f'[rip+{hex(self.disp)}]'
    if self.size == 0:
      s = 'ptr'
    else:
      idx = self.size * max(self.broadcast, 1)
      s = g_sizeTbl[int(math.log2(idx))]
    if self.broadcast > 0:
      s += '_b'
    s += ' ['
    needPlus = False
    if self.base:
      s += str(self.base)
      needPlus = True
    if self.index:
      if needPlus:
        s += '+'
      s += str(self.index)
      if self.scale > 1:
        s += f'*{self.scale}'
      needPlus = True
    if self.disp:
      if needPlus:
        s += '+'
      s += hex(self.disp)
    s += ']'
    return s

  # Xbyak uses 'ptr' when it can be automatically detected, so we should consider this in the comparison.
  def __eq__(self, rhs):
    if self.broadcast > rhs.broadcast:
      return rhs == self
    assert(self.broadcast <= rhs.broadcast)
    if self.broadcast == 0:
      if rhs.broadcast > 0: return False
      # Xbyak uses 'ptr' when it is automatically detected.
      # Therefore, the comparison is true if 'ptr' (i.e., size = 0) is used.
      if 0 < self.size and 0 < rhs.size and self.size != rhs.size: return False
    if self.broadcast == 1: # _b
      if rhs.broadcast == 1: # compare ptr_b with ptr_b
        if self.size != rhs.size:
          return False
      if self.size > 0 and (self.size != rhs.size * rhs.broadcast): # compare ptr_b with {1toX}
        return False
    else:
      if self.broadcast != rhs.broadcast: return False
    r = self.base == rhs.base and self.index == rhs.index and self.scale == rhs.scale and self.disp == rhs.disp
    return r

def parseBroadcast(s):
  if '_b' in s:
    return (s.replace('_b', ''), 1)
  r = re.search(r'({1to(\d+)})', s)
  if not r:
    return (s, 0)
  return (s.replace(r.group(1), ''), int(r.group(2)))

def parseMemory(s, broadcast=0):
  org_s = s

  s = s.replace(' ', '').lower()

  size = 0
  base = index = None
  scale = 0
  disp = 0

  if broadcast == 0:
    (s, broadcast) = parseBroadcast(s)

  # Parse size
  for i in range(len(g_sizeTbl)):
    w = g_sizeTbl[i]
    if s.startswith(w):
      size = 1<<i
      s = s[len(w):]
      break

  if size == 0:
    for i in range(len(g_xedSizeTbl)):
      w = g_xedSizeTbl[i]
      if s.startswith(w):
        size = 1<<(i+4)
        s = s[len(w):]
        break

  # Remove 'ptr' if present
  if s.startswith('ptr'):
    s = s[3:]

  if s.startswith('_b'):
    broadcast = 1
    s = s[2:]

  # Extract the content inside brackets
  r = re.match(r'\[(.*)\]', s)
  if not r:
    raise ValueError(f'bad format {org_s=}')

  # check rip
  expr = r.group(1)
  r = re.match(r'rip\+([a-fx0-9]+)', expr)
  if r:
    b = 16 if r.group(1).startswith('0x') else 10
    disp = int(r.group(1), b)
    return Memory(size, base, index, scale, disp, broadcast, True)

  # Parse components
  elems = re.findall(r'([a-z0-9]+)(?:\*([0-9]+))?|([+-])', expr)

  for i, e in enumerate(elems):
    if e[2]: # This is a '+' or '-' sign
      continue

    if e[0] in g_regTbl:
      if base is None and (not e[1] or int(e[1]) == 1):
        base = e[0]
      elif index is None:
        index = e[0]
        scale = int(e[1]) if e[1] else 1
      else:
        raise ValueError(f'bad format2 {s=}')
    else:
      sign = -1 if i > 0 and elems[i-1][2] == '-' else 1
      b = 16 if e[0].startswith('0x') else 10
      disp += sign * int(e[0], b)

  return Memory(size, base, index, scale, disp, broadcast)

def normalizeName(s):
  # and_, or_, not_, etc.
  s = s.rstrip('_')
  if s == 'sal':
    return 'shl'
  return s

# name -> (position of the GPR operand, bit length accepted on the Xbyak side)
# xed disassembles the GPR operand of these instructions as a 32-bit register.
g_gprAliasTbl = {
  'vpbroadcastb': (1, 8),
  'vpbroadcastw': (1, 16),
  'vpextrb': (0, 64),
  'vpextrw': (0, 64),
}

class Nmemonic:
  def __init__(self, name, args=[], attrs=[]):
    self.name = name
    self.args = args
    attrs.sort()
    self.attrs = attrs
  def __str__(self):
    s = f'{self.name}('
    for i in range(len(self.args)):
      if i > 0:
        s += ', '
      s += str(self.args[i])
      if i == 0 and self.attrs:
        for e in self.attrs:
          s += f'|{e}'
    s += ');'
    return s
  def __eq__(self, rhs):
    lhs_name = normalizeName(self.name)
    rhs_name = normalizeName(rhs.name)
    if not(lhs_name == rhs_name and self.attrs == rhs.attrs):
      return False
    # xed shows the GPR operand of these instructions as a 32-bit register
    # even if Xbyak takes an 8/16/64-bit one
    # (e.g. vpbroadcastb(xmm5, bl) is disassembled as vpbroadcastb xmm5, ebx),
    # so compare only the register index in that case.
    alias = g_gprAliasTbl.get(lhs_name)
    if alias and len(self.args) == len(rhs.args):
      (pos, bit) = alias
      if pos < len(self.args):
        lhs_r = self.args[pos]
        rhs_r = rhs.args[pos]
        if (isinstance(lhs_r, Reg) and isinstance(rhs_r, Reg)
            and lhs_r.type == tREG and rhs_r.type == tREG
            and lhs_r.bit == bit and rhs_r.bit == 32
            and lhs_r.idx == rhs_r.idx):
          return self.args[:pos] + self.args[pos+1:] == rhs.args[:pos] + rhs.args[pos+1:]
    return self.args == rhs.args

def parseNmemonic(s):
  args = []
  attrs = []

  # ignore addr32
  ignoreTbl = ['addr32']
  for w in ignoreTbl:
    if s.startswith(w):
      s = s[len(w):]

  # remove Xbyak::{Evex,Vex}Encoding
  r = re.search(r'(,[^,]*Encoding)', s)
  if r:
    s = s.replace(r.group(1), '')

  (s, broadcast) = parseBroadcast(s)

  # replace xm0 with xmm0
  while True:
    r = re.search(r'([xyz])m(\d\d?)', s)
    if not r:
      break
    s = s.replace(r.group(0), r.group(1) + 'mm' + r.group(2))

  # check 'zmm0{k7}'
  r = re.search(r'({k[1-7]})', s)
  if r:
    idx = int(r.group(1)[2])
    attrs.append(g_maskTbl[idx-1])
    s = s.replace(r.group(1), '')
  # check 'zmm0|k7'
  r = re.search(r'(\|\s*k[1-7])', s)
  if r:
    idx = int(r.group(1)[-1])
    attrs.append(g_maskTbl[idx-1])
    s = s.replace(r.group(1), '')
  # xed shows the NF flag as a '{nf}' prefix (e.g. {nf} imul ax, cx, 0x1234)
  if '{nf}' in s:
    attrs.append(Attr('T_nf'))
    s = s.replace('{nf}', '')
  # xed shows the dfv of ccmp/ctest as '{dfv=of,sf,zf,cf}' ('{dfv=}' if dfv=0)
  r = re.search(r'({dfv=([a-z,]*)})', s)
  if r:
    dfv = 0
    for flag in r.group(2).split(','):
      if flag:
        dfv |= {'of': 8, 'sf': 4, 'zf': 2, 'cf': 1}[flag]
    attrs.append(Attr(f'{dfv=}'))
    s = s.replace(r.group(1), '')

  s = s.translate(g_replaceChar)

  # reconstruct memory string
  v = []
  inMemory = False
  for e in s.split():
    if inMemory:
      v[-1] += e
      if ']' in e:
        inMemory = False
    else:
      v.append(e)
      if e in g_sizeTbl or e in g_xedSizeTbl or e.startswith('ptr'):
        v[-1] += ' ' # to avoid 'byteptr'
        if ']' not in v[-1]:
          inMemory = True

  name = v[0]
  # xed fuses the ZU flag into the mnemonic (imulzu, setzub, ...).
  # Xbyak expresses it as reg|T_zu, so map the xed name back to the plain one.
  if name == 'imulzu':
    name = 'imul'
    attrs.append(Attr('T_zu'))
  elif name.startswith('setzu'):
    name = 'set' + name[5:]
    attrs.append(Attr('T_zu'))
  for e in v[1:]:
    if e.startswith('0x'):
      args.append(int(e, 16))
    elif e[0] in '0123456789':
      args.append(int(e))
    elif e in g_attrTbl:
      attrs.append(Attr(e))
    elif e in g_attrXedTbl:
      attrs.append(Attr(g_attrXedTbl[e]))
    elif e in g_regTbl:
      args.append(Reg(e))
    # xed special format : xmm8+3
    elif e[:-2] in g_xmmTbl and e.endswith('+3'):
      args.append(Reg(e[:-2]))
    # zmm?+1 (top1pd)
    elif e[:-2] in g_xmmTbl and e.endswith('+1') and e.startswith('zmm'):
      args.append(Reg(e[:-2]))
    # tmm?+1
    elif e[:-2] in g_tmmTbl and e.endswith('+1'):
      args.append(Reg(e[:-2]))
    # k?+1 (vp2intersect)
    elif e.endswith('+1') and e[:-2] in g_regTbl and Reg(e[:-2]).type == tMASK:
      args.append(Reg(e[:-2]))
    else:
      args.append(parseMemory(e, broadcast))
  # bsr0 of bsrinit is implicit. xed <= v2026.08.23 shows 'bsrinit bsr0' and
  # xed >= v2026.11.29 shows 'bsrinit', so drop it.
  if name == 'bsrinit':
    args = []
  # ccmp/ctest always take two operands, so a third argument on the Xbyak side
  # is the dfv (default 0 if omitted). The xed side is handled by '{dfv=...}' above.
  if name.startswith('ccmp') or name.startswith('ctest'):
    if not any(a.name.startswith('dfv=') for a in attrs):
      dfv = args.pop() if len(args) == 3 else 0
      attrs.append(Attr(f'{dfv=}'))
  # xed shows the opmask of gather/scatter as an operand
  # (e.g. vpgatherdd xmm5, k7, dword ptr [...]), so move it to attrs.
  if 'gather' in name or 'scatter' in name:
    for i, e in enumerate(args):
      if isinstance(e, Reg) and e.type == tMASK:
        attrs.append(e)
        del args[i]
        break
  return Nmemonic(name, args, attrs)

def loadFile(name):
  with open(name) as f:
    r = []
    for line in f.read().split('\n'):
      if line:
        if line[0] == '#' or line.startswith('//'):
          continue
        r.append(line)
    return r

# remove top 5 information
# e.g. XDIS 0: AVX512    AVX512EVEX 62F1E91858CB             vaddpd ymm1{rne-sae}, ymm2, ymm3
def removeExtraInfo(s):
  v = s.split()
  return ' '.join(v[5:])

def run(cppText, xedText):
  cpp = loadFile(cppText)
  xed = loadFile(xedText)
  n = len(cpp)
  if n != len(xed):
    raise Exception(f'different line {n} {len(xed)}')

  for i in range(n):
    line1 = cpp[i]
    line2 = removeExtraInfo(xed[i])
    m1 = parseNmemonic(line1)
    m2 = parseNmemonic(line2)

    assertEqual(m1, m2, f'{i+1}')
  print('run ok', n)

def assertEqualStr(a, b, msg=None):
  if str(a) != str(b):
    raise Exception(f'assert fail {msg}:', str(a), str(b))

def assertEqual(a, b, msg=None):
  if a != b:
    raise Exception(f'assert fail {msg}:', str(a), str(b))

def MemoryTest():
  tbl = [
    (Memory(0, rax), 'ptr [rax]'),
    (Memory(4, rax), 'dword [rax]'),
    (Memory(8, rax, rcx), 'qword [rax+rcx]'),
    (Memory(8, rax, rcx, 4), 'qword [rax+rcx*4]'),
    (Memory(8, None, rcx, 4), 'qword [rcx*4]'),
    (Memory(8, rax, None, 0, 5), 'qword [rax+0x5]'),
    (Memory(8, None, None, 0, 255), 'qword [0xff]'),
    (Memory(0, r8, r9, 1, 32), 'ptr [r8+r9+0x20]'),
  ]
  for (m, expected) in tbl:
    assertEqualStr(m, expected)

  assertEqual(Memory(16, rax), Memory(0, rax))

def parseMemoryTest():
  print('parseMemoryTest')
  tbl = [
    ('[]', Memory()),
    ('[rax]', Memory(0, rax)),
    ('ptr[rax]', Memory(0, rax)),
    ('ptr_b[rax]', Memory(0, rax, broadcast=1)),
    ('dword[rbx]', Memory(4, rbx)),
    ('xword ptr[rcx]', Memory(16, rcx)),
    ('xmmword ptr[rcx]', Memory(16, rcx)),
    ('xword ptr[rdx*8]', Memory(16, None, rdx, 8)),
    ('[12345]', Memory(0, None, None, 0, 12345)),
    ('[0x12345]', Memory(0, None, None, 0, 0x12345)),
    ('yword [rax+rdx*4]', Memory(32, rax, rdx, 4)),
    ('zword [rax+rdx*4+123]', Memory(64, rax, rdx, 4, 123)),
    ('xword_b [rax]', Memory(16, rax, None, 0, 0, 1)),
    ('dword [rax]{1to4}', Memory(16, rax, None, 0, 0, 1)),
    ('yword_b [rax]', Memory(32, rax, None, 0, 0, 1)),
    ('dword [rax]{1to8}', Memory(32, rax, None, 0, 0, 1)),
  ]
  for (s, expected) in tbl:
    my = parseMemory(s)
    assertEqualStr(my, expected)

  print('compare test')
  tbl = [
    ('ptr[rax]', 'dword[rax]', True),
    ('byte[rax]', 'dword[rax]', False),
    ('yword_b[rax]', 'dword [rax]{1to8}', True),
    ('yword_b[rax]', 'word [rax]{1to16}', True),
    ('zword_b[rax]', 'word [rax]{1to32}', True),
    ('zword_b[rax]', 'word [rax]{1to16}', False),
    ('dword [rax]{1to2}', 'dword [rax] {1to4}', False),
    ('zword_b[rax]', 'xword_b [rax]', False),
    ('ptr_b[rax]', 'word [rax]{1to32}', True), # ignore size
  ]
  for (lhs, rhs, eq) in tbl:
    a = parseMemory(lhs)
    b = parseMemory(rhs)
    if eq:
      assertEqual(a, b)
      assertEqual(b, a)
    else:
      assert(parseMemory(lhs) != parseMemory(rhs))

def parseNmemonicTest():
  print('parseNmemonicTest')
  tbl = [
    ('vaddpd(ymm1, ymm2, ymm3 |T_rn_sae);', Nmemonic('vaddpd', [ymm1, ymm2, ymm3], [T_rn_sae])),
    ('vaddpd ymm1{rne-sae}, ymm2, ymm3', Nmemonic('vaddpd', [ymm1, ymm2, ymm3], [T_rn_sae])),
    ('mov(rax, dword ptr [rcx + rdx * 8 ] );', Nmemonic('mov', [rax, Memory(4, rcx, rdx, 8)])),
    ('mov(rax, ptr [rcx + rdx * 8 ] );', Nmemonic('mov', [rax, Memory(0, rcx, rdx, 8)])),
    ('vcmppd(k1, ymm2, ymm3 |T_sae, 3);', Nmemonic('vcmppd', [k1, ymm2, ymm3, 3], [T_sae])),
    ('vcmppd k1{sae}, ymm2, ymm3, 0x3', Nmemonic('vcmppd', [k1, ymm2, ymm3, 3], [T_sae])),
    ('vaddpd ymm1, ymm2, ymm3, {rn-sae}', Nmemonic('vaddpd', [ymm1, ymm2, ymm3], [T_rn_sae])),
    ('vaddsh xmm0{k5}{z}, xmm15, xmm3, {rd-sae}', Nmemonic('vaddsh', [xmm0, xmm15, xmm3], [k5, T_z, T_rd_sae])),
    ('vcmppd k1, ymm2, ymm3, {sae}, 0x3', Nmemonic('vcmppd', [k1, ymm2, ymm3, 3], [T_sae])),
    ('v4fmaddps zmm1, zmm8+3, xmmword ptr [rdx+0x40]', Nmemonic('v4fmaddps', [zmm1, zmm8, Memory(16, rdx, None, 0, 0x40)])),
    ('vp4dpwssd zmm23{k7}{z}, zmm1+3, xmmword ptr [rax+0x40]', Nmemonic('vp4dpwssd', [zmm23, zmm1, Memory(16, rax, None, 0, 0x40)], [k7, T_z])),
    ('v4fnmaddps(zmm5 | k5, zmm2, ptr [rcx + 0x80]);', Nmemonic('v4fnmaddps', [zmm5, zmm2, Memory(0, rcx, None, 0, 0x80)], [k5])),
    ('vpcompressw(zmm30 | k2 |T_z, zmm1);', Nmemonic('vpcompressw', [zmm30, zmm1], [k2, T_z])),
    ('vpcompressw zmm30{k2}{z}, zmm1', Nmemonic('vpcompressw', [zmm30, zmm1], [k2, T_z])),
    ('vpshldw(xmm9|k3|T_z, xmm2, ptr [rax + 0x40], 5);', Nmemonic('vpshldw', [xmm9, xmm2, Memory(0, rax, None, 0, 0x40), 5], [k3, T_z])),
    ('vpshrdd(xmm5|k3|T_z, xmm2, ptr_b [rax + 0x40], 5);', Nmemonic('vpshrdd', [xmm5, xmm2, Memory(0, rax, None, 0, 0x40, 1), 5], [k3, T_z])),
    ('vpshrdd xmm5{k3}{z}, xmm2, dword ptr [rax+0x40]{1to4}, 0x5', Nmemonic('vpshrdd', [xmm5, xmm2, Memory(0, rax, None, 0, 0x40, 4), 5], [k3, T_z])),
    ('vcmpph(k1, xmm15, ptr[rax+64], 1);', Nmemonic('vcmpph', [k1, xmm15, Memory(0, rax, None, 0, 64), 1])),
    ('bsrinit(bsr0);', Nmemonic('bsrinit', [])),
    ('bsrinit bsr0', Nmemonic('bsrinit', [])),
    ('bsrinit', Nmemonic('bsrinit', [])),
  ]
  for (s, expected) in tbl:
    e = parseNmemonic(s)
    assertEqual(e, expected)

def test():
  print('test start')
  MemoryTest()
  parseMemoryTest()
  parseNmemonicTest()
  print('test end')

def main():
  if len(sys.argv) == 2 and sys.argv[1] == 'test':
    test()
  elif len(sys.argv) == 3:
    run(sys.argv[1], sys.argv[2])
  else:
    print(f'{__name__} <cpp-text> <xed-text> # compare cpp-text and xed-text generated by xed')
    print(f'{__name__} test # for test')

if __name__ == '__main__':
  main()
