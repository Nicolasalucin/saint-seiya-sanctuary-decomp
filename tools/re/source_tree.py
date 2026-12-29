"""Donde vive el codigo de los reemplazos. Un solo lugar para todas las herramientas: si cambia la particion, se cambia aca.

  src/overrides/overrides.cpp              ayudantes, funciones de la pantalla de idiomas y entrada override_run (unica unidad de compilacion)
  src/overrides/overrides_manual.cpp       indice: tipos Vec4/Mat4, los #include de los modulos a mano y el despacho run_manual
  src/overrides/overrides_auto.inc         indice: los #include de los modulos automaticos, sus retornos y el despacho run_auto
  src/overrides/game/<modulo>/<modulo>_manual[_NN].cpp   funciones a mano (se publican)
  src/overrides/game/<modulo>/<modulo>_auto[_NN].inc     pasaje automatico (NUNCA se publica)

El modulo de cada funcion sale de config/modules.csv (rangos de direcciones con su evidencia) y, fuera de los rangos, de
config/module_functions.csv (una por una, con la regla que la ubica; lo genera tools/re/classify.py); lo demas va a `unclassified`. El despacho sigue siendo por direccion: mover una funcion de modulo no cambia que se ejecuta.
"""
import bisect
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SUFFIXES = {".inc", ".cpp", ".hpp"}
GAME = "game"
OTHER = "unclassified"
PART_BYTES = 4_000_000   # el hook del repo rechaza archivos de mas de 5 MB (con CRLF en la copia de trabajo crecen un poco)
INCLUDE = re.compile(r'^#include "((?:game/\w+/)?\w+_(?:auto|manual)(?:_\d+)?\.(?:inc|cpp))"\n', re.M)
AUTO_BLOCK = re.compile(rb"^//@ [0-9A-Fa-f]{8} (?:mec|hoja|coro) ", re.M)
MATH = re.compile(r"(?:mat4|vec[234])_\w+_[0-9A-F]{8}")


def override_sources(root=ROOT):
    """Todos los archivos de codigo de src/overrides, en orden estable (incluye los modulos)."""
    base = Path(root) / "src/overrides"
    return sorted(p for p in base.rglob("*") if p.suffix in SUFFIXES and p.is_file())


def manual_sources(root=ROOT):
    """El indice a mano y sus modulos."""
    base = Path(root) / "src/overrides"
    return [base / "overrides_manual.cpp"] + sorted((base / GAME).rglob("*_manual*.cpp"))


def clean_sources(root=ROOT):
    """El indice de las funciones limpias y sus modulos (src/overrides/overrides_clean.cpp, game/<modulo>/<modulo>_clean.cpp)."""
    base = Path(root) / "src/overrides"
    return [base / "overrides_clean.cpp"] + sorted((base / GAME).rglob("*_clean.cpp"))


def task_sources(root=ROOT):
    """Las corrutinas Guest escritas a mano (game/<modulo>/<modulo>_tasks.cpp, que incluye overrides.cpp)."""
    return sorted((Path(root) / "src/overrides" / GAME).rglob("*_tasks.cpp"))


def automatic_sources(root=ROOT):
    """Solo las partes con codigo automatico (sin el indice)."""
    return sorted((Path(root) / "src/overrides" / GAME).rglob("*_auto*.inc"))


def has_automatic_code(data):
    """True si el contenido trae bloques del pasaje automatico o incluye una parte que los trae."""
    return bool(AUTO_BLOCK.search(data)) or bool(re.search(rb'^#include "(?:game/\w+/\w+_auto|overrides_auto_)', data, re.M))


def expand(path):
    """Texto de un indice con los modulos que incluye adentro ("" si no existe)."""
    path = Path(path)
    if not path.exists():
        return ""
    return INCLUDE.sub(lambda m: (path.parent / m.group(1)).read_text(encoding="utf-8"), path.read_text(encoding="utf-8"))


def struct_constants(source):
    """El bloque STRUCTS de overrides.cpp (constantes de campo de apply_structs.py); los borradores del comparador lo necesitan."""
    m = re.search(r"^// STRUCTS-BEGIN.*?^// STRUCTS-END\n", source, re.M | re.S)
    return m.group(0) if m else ""


class Modules:
    """Direccion -> modulo, segun config/modules.csv y, si no cae en un rango, config/module_functions.csv."""

    def __init__(self, path=None, functions="config/module_functions.csv"):
        self.single = {}
        if functions and path is None and (ROOT / functions).exists():
            with open(ROOT / functions, newline="", encoding="utf-8") as f:
                self.single = {int(r["direccion"], 16): r["modulo"] for r in csv.DictReader(f)}
        with open(path or ROOT / "config/modules.csv", newline="", encoding="utf-8") as f:
            self.rows = [(int(r["inicio"], 16), int(r["fin"], 16), r["modulo"], r["confianza"], r["evidencia"]) for r in csv.DictReader(f)]
        self.rows.sort()   # la busqueda es binaria: el orden del archivo no importa
        self.starts = [r[0] for r in self.rows]
        for a, b in zip(self.rows, self.rows[1:]):
            if a[1] > b[0]:
                raise ValueError(f"config/modules.csv: {a[0]:08X}..{a[1]:08X} se cruza con {b[0]:08X}")

    def of(self, address, name=""):
        """Una operacion de Vec/Mat confirmada por caja negra (F-0140) es math3d este donde este."""
        if MATH.fullmatch(name):
            return "math3d"
        return self.by_range(address) or self.single.get(address, OTHER)

    def by_range(self, address):
        i = bisect.bisect_right(self.starts, address) - 1
        return self.rows[i][2] if i >= 0 and address < self.rows[i][1] else None

    def names(self):
        return sorted({r[2] for r in self.rows} | set(self.single.values()) | {OTHER, "math3d"})


def split_parts(items, limit=PART_BYTES):
    """[(direccion, texto)] -> lista de textos de hasta `limit` bytes cada uno (salvo una funcion sola mas grande)."""
    parts, size = [], 0
    for _, text in sorted(items):
        length = len(text.encode("utf-8"))
        if not parts or size + length > limit:
            parts.append([])
            size = 0
        parts[-1].append(text)
        size += length
    return ["".join(p) for p in parts]


def module_files(module, kind, parts):
    """Rutas (relativas a src/overrides) de las partes de un modulo: sin numero si es una sola."""
    ext = "inc" if kind == "auto" else "cpp"
    if len(parts) == 1:
        return [f"{GAME}/{module}/{module}_{kind}.{ext}"]
    return [f"{GAME}/{module}/{module}_{kind}_{i:02d}.{ext}" for i in range(len(parts))]
