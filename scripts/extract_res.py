"""Extract the bitmaps and icons of DAOrigins.exe into dev/Main/res/.

They are compiled by dev/Main/DragonAge.rc and are not distributed with the source. Run once, with your own copy of
the game executable (file version 1.05.13263.0):

    python scripts/extract_res.py <path to DAOrigins.exe>

Every written file is checked against scripts/extract_res.sha256; a mismatch means the executable is not that
release (or its resources were modified), and the build would not reproduce the original.
"""
import hashlib
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT_DIR = os.path.join(ROOT, 'dev', 'Main', 'res')
MANIFEST = os.path.join(ROOT, 'scripts', 'extract_res.sha256')

RT_BITMAP, RT_ICON, RT_GROUP_ICON = 2, 3, 14


class Image:
    def __init__(self, blob):
        self.blob = blob
        if blob[:2] != b'MZ':
            raise ValueError('not an executable')
        pe = struct.unpack_from('<I', blob, 0x3C)[0]
        if blob[pe:pe + 4] != b'PE\0\0':
            raise ValueError('not a PE image')
        sections, optional_size = struct.unpack_from('<H12xH', blob, pe + 6)
        optional = pe + 24
        if struct.unpack_from('<H', blob, optional)[0] != 0x10B:
            raise ValueError('not a 32-bit Windows executable')
        self.resource_rva = struct.unpack_from('<I', blob, optional + 96 + 2 * 8)[0]
        if not self.resource_rva:
            raise ValueError('the executable has no resources')
        self.sections = []
        for i in range(sections):
            header = optional + optional_size + 40 * i
            vsize, rva, rawsize, rawptr = struct.unpack_from('<IIII', blob, header + 8)
            self.sections.append((rva, max(vsize, rawsize), rawptr))

    def read(self, rva, size):
        for start, length, rawptr in self.sections:
            if start <= rva < start + length:
                offset = rawptr + rva - start
                return self.blob[offset:offset + size]
        raise ValueError('address 0x%x outside the image' % rva)

    def resources(self):
        """{type: {(id, lang): data}}"""
        root = self.resource_rva
        table = {}

        def walk(offset, path):
            names, ids = struct.unpack_from('<HH', self.read(root + offset + 12, 4))
            for i in range(names + ids):
                ident, child = struct.unpack_from('<II', self.read(root + offset + 16 + 8 * i, 8))
                key = ident if not ident & 0x80000000 else None
                if child & 0x80000000:
                    walk(child & 0x7FFFFFFF, path + (key,))
                else:
                    rva, size = struct.unpack_from('<II', self.read(root + child, 8))
                    kind, ident_key = path[0], path[1]
                    table.setdefault(kind, {})[(ident_key, key)] = self.read(rva, size)

        walk(0, ())
        return table


def resource_entry(kind, ident, flags, lang, data):
    """One entry of a .res file: both ids numeric, the data padded to four bytes."""
    header = struct.pack('<IIHHHHIHHII', len(data), 32, 0xFFFF, kind, 0xFFFF, ident, 0, flags, lang, 0, 0)
    return header + data + b'\0' * (-len(data) % 4)


def build_files(image):
    """The icons as icons.res and each bitmap as a .bmp file: {filename: bytes}."""
    table = image.resources()
    files = {}
    # the icons as a compiled resource file, with the image's own numbers of the single images
    res = resource_entry(0, 0, 0, 0, b'')
    for kind, flags in ((RT_ICON, 0x1010), (RT_GROUP_ICON, 0x1030)):
        for (ident, lang), data in sorted(table.get(kind, {}).items()):
            res += resource_entry(kind, ident, flags, lang, data)
    files['icons.res'] = res
    for (ident, lang), data in table.get(RT_BITMAP, {}).items():
        # the resource is the bitmap file without its 14-byte file header; the bits follow the colour table
        header, bits, used = struct.unpack_from('<I10xH16xI', data, 0)
        colours = used or (1 << bits if bits <= 8 else 0)
        start = 14 + header + 4 * colours
        files['bitmap%s.bmp' % ident] = struct.pack('<2sIHHI', b'BM', 14 + len(data), 0, 0, start) + data
    return files


def main():
    if len(sys.argv) != 2:
        sys.exit('usage: python scripts/extract_res.py <path to DAOrigins.exe>')
    try:
        with open(sys.argv[1], 'rb') as handle:
            files = build_files(Image(handle.read()))
    except (OSError, ValueError, KeyError, struct.error) as error:
        sys.exit('cannot read resources from %s: %s' % (sys.argv[1], error))
    expected = {}
    with open(MANIFEST, encoding='utf-8') as handle:
        for line in handle:
            if line.strip():
                digest, name = line.split()
                expected[name] = digest
    missing = sorted(set(expected) - set(files))
    if missing:
        sys.exit('the executable lacks %d expected resources (first: %s); is it DAOrigins.exe?'
                 % (len(missing), missing[0]))
    wrong = [name for name in expected if hashlib.sha256(files[name]).hexdigest() != expected[name]]
    if wrong:
        sys.exit('%d resources differ from the expected release (first: %s); nothing written' % (len(wrong), wrong[0]))
    os.makedirs(OUT_DIR, exist_ok=True)
    for name in sorted(expected):
        with open(os.path.join(OUT_DIR, name), 'wb') as handle:
            handle.write(files[name])
    print('wrote %d files to %s' % (len(expected), os.path.relpath(OUT_DIR, ROOT)))


if __name__ == '__main__':
    main()
