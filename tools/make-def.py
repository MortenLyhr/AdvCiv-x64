#!/usr/bin/env python3
"""make-def.py <missing.txt> <defined.txt> > CvGameCoreDLL-x64.def
missing.txt: what gamecore/tools/check-exports.ps1 says a build without the .def lacks.
defined.txt: every function in that build's .obj files, one a line (dumpbin /symbols, External, not UNDEF).
Each missing name gets, in this order: AdvCiv's ...External function (as the 32-bit CvGameCoreDLL.def does),
the function OC4Exports.cpp has for it, the function itself, or the one that differs only in its access or
in what it returns (which is in the names on Windows only)."""
import re, sys
have = set(open(sys.argv[2]).read().split())
print('; The names the engine calls, for x64: made by tools/make-def.py.\nEXPORTS')
left = []
for name in re.findall(r'^\s+(\?\S+)\s*$', open(sys.argv[1]).read(), re.M):
    m = re.match(r'\?(\w+)@(\w*)@(@?)(.*)', name)
    if not m or name.startswith('??'):
        print(name) if name in have else left.append(name)
        continue
    ext = name.replace('?' + m[1], '?' + m[1] + 'External', 1)
    own = 'OC4_%s_%s' % (m[2], m[1]) + ('C' if '@@QEB' in name else '')
    near = [x for x in have if x.startswith('?%s@%s@@' % (m[1], m[2]))]
    if ext in have: print('%s=%s' % (name, ext))
    elif own in have: print('%s=%s' % (name, own))
    elif name in have: print(name)
    elif len(near) == 1: print('%s=%s' % (name, near[0]))
    else: left.append(name)
if left: sys.exit('no function for:\n' + '\n'.join(left))
