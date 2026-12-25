from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from build_config import build_scene

if __name__ == "__main__":
    build_scene(Path(__file__).resolve().parent)
