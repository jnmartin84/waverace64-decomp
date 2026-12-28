#!/usr/bin/env python3
"""Validate the supplied Rev A USA ROM, extract raw inputs, or verify a rebuilt ROM."""
import argparse
import hashlib
import os
from pathlib import Path
import tempfile

ROOT = Path(__file__).resolve().parent.parent
ROM_NAME = 'waverace.rev1.z64'
ROM_SHA1 = '508dfc2d4caa42b6f6de5263d0aed5e44ac7966a'
ROM_SIZE = 8388608
BUILT = 'build/waverace.us.z64'
# Raw inputs the build links as binary blobs: IPL3 and the RSP microcode text and data. The asset regions
# are built from C (tools/assetgen.py).
ASSETS = {
    'ipl3.bin': (0x40, 0x1000),
    'rspboot_text.textbin.bin': (0x8CAB0, 0x8CB80),
    'gspFast3D_text.textbin.bin': (0x8CB80, 0x8DFB0),
    'aspMain_text.textbin.bin': (0x8DFB0, 0x8EDD0),
    'gspFast3D_data.rodatabin.bin': (0xA8B10, 0xA9310),
    'aspMain_data.rodatabin.bin': (0xA9310, 0xA95D0),
}


def reference(root=ROOT):
    path = root / ROM_NAME
    try:
        data = path.read_bytes()
    except FileNotFoundError:
        raise ValueError(f'Place your original Rev A USA ROM at {path}. It is not downloaded or included in Git.') from None
    if len(data) != ROM_SIZE or hashlib.sha1(data).hexdigest() != ROM_SHA1:
        raise ValueError('Wrong reference ROM: expected the 8,388,608-byte big-endian (.z64) USA Rev A ROM, SHA-1 ' + ROM_SHA1)
    return data


def extract(root=ROOT):
    data = reference(root)
    output = root / 'assets'
    output.mkdir(exist_ok=True)
    for name, (start, end) in ASSETS.items():
        path = output / name
        payload = data[start:end]
        if path.is_file() and path.read_bytes() == payload:
            continue
        with tempfile.NamedTemporaryFile(dir=output, delete=False) as tmp:
            tmp.write(payload)
            temporary = Path(tmp.name)
        try:
            os.replace(temporary, path)
        finally:
            temporary.unlink(missing_ok=True)
        print(f'Extracted assets/{name}: {len(payload):,} bytes')


def verify(root=ROOT):
    data = reference(root)
    built = (root / BUILT).read_bytes()
    if built != data:
        if len(built) != len(data):
            raise ValueError(f'ROM MISMATCH: built {len(built):,} bytes, expected {len(data):,}.')
        first = next(i for i in range(len(data)) if built[i] != data[i])
        count = sum(1 for i in range(0, len(data), 4) if built[i:i + 4] != data[i:i + 4])
        raise ValueError(f'ROM MISMATCH: {count} differing words, first at ROM 0x{first:X}.')
    print(f'FULL ROM MATCH: {ROM_SIZE:,} bytes including header; SHA-1 {hashlib.sha1(built).hexdigest()}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['check', 'extract', 'verify', 'list'])
    args = parser.parse_args()
    try:
        if args.action == 'list':
            print(' '.join('assets/' + name for name in ASSETS))
        elif args.action == 'check':
            reference()
            print('Reference ROM OK')
        elif args.action == 'extract':
            extract()
        else:
            verify()
    except (ValueError, FileNotFoundError) as error:
        raise SystemExit(str(error))


if __name__ == '__main__':
    main()
