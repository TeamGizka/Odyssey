"""Keeper-election dead filler generator (debt: keeper-election-dead-filler).

    python scripts/keeperfill/generate.py <output dir>

Writes one source file per unit of levers.json (<name>.cpp) into <output dir>, which is a folder of the build tree.
They hold DEAD functions only: never referenced, discarded by /OPT:REF, absent from the image.
With no units in levers.json nothing is generated and the build is the one of the source tree alone.

Why: LINK 7.10 /OPT:ICF elects the keeper of every folded group by an unstable sort over ALL COMDATs of the link, dead
ones included (sort key = relocation count, raw size), once each for .text, .text$x (the unwind handlers), .xdata$x
(their tables) and .rdata. The original's dead COMDAT inventory is not recoverable, so the elections are steered with
dead filler of chosen keys. The filler stands in units of its own because the tool list ("Rich" header) of the
original counts 18 more C++ objects than the units of this tree give. No build names those units: their file names are inferred.

The lists are solved for one frozen tree. Any change of a COMDAT anywhere in the link (a function added, removed,
resized or moved, a unit moved on the link line, another library or option) needs a new solve.

The text is generated: the repository keeps this script and levers.json. The output is a pure function of the two (no
time stamps, LF line ends, rewritten only when its content changes; a unit that left levers.json is removed). CMake
runs this at configure time and compiles each unit in front of the source its "before" names, which is its place on
the link line (cmake/KeeperFill.cmake). To stop using it: -DJADE_KEEPER_FILL=OFF.

levers.json: {"units": [{"name": ..., "before": ..., "fill": [filler, ...]}, ...]}. A filler is a list; the numbers after its
form are the sort keys (relocations, raw size) it was solved with, kept for checking an object against the plan.

Filler forms (keys measured with cl 13.10.3077 /O2 /GS /EHsc /G7):
  ["plain", r, s, stores, sums, calls, reads, ret]
        int F(int* pnData, int nValue): that many constant stores, += statements, reads of g_nScreenWidth and calls of
        operator delete, and one of the returns of RETURNS. Sets r through the calls and reads, s through the rest.
  ["member", r, s, i]
        member function i of MEMBERS in a small class: the shortest bodies, which "plain" cannot reach.
  ["steps", r, s, letters, result, arguments]
        a member function with one line of STEPS per letter and a result of RESULTS.
  ["frame", r, s, xr, xs, dr, ds, items, letter]
        void F(int nWhich) with CExoString locals, one item of ITEMS per letter of <items>. The locals need unwinding, so
        the function also has a handler (.text$x, key xr, xs) and a table (.xdata$x, key dr, ds). <letter> goes into the
        local names: the names decide the frame layout, and so the size, of a few of them.
  ["guard", r, s, xr, xs, dr, ds, blocks, calls]
        that many try blocks with catch (...): a handler without anything to unwind, the shortest there is.
  ["throw", r, s, bases]
        throws a class of its own with that many bases: entries of the .xdata$x election alone, without a handler: one for each type it can be
        caught as, the list of them (key n, 4 + 4n) and what is thrown.
  ["text", r, s, number, length]
        returns a string of its own of that length: one more entry of the .rdata election.
  ["names", r, s, part]
        for a unit ahead of the first object of the link line: it names the runtime functions in the order in which that object (aimaster) names
        them, so that the linker loads the members of the libraries in the order it has without fillers. Part 0 stands first in the unit,
        part 1 behind the first function with a handler. A third number: so many calls more in part 0, for a higher key.
  ["block", r, s, calls, near, far, bytes]
        that many calls of operator delete and constant stores of 7, 10 and 4 bytes: every size from a small one up, for the
        frame in front of the first object.
  ["handler", r, s, form, ...]
        the filler of that form, written into .text$x: an entry of the election of the unwind handlers alone.
  ["scope", r, s, pointers, numbers]
        constant data in .xdata$x: an entry of the election of the handlers' tables alone.
  ["table", r, s, slots]
        the constructor of a class of that many pure virtual functions: its table is an entry with relocations of the
        .rdata election.
Unlike the filler of the KotOR II tree these are not variadic self-callers: cl 13.10 reaches the small keys only with
ordinary bodies. Nothing calls them, so inlining does not arise. They name only what the program already has
(CExoString's constructor and destructor, operator new and delete, g_nScreenWidth), so they add no undefined symbol, no
library member, no data and no start-up entry.
Tier B literal finish with declared filler; the dead code is to be reconstructed later."""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEBT = 'keeper-election-dead-filler'

