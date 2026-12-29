r"""Write the release form of a linked executable: the fields the linker takes from the clock and the build folder, and the signature.

    python release_header.py --time-date-stamp <value> --checksum <value> --pdb-guid <32 hex digits> --pdb-age <value>
        --pdb-path <path> --signature <file> <linked image> <output>

ENVIRONMENT, not code: no change of a source file can produce these values. With those of the shipped executable:

  field                          file offset          shipped value and what set it
  FILE_HEADER.TimeDateStamp      0x120                0x45B6777A, 2007-01-23 21:00:42 UTC: the clock at the link
  debug directory TimeDateStamp  0x2E0364             the same
  OPTIONAL_HEADER.CheckSum       0x170                0x0037D469: the signing tool computed it over the signed file
  debug record (RSDS), GUID      0x33AEFC             c10cc502530f904ca6adc2acef8b022e: random for every new PDB
  debug record, age              0x33AF0C             1: the number of links into that PDB
  debug record, PDB path         0x33AF10             c:\Backup\Bioware\JadePC\Warriors\Ship\JadeEmpire.pdb: the folder of the build
  security directory entry       0x1B0                0x373C00, 0x15F8: the signing tool, after the link
  certificate table              0x373C00, 5,624      the publisher's Authenticode signature over the file: only its owner can make it

The signature is taken from the builder's own copy of the shipped executable: scripts/extract_res.py writes it to
dev/Warriors/res/JadeEmpire.cert, and it is not distributed with the source. It is appended behind the last section, where
the signing tool put it, and the directory entry names that place. It is valid only for an image equal to the shipped one.

Nothing is moved: a PDB path of another length than the linked one (53 characters) is refused.

Not written: the tool list between the DOS stub and the PE header ("Rich" header) and the position of the PE header that follows
from it. They count the linked objects and have to come out of the link.

Values are decimal or 0x-prefixed hexadecimal. Prints the SHA-256 of the output, and whether the checksum written is the
one of the output: it is when the whole file equals the shipped one.
"""
import argparse
import hashlib
import os
import struct
import sys

DIRECTORY_SECURITY = 4
DIRECTORY_DEBUG = 6
DEBUG_TYPE_CODEVIEW = 2


def file_offset(image, pe, rva):
    count, optional = struct.unpack_from('<H12xH', image, pe + 6)
    for i in range(count):
        address, raw_size, raw = struct.unpack_from('<3I', image, pe + 24 + optional + 40 * i + 12)
        if address <= rva < address + raw_size:
            return raw + rva - address
    raise ValueError('address %#x is in no section' % rva)


def file_checksum(image, pe):
    """the PE checksum: the 16-bit words added with end-around carry, the field itself left out, plus the length"""
    data = bytearray(image)
    data[pe + 0x58:pe + 0x5C] = bytes(4)
    data += bytes(len(data) % 2)
    total = sum(struct.unpack('<%dH' % (len(data) // 2), data))
    while total >> 16:
        total = (total & 0xFFFF) + (total >> 16)
    return total + len(image)


def release_image(linked, time_date_stamp, checksum, guid, age, pdb_path, signature):
    pe = struct.unpack_from('<I', linked, 0x3C)[0]
    if linked[pe:pe + 4] != b'PE\0\0':
        raise ValueError('no PE header at %#x' % pe)
    out = bytearray(linked)
    struct.pack_into('<I', out, pe + 8, time_date_stamp)
    struct.pack_into('<I', out, pe + 0x58, checksum)

    rva, size = struct.unpack_from('<II', out, pe + 24 + 96 + 8 * DIRECTORY_DEBUG)
    if size != 28:
        raise ValueError('the debug directory has %d bytes, expected one entry' % size)
    entry = file_offset(out, pe, rva)
    kind, record_size, _, record = struct.unpack_from('<4I', out, entry + 12)
    if kind != DEBUG_TYPE_CODEVIEW or out[record:record + 4] != b'RSDS':
        raise ValueError('no RSDS debug record')
    path = bytes(out[record + 24:record + record_size]).rstrip(b'\0')
    if len(path) != len(pdb_path):
        raise ValueError('the PDB path %s has %d characters and that of the original build %d (%s): it cannot be written in '
                         'place. Build in a folder of the original length.'
                         % (path.decode('latin-1'), len(path), len(pdb_path), pdb_path))
    struct.pack_into('<I', out, entry + 4, time_date_stamp)
    out[record + 4:record + 20] = guid
    struct.pack_into('<I', out, record + 20, age)
    out[record + 24:record + 24 + len(path)] = pdb_path.encode('ascii')

    security = pe + 24 + 96 + 8 * DIRECTORY_SECURITY
    alignment = struct.unpack_from('<I', out, pe + 24 + 36)[0]
    if struct.unpack_from('<II', out, security) != (0, 0) or len(out) % alignment:
        raise ValueError('the image is signed already or does not end at a file alignment boundary')
    struct.pack_into('<II', out, security, len(out), len(signature))
    out += signature
    return bytes(out), file_checksum(out, pe)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    number = lambda v: int(v, 0)
    ap.add_argument('--time-date-stamp', required=True, type=number)
    ap.add_argument('--checksum', required=True, type=number)
    ap.add_argument('--pdb-guid', required=True, type=bytes.fromhex)
    ap.add_argument('--pdb-age', required=True, type=number)
    ap.add_argument('--pdb-path', required=True)
    ap.add_argument('--signature', required=True)
    ap.add_argument('linked')
    ap.add_argument('output')
    a = ap.parse_args(argv[1:])
    if len(a.pdb_guid) != 16:
        ap.error('--pdb-guid takes 32 hexadecimal digits')
    try:
        with open(a.signature, 'rb') as f:
            signature = f.read()
    except FileNotFoundError:
        sys.exit('%s does not exist. Run the extraction once more, with your own copy of the game executable:\n'
                 '    python scripts/extract_res.py "C:/path/to/JadeEmpire.exe"' % a.signature)
    with open(a.linked, 'rb') as f:
        linked = f.read()
    try:
        image, computed = release_image(linked, a.time_date_stamp, a.checksum, a.pdb_guid, a.pdb_age, a.pdb_path, signature)
    except ValueError as e:
        sys.exit('%s: %s' % (a.linked, e))
    os.makedirs(os.path.dirname(os.path.abspath(a.output)), exist_ok=True)
    with open(a.output, 'wb') as f:
        f.write(image)
    print('%s  sha256 %s' % (a.output, hashlib.sha256(image).hexdigest()))
    print('checksum written %#010x, of this file %#010x: %s'
          % (a.checksum, computed, 'equal' if a.checksum == computed else 'not the shipped file yet'))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
