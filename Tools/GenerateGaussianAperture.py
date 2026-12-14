#!/usr/bin/env python3
"""Regenerate or verify the aperture table in the pinned ProtocodusDSP checkout."""
from pathlib import Path
import runpy


if __name__ == "__main__":
    tool = Path(__file__).resolve().parents[1] / "External/ProtocodusDSP/Tools/generate_gaussian_aperture.py"
    runpy.run_path(str(tool), run_name="__main__")