HEAD = '''// GENERATED by scripts/keeperfill/generate.py from levers.json. Do not edit, do not commit.
// Keeper-election dead filler (debt %s): dead functions, never referenced, discarded by /OPT:REF.
// They only steer which copy of equal functions LINK 7.10 /OPT:ICF keeps. This is not code of the game.

#include "exobase.h"

extern int g_nScreenWidth;
extern "C" int __cdecl _purecall();

#pragma section(".xdata$x", read)
#define KFILL_W1(n) p[n] = 0x1000 + (n);
#define KFILL_W4(n) KFILL_W1(n) KFILL_W1(n + 1) KFILL_W1(n + 2) KFILL_W1(n + 3)
#define KFILL_W16(n) KFILL_W4(n) KFILL_W4(n + 4) KFILL_W4(n + 8) KFILL_W4(n + 12)
#define KFILL_B1(n) ((char*)p)[n] = (n);
#define KFILL_B4(n) KFILL_B1(n) KFILL_B1(n + 1) KFILL_B1(n + 2) KFILL_B1(n + 3)
#define KFILL_B16(n) KFILL_B4(n) KFILL_B4(n + 4) KFILL_B4(n + 8) KFILL_B4(n + 12)

''' % DEBT

RETURNS = {
    'v': ('void', ''),
    '0': ('int', '    return 0;\n'),
    'c': ('int', '    return 7;\n'),
    'm': ('int', '    return pnData[3];\n'),
    'a': ('int', '    return pnData[0] + nValue;\n'),
    's': ('int', '    return nValue * 5 + 3;\n'),
    't': ('int', '    return *(short*)pnData;\n'),
    'b': ('int', '    return (nValue & 4) != 0;\n'),
}

MEMBERS = [      # (return type, arguments, body)
    ('int', '', 'return m_n[1];'),
    ('int', '', 'return m_n[0];'),
    ('int', '', 'return m_n[40];'),
    ('void', 'int n', ''),
    ('void', 'int a, int b', ''),
    ('int', 'int n', 'return 0;'),
    ('int', 'int n', 'return m_n[2];'),
    ('int*', '', 'return m_n + 1;'),
    ('int*', '', 'return m_n + 40;'),
    ('void', '', 'm_n[1] = 0;'),
    ('void', '', 'm_n[40] = 0;'),
    ('void', '', 'm_n[0] = 0;'),
    ('void', 'int n', 'm_n[1] = n;'),
    ('void', 'int n', 'm_n[0] = n;'),
    ('void', 'int n', 'm_n[40] = n;'),
    ('int', '', 'return g_nScreenWidth;'),
    ('void', '', 'g_nScreenWidth = 0;'),
    ('void', '', 'g_nScreenWidth = 1;'),
    ('int*', '', 'return &g_nScreenWidth;'),
    ('void', '', 'operator delete(this);'),
    ('void', '', 'operator delete(m_n + 1);'),
    ('void', '', 'operator delete(m_n + 40);'),
    ('void', '', 'operator delete((void*)m_n[1]);'),
    ('void', '', 'operator delete((void*)m_n[0]);'),
    ('void', 'int n', 'g_nScreenWidth = n;'),
    ('int', '', 'return g_nScreenWidth + 1;'),
    ('int', '', 'return g_nScreenWidth + 1000;'),
    ('int', 'int n', 'return g_nScreenWidth + n;'),
    ('int', '', 'return m_n[1] + 1;'),
    ('int', '', 'return m_n[1] == 0;'),
    ('int', '', 'return m_n[1] & 1;'),
    ('void', '', 'm_n[1]++;'),
    ('void', '', 'm_n[0]++;'),
    ('int', '', 'return *(short*)m_n;'),
    ('int', '', 'return *(unsigned char*)(m_n + 1);'),
    ('void', '', 'g_nScreenWidth++;'),
    ('int', 'int n', 'return g_nScreenWidth = n;'),
    ('int', '', 'return m_n[1] + g_nScreenWidth;'),
    ('void', '', 'm_n[1] = g_nScreenWidth;'),
    ('void', '', 'm_n[0] = g_nScreenWidth;'),
    ('void', '', 'g_nScreenWidth = m_n[1];'),
    ('void', '', 'g_nScreenWidth = m_n[0];'),
    ('void', '', 'g_nScreenWidth = m_n[40];'),
    ('int', '', 'return *(int*)m_n[1];'),
    ('int', '', 'return (int)this;'),
    ('char', '', 'return *(char*)(m_n + 1);'),
    ('char', '', 'return *(char*)m_n;'),
    ('char', '', 'return 1;'),
    ('void', 'int n', 'm_n[1] += n;'),
    ('int', 'int n', 'return m_n[n];'),
    ('int', 'int n', 'return n;'),
    ('int', '', 'return m_n[0] - 1;'),
]

