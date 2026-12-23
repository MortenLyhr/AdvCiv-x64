#!/usr/bin/env python3
"""make-def.py <missing.txt> <exports.txt> > CvGameCoreDLL-x64.def
missing.txt: what check-exports.ps1 says a build without the .def lacks (one name a line is found in it);
exports.txt: the names that build does export. Each missing one gets AdvCiv's ...External function (as the
32-bit CvGameCoreDLL.def does), or the function OC4Exports.cpp has for it."""
import re, sys
have = set(re.findall(r'\S+', open(sys.argv[2]).read()))
print('; The names the engine calls, for x64: made by tools/make-def.py.\nEXPORTS')
left = []
for name in re.findall(r'^\s+(\?\S+)\s*$', open(sys.argv[1]).read(), re.M):
    m = re.match(r'\?(\w+)@(@|(\w+)@@)(.*)', name)
    ext = '?%sExternal@%s%s' % (m[1], m[2], m[4])
    own = 'OC4_%s_%s' % (m[3], m[1])
    own += 'C' if m[4].startswith('QEB') else ''
    if ext in have: print('%s=%s' % (name, ext))
    elif own in have: print('%s=%s' % (name, own))
    else: left.append(name)
if left: sys.exit('no function for:\n' + '\n'.join(left))
