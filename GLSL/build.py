#!/usr/bin/env python3
"""Assemble the self-contained GLSL passes in shaders/ from src/.

RetroArch reads one .glsl file per pass and has no #include for GLSL, so each
pass is flattened here:
  - #include lines are inlined without repeating the shared core banners;
  - #pragma parameter lines are gathered, in first-seen order, at the top of
    the file, and their uniforms are declared at the // @PARAMETERS marker.

Every src/**/*.glsl becomes shaders/<same path>. Edit src/, then run
  python3 build.py
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / 'src'
OUT = ROOT / 'shaders'

INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"')
PARAMETER = re.compile(r'^\s*#pragma\s+parameter\s+(\w+)\s+"[^"]*"\s+(\S+)')
MARKER = '// @PARAMETERS'
PASS_HEADER = re.compile(r'\A(?:/\*.*?\*/|(?://[^\n]*\n)+)', re.S)
CORE_NOTICE = re.compile(r'    (v[\d.]+ by mattakins\n    Copyright [^\n]+\n    License: MIT)\n')


def expand(path, notices, chain=()):
    if path in chain:
        sys.exit(f'Circular include in {path}')
    text = path.read_text()
    if chain and path.parent == SRC / 'core':
        header = PASS_HEADER.match(text)
        notice = CORE_NOTICE.search(header[0]) if header else None
        if notice:
            notices.add(notice[1])
            text = text[header.end():]
    for line in text.splitlines():
        inc = INCLUDE.match(line)
        if inc:
            yield from expand((path.parent / inc[1]).resolve(), notices, chain + (path,))
        else:
            yield line.rstrip()


def parameter_block(params):
    if not params:
        return []
    out = ['#ifdef PARAMETER_UNIFORM']
    out += [f'uniform float {name};' for name in params]
    out.append('#else')
    for name, (_, default) in params.items():
        if re.fullmatch(r'[+-]?\d+', default):
            default += '.0'
        out.append(f'#define {name} {default}')
    out.append('#endif')
    return out


def build(src):
    params = {}
    lines = []
    notices = set()
    for line in expand(src, notices):
        match = PARAMETER.match(line)
        if match:
            params.setdefault(match[1], (line.strip(), match[2]))
        else:
            lines.append(line)
    if sum(line.strip() == MARKER for line in lines) != 1:
        sys.exit(f'{src}: needs exactly one {MARKER} marker')
    body = []
    for line in lines:
        if line.strip() == MARKER:
            body += parameter_block(params)
        elif line or (body and body[-1]):
            body.append(line)
    header = [f'// Built from src/{src.relative_to(SRC)} by build.py. Edit the source, then rebuild.', '']
    source = '\n'.join(body)
    title = PASS_HEADER.match(source)
    if title:
        header.extend([title[0].rstrip(), ''])
        source = source[title.end():].lstrip('\n')
    for notice in sorted(notices):
        if not title or notice not in title[0]:
            header.append('// Pixel Transparency core ' + notice.replace('\n    ', '\n// '))
            header.append('')
    pragmas = [line for line, _ in params.values()]
    return '\n'.join(header + pragmas + ([''] if pragmas else []) + [source]).rstrip() + '\n'


def main():
    count = 0
    for src in sorted(SRC.rglob('*.glsl')):
        target = OUT / src.relative_to(SRC)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(build(src))
        count += 1
    for texture in SRC.rglob('*.png'):
        target = OUT / texture.relative_to(SRC)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(texture.read_bytes())
    print(f'{count} passes written to {OUT.relative_to(ROOT)}/')


if __name__ == '__main__':
    main()
