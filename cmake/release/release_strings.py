r"""Write the build folder and the compile time of the original build into a linked executable.

    python release_strings.py --build-root <folder> --root <original folder> --date <text> --time <text> <linked image> <output>

ENVIRONMENT, not code: these texts are what the compiler wrote about the machine and the hour of the build, so no change of a
source file can produce them.

  * The folder in __FILE__. A header found in the folder of the file that includes it carries the full path of the folder the
    compiler ran in: 13 texts in .rdata of the shipped executable begin with c:\backup\bioware\jadepc\. Every text that
    begins with <build root> gets <original folder> instead; the rest of each text comes from the build. The addresses of
    all later data depend on the lengths, so nothing is moved: a build root of another length than the original folder (24
    characters) is refused.
  * __DATE__ and __TIME__ of the one source that uses them (Warriors/Lti/RenderSystem.cpp): Jan 23 2007, 12:55:19.

Only .rdata is changed. Prints the number of texts written.
"""
import argparse
import re
import struct
import sys


def rdata(image):
    """(file offset, size) of the initialized part of .rdata"""
    pe = struct.unpack_from('<I', image, 0x3C)[0]
    if image[pe:pe + 4] != b'PE\0\0':
        raise ValueError('no PE header at %#x' % pe)
    count, optional = struct.unpack_from('<H12xH', image, pe + 6)
    for i in range(count):
        header = pe + 24 + optional + 40 * i
        if image[header:header + 8].rstrip(b'\0') == b'.rdata':
            size, _, raw_size, raw = struct.unpack_from('<4I', image, header + 8)
            return raw, min(size, raw_size)
    raise ValueError('no .rdata section')


def replace_one(image, start, size, pattern, new, what):
    found = [m.start(1) for m in re.finditer(b'(?<![0-9A-Za-z:])(' + pattern + b')\\0', image[start:start + size])]
    if len(found) != 1:
        raise ValueError('%d texts in .rdata look like %s, expected 1' % (len(found), what))
    image[start + found[0]:start + found[0] + len(new)] = new


def release_strings(linked, build_root, root, date, time):
    """-> (image, number of paths written)"""
    old = build_root.replace('/', '\\').rstrip('\\').encode('ascii')
    new = root.rstrip('\\').encode('ascii')
    if len(old) != len(new):
        raise ValueError('the source folder %s has %d characters and that of the original build %d (%s): the texts cannot be '
                         'written in place. Build in a folder of that length.' % (build_root, len(old), len(new), root))
    image = bytearray(linked)
    start, size = rdata(image)
    paths = [m.start() for m in re.finditer(b'(?i)' + re.escape(old + b'\\'), image)]
    outside = [at for at in paths if not (start <= at < start + size)]
    if outside:
        raise ValueError('the source folder is also named outside .rdata, at file offset %#x' % outside[0])
    for at in paths:
        image[at:at + len(new)] = new
    if not re.fullmatch(r'[A-Z][a-z]{2} [ \d]\d \d{4}', date) or not re.fullmatch(r'\d\d:\d\d:\d\d', time):
        raise ValueError('--date and --time take the form of __DATE__ and __TIME__')
    months = b'(?:Jan|Feb|Mar|Apr|May|Jun|Jul|Aug|Sep|Oct|Nov|Dec)'
    replace_one(image, start, size, months + rb' [ \d]\d \d{4}', date.encode('ascii'), '__DATE__')
    replace_one(image, start, size, rb'\d\d:\d\d:\d\d', time.encode('ascii'), '__TIME__')
    return bytes(image), len(paths)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    for name in ('--build-root', '--root', '--date', '--time'):
        ap.add_argument(name, required=True)
    ap.add_argument('linked')
    ap.add_argument('output')
    a = ap.parse_args(argv[1:])
    with open(a.linked, 'rb') as f:
        linked = f.read()
    try:
        image, count = release_strings(linked, a.build_root, a.root, a.date, a.time)
    except ValueError as e:
        sys.exit('%s: %s' % (a.linked, e))
    with open(a.output, 'wb') as f:
        f.write(image)
    print('%s: %d paths, date and time' % (a.output, count))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
