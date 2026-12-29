#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Fetch the pinned SIMDe v0.8.4 source archive without requiring git."""
import argparse
import hashlib
from pathlib import Path
import shutil
import tarfile
import tempfile
import urllib.request

COMMIT = "2a00b791016f71a2f49e2a51553e53987ad28a58"
SHA256 = "b1ad4831296ecf34eeabe213008cb31411a2f934b561ce9bb28c9b36644dda47"
URL = f"https://github.com/simd-everywhere/simde/archive/{COMMIT}.tar.gz"


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--archive", type=Path, help="Use an already downloaded archive")
    args = parser.parse_args()
    dest = args.destination.resolve()
    if dest.exists():
        raise FileExistsError(dest)
    with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
        work = Path(tmp)
        archive = args.archive
        if archive is None:
            archive = work / "simde.tar.gz"
            with urllib.request.urlopen(URL, timeout=60) as src, archive.open("wb") as out:
                shutil.copyfileobj(src, out)
        actual = hashlib.sha256(archive.read_bytes()).hexdigest()
        if actual != SHA256:
            raise ValueError(f"SIMDe archive SHA256 mismatch: {actual}")
        with tarfile.open(archive, "r:gz") as tf:
            tf.extractall(work, filter="data")
        source = work / f"simde-{COMMIT}"
        if not (source / "simde/x86/avx512.h").is_file():
            raise ValueError("SIMDe archive layout mismatch")
        source.rename(dest)
    print(f"SIMDe {COMMIT}: SHA256 {SHA256} verified")


if __name__ == "__main__":
    main()
