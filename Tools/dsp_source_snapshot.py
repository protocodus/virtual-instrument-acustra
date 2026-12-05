"""Preserve the engine's pinned room design when freezing sources for an audio comparison."""
from pathlib import Path
import shutil


CAPTURE_ROOM_HEADER = Path("ProtocodusDSP/Reverbs/AcousticCaptureRoom.h")


def capture_room_header(source: Path):
    # Replays accept both full checkouts and self-contained DSP snapshots.
    bundled = source / CAPTURE_ROOM_HEADER
    if bundled.is_file():
        return bundled
    if CAPTURE_ROOM_HEADER.as_posix() in (source / "AcustraEngine.cpp").read_text():
        return source.parent.parent / "External/ProtocodusDSP/Source" / CAPTURE_ROOM_HEADER
    return None


def copy_dsp_source(source: Path, destination: Path, **options) -> None:
    shutil.copytree(source, destination, **options)
    header = capture_room_header(source)
    copied = destination / CAPTURE_ROOM_HEADER
    if header is not None and not copied.exists():
        copied.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(header, copied)