ITEMS = {
    'A': '    CExoString a%d;\n    operator delete(&a%d);\n',                                     # a string
    'V': '    CExoString v%d[3];\n    operator delete(v%d);\n',                                   # an array of strings
    'N': '    CExoString* n%d = new CExoString();\n    operator delete(n%d);\n',                  # an allocated string
    '(': '    {\n        CExoString t%d;\n        operator delete(&t%d);\n    }\n',               # a string in a block
    'P': '    int p%d[64];\n    operator delete(p%d);\n',                                         # a buffer
    'C': '    nWhich ? operator delete(&CExoString()) : (void)%d;\n',                                # a temporary only one side makes
    'T': '    try\n    {\n        operator delete((void*)(nWhich + %d));\n    }\n    catch (...)\n    {\n    }\n',   # a try block
    'I': '    if (nWhich)\n    {\n        CExoString i%d;\n        operator delete(&i%d);\n        return;\n    }\n',
}


def plain(name, stores, sums, calls, reads, ret):
    kind, last = RETURNS[ret]
    body = ''.join('    pnData[%d] = %d;\n' % (i + 1, i + 2) for i in range(stores))
    body += ''.join('    pnData[%d] += nValue;\n' % (i + 20) for i in range(sums))
    body += ''.join('    pnData[%d] = g_nScreenWidth + %d;\n' % (i + 9, i) for i in range(reads))
    body += ''.join('    operator delete(pnData + %d);\n' % (i * 2) for i in range(calls))
    return '%s %s(int* pnData, int nValue)\n{\n%s%s}\n' % (kind, name, body, last)


def member(name, i):
    kind, arguments, body = MEMBERS[i]
    text = 'class %sK\n{\npublic:\n    %s Get(%s);\n    int m_n[64];\n};\n' % (name, kind, arguments)
    return text + '%s %sK::Get(%s)\n{\n%s}\n' % (kind, name, arguments, '    ' + body + '\n' if body else '')


def frame(name, items, letter):
    body = ''.join(ITEMS[item] % ((i,) * ITEMS[item].count('%d')) for i, item in enumerate(items))
    if letter:
        body = re.sub(r'\b([a-z])(\d)\b', lambda m: m.group(1) + letter + m.group(2), body)
    return 'void %s(int nWhich)\n{\n%s}\n' % (name, body)


def text(name, number, length):
    return 'const char* %s()\n{\n    return "%s";\n}\n' % (name, ('%02d ' % number + 'x' * length)[:length])


STEPS = {
    'a': 'g_nScreenWidth = 0;',
    'b': 'g_nScreenWidth++;',
    'c': 'm_n[1] = g_nScreenWidth;',
    'd': 'g_nScreenWidth = m_n[0];',
    'e': '_purecall();',
    'f': 'operator delete(this);',
    'g': 'operator delete((void*)m_n[1]);',
    'h': 'operator delete((void*)g_nScreenWidth);',
    'i': 'm_n[0] = (int)&g_nScreenWidth;',
    'j': 'm_n[1] = (int)&g_nScreenWidth;',
    'k': 'm_n[1] = 0;',
    'l': 'm_n[0]++;',
    'm': 'g_nScreenWidth = (int)this;',
    'n': 'g_nScreenWidth -= m_n[0];',
    'o': 'g_nScreenWidth &= 1;',
    'p': 'operator delete(m_n + 40);',
    'q': 'm_n[40] = 9;',
}
RESULTS = {
    'v': '',
    '0': 'return 0;',
    '1': 'return 1;',
    'g': 'return g_nScreenWidth;',
    'm': 'return m_n[1];',
    'p': 'return (int)&g_nScreenWidth;',
    't': 'return (int)this;',
}
ARGUMENTS = ['', 'int a', 'int a, int b']


def steps(name, letters, result, arguments):
    kind, given = 'int' if RESULTS[result] else 'void', ARGUMENTS[arguments]
    text = 'class %sK\n{\npublic:\n    %s Get(%s);\n    int m_n[64];\n};\n' % (name, kind, given)
    body = ''.join('    %s\n' % line for line in [STEPS[x] for x in letters] + [RESULTS[result]] if line)
    return text + '%s %sK::Get(%s)\n{\n%s}\n' % (kind, name, given, body)


def guard(name, blocks, calls):
    body = '    try\n    {\n        operator delete(pnData);\n    }\n    catch (...)\n    {\n%s    }\n' % ('        operator delete(pnData + 1);\n' * calls)
    return 'void %s(int* pnData)\n{\n%s}\n' % (name, body * blocks)


