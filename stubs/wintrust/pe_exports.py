#!/usr/bin/env python3
"""Prints the export names of a PE file (no third-party libraries)."""
import struct, sys

def exports(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    nsec = struct.unpack_from('<H', d, pe + 6)[0]
    optsz = struct.unpack_from('<H', d, pe + 20)[0]
    opt = pe + 24
    magic = struct.unpack_from('<H', d, opt)[0]
    ddir = opt + (112 if magic == 0x20b else 96)
    exp_rva, exp_sz = struct.unpack_from('<II', d, ddir)
    secs = []
    for i in range(nsec):
        s = opt + optsz + 40 * i
        va, rsz, rptr = struct.unpack_from('<I', d, s + 12)[0], struct.unpack_from('<I', d, s + 16)[0], struct.unpack_from('<I', d, s + 20)[0]
        secs.append((va, max(rsz, 1), rptr))
    def off(rva):
        for va, rsz, rptr in secs:
            if va <= rva < va + rsz:
                return rva - va + rptr
        raise ValueError(hex(rva))
    e = off(exp_rva)
    nnames = struct.unpack_from('<I', d, e + 24)[0]
    names = struct.unpack_from('<I', d, e + 32)[0]
    out = []
    for i in range(nnames):
        rva = struct.unpack_from('<I', d, off(names) + 4 * i)[0]
        o = off(rva)
        out.append(d[o:d.index(b'\0', o)].decode())
    return out

if __name__ == '__main__':
    for n in sorted(exports(sys.argv[1])):
        print(n)
