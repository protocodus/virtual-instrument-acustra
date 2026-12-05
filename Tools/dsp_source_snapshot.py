"""Freeze the engine and the ProtocodusDSP headers it actually includes."""
import hashlib
from pathlib import Path
import re
import shutil


def shared_headers(source: Path) -> dict[Path, Path]:
    # Full checkouts pin the library separately. Standalone snapshots carry it inline.
    source = source.resolve()
    library = source
    if not (source / "ProtocodusDSP").is_dir():
        library = source.parent.parent / "External/ProtocodusDSP/Source"
    quoted_include = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.MULTILINE)
    pending = list(source.glob("*.h")) + list(source.glob("*.cpp"))
    headers = {}
    while pending:
        path = pending.pop()
        for include in quoted_include.findall(path.read_text()):
            if include.startswith("ProtocodusDSP/"):
                header = library / include
            elif path.is_relative_to(library / "ProtocodusDSP"):
                header = (path.parent / include).resolve()
            else:
                continue
            relative = header.relative_to(library)
            if relative not in headers:
                headers[relative] = header
                pending.append(header)
    return headers


def copy_dsp_source(source: Path, destination: Path, **options) -> None:
    shutil.copytree(source, destination, **options)
    for relative, header in shared_headers(source).items():
        target = destination / relative
        if not target.is_file():
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(header, target)


def dsp_file_hashes(root: Path) -> dict[str, str]:
    root = root.resolve()
    source = root / "Source/DSP"
    files = {path for path in source.rglob("*") if path.is_file()}
    files.update(shared_headers(source).values())
    return {path.relative_to(root).as_posix(): hashlib.sha256(path.read_bytes()).hexdigest()
            for path in sorted(files)}