def throw(name, bases):
    text = 'struct %sE0\n{\n    int m_n;\n};\n' % name
    text += ''.join('struct %sE%d : public %sE%d\n{\n};\n' % (name, i + 1, name, i) for i in range(bases))
    return text + 'void %s(int nValue)\n{\n    %sE%d e;\n    e.m_n = nValue;\n    throw e;\n}\n' % (name, name, bases)


def table(name, slots):
    text = 'class %sK\n{\npublic:\n    %sK();\n' % (name, name)
    text += ''.join('    virtual void V%d() = 0;\n' % i for i in range(slots))
    return text + '};\n%sK::%sK()\n{\n}\n' % (name, name)


# form: (the function that writes it, the number of key fields in front of its arguments)
def names(name, part, more=0):      # the compiler lists the names of one function from its last call to its first
    if part:
        return 'void* %s()\n{\n    return operator new(7);\n}\n' % name
    return ('class CResStruct;\nclass CResGFF\n{\npublic:\n    int WriteFieldDWORD(CResStruct* pStruct, DWORD dwValue, char* sLabel);\n};\n'
            'void %s(CResGFF* pGff, CExoTimers* pTimers, CExoDebug* pDebug)\n{\n    pDebug->Assert(0, 0, 0);\n    operator delete(pGff);\n%s'
            '    _purecall();\n    pTimers->GetHighResolutionTimer();\n    pGff->WriteFieldDWORD(0, 0, 0);\n}\n' % (name, '    operator delete(pGff);\n' * more))


def block(name, calls, near, far, low):
    body = '    ' + ' '.join(['operator delete(p);'] * calls) + '\n' if calls else ''
    for macro, first, count in (('KFILL_W', 1, near), ('KFILL_W', 40, far), ('KFILL_B', 100, low)):
        line = []
        while count:
            width = next(x for x in (16, 4, 1) if x <= count)
            line.append('%s%d(%d)' % (macro, width, first))
            first += width
            count -= width
        body += '    ' + ' '.join(line) + '\n' if line else ''
    return 'void %s(int* p)\n{\n%s}\n' % (name, body)


def handler(name, form, *rest):
    return '#pragma code_seg(".text$x")\n%s#pragma code_seg()\n' % FORMS[form][0](name, *rest)


def scope(name, pointers, numbers):
    fields = ('int* p[%d]; ' % pointers if pointers else '') + ('int n[%d]; ' % numbers if numbers else '')
    values = ', '.join((['{ %s }' % ', '.join(['&g_nScreenWidth'] * pointers)] if pointers else []) + (['{ 1 }'] if numbers else []))
    return ('struct %sT { %s};\nextern const __declspec(selectany) __declspec(allocate(".xdata$x")) __declspec(align(4)) %sT %s = { %s };\n' % (name, fields, name, name, values))


FORMS = {'handler': (handler, 2), 'scope': (scope, 2), 'block': (block, 2), 'names': (names, 2), 'plain': (plain, 2), 'member': (member, 2), 'frame': (frame, 6), 'text': (text, 2), 'table': (table, 2), 'guard': (guard, 6), 'steps': (steps, 2), 'throw': (throw, 2)}


def filler(name, entry):
    write, keys = FORMS[entry[0]]
    return write(name, *entry[1 + keys:])


def generate(levers):
    """-> {file name: text}"""
    out = {}
    for u, unit in enumerate(levers['units']):
        if not re.fullmatch(r'\w+', unit['name']) or unit['name'] + '.cpp' in out:
            raise ValueError('unit name %r' % unit['name'])
        out[unit['name'] + '.cpp'] = HEAD + '\n'.join(filler('Fill%03d_%03d' % (u, i), entry) for i, entry in enumerate(unit['fill']))
    return out


def main(argv):
    if len(argv) != 2:
        sys.exit(__doc__)
    out = argv[1]
    with open(os.path.join(HERE, 'levers.json'), encoding='ascii') as f:
        files = generate(json.load(f))
    # Units of an earlier levers.json: only files that carry the first line of HEAD.
    mark = HEAD.split('\n', 1)[0].encode('ascii')
    for name in sorted(os.listdir(out)) if os.path.isdir(out) else []:
        path = os.path.join(out, name)
        if name.endswith('.cpp') and name not in files:
            with open(path, 'rb') as f:
                generated = f.read(len(mark)) == mark
            if generated:
                os.remove(path)
                print('keeperfill: %s removed' % name)
    if files:
        os.makedirs(out, exist_ok=True)
    for name, content in sorted(files.items()):
        path = os.path.join(out, name)
        data = content.encode('ascii')
        try:
            with open(path, 'rb') as f:
                same = f.read() == data
        except OSError:
            same = False
        if not same:
            with open(path, 'wb') as f:
                f.write(data)
        print('keeperfill: %s %d bytes %s' % (name, len(data), 'unchanged' if same else 'written'))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
