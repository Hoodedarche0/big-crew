#!/usr/bin/env python3
"""Finds Big Crew's seven places in a dirttown.exe, for updating the mod after a game patch.

Reads the file only. Usage: python tools/find_checks.py path/to/dirttown.exe
"""
import re, struct, sys

ANY4 = rb"[\s\S]{4}"
CHECKS = [
    ("host join check", rb"\x41\x83\xfd\x03\x7e\x09\x40\x84\xf6\x0f\x85" + ANY4, 9),
    ("guest number check", rb"\x41\x8d\x41\xff\x83\xf8\x02\x0f\x87" + ANY4, 7),
    ("player list warning", rb"\x83\xfe\x03\x0f\x87" + ANY4, 3),
]


def main(path):
    data = open(path, "rb").read()
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    text = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
    size, rva, _, raw = struct.unpack_from("<IIII", data, text + 8)
    code = data[raw:raw + size]
    m = re.search(rb"\0([0-9a-f]{12})\0\d+\.\d+\.\d+\0", data)
    print("build:", m.group(1).decode() if m else "not found")
    ok = True

    def unique(name, places):
        nonlocal ok
        ok &= len(places) == 1
        print(f"{name}: " + (", ".join(hex(rva + p) for p in places[:5]) or "not found") +
              ("" if len(places) == 1 else "   <- needs a look by hand"))

    for name, pattern, jump in CHECKS:
        # Each jump leads to the message code, where the limit is loaded as a 4.
        loads = b"\xba\x04\0\0\0" if name.startswith("host") else b"\x41\xb8\x04\0\0\0"
        hits = []
        for h in re.finditer(b"(?=" + pattern + b")", code):
            at = h.start() + jump
            target = at + 6 + struct.unpack_from("<i", code, at + 2)[0]
            if 0 <= target < len(code) and loads in code[target:target + 64]:
                hits.append((h.start(), target))
        unique(name, [h[0] for h in hits])
        if len(hits) != 1:
            continue
        target = hits[0][1]
        near = code[target:target + 64]
        found = [target + i for i in range(len(near)) if near.startswith(loads, i)]
        for i, p in enumerate(found[:2] if name.startswith("host") else found[:1]):
            unique(f"  its message number {i + 1}", [p])
        if not found:
            unique("  its message number", [])
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]) if len(sys.argv) == 2 else __doc__)
