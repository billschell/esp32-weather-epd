#!/usr/bin/env python3
"""
Transforms font header files in lib/esp32-weather-epd-assets/fonts/ so that
font data is compiled only once (in src/render/fonts.cpp) instead of once per
widget translation unit.

Two types of files are handled:

  Variant headers  (e.g. Poppins_Regular/Poppins_Regular_8pt8b.h)
    Wrap the entire file in #ifdef FONT_HEADER_IMPL / #else / #endif.
    Add 'extern' to the GFXfont definition inside the IMPL block.
    The #else block contains just 'extern const GFXfont <name>;'.

  Umbrella headers  (e.g. Poppins_Regular.h)
    Insert '#include <gfxfont.h>' after the include-guard #define line so
    GFXfont/GFXglyph types are available in both the IMPL and non-IMPL branches.

Usage:
  python3 scripts/patch_font_headers.py <fonts-dir>
  python3 scripts/patch_font_headers.py lib/esp32-weather-epd-assets/fonts/
"""

from __future__ import annotations

import re
import sys
from pathlib import Path


def patch_variant(content: str) -> str | None:
    if "#ifdef FONT_HEADER_IMPL" in content:
        return None  # already patched

    m = re.search(r"^const GFXfont (\w+) PROGMEM", content, re.MULTILINE)
    if not m:
        return None  # not a variant file

    name = m.group(1)

    content = re.sub(
        r"^const GFXfont (\w+) PROGMEM",
        r"extern const GFXfont \1 PROGMEM",
        content,
        flags=re.MULTILINE,
    )

    content = content.rstrip("\n")
    return (
        f"#ifdef FONT_HEADER_IMPL\n"
        f"{content}\n"
        f"#else\n"
        f"extern const GFXfont {name};\n"
        f"#endif\n"
    )


def patch_umbrella(content: str) -> str | None:
    if "#include <gfxfont.h>" in content:
        return None  # already patched

    m = re.search(r"^(#define __FONTS_\w+_H__)\n", content, re.MULTILINE)
    if not m:
        return None  # not an umbrella file

    insert_at = m.end()
    return content[:insert_at] + "#include <gfxfont.h>\n" + content[insert_at:]


def process(path: Path) -> str:
    content = path.read_text(encoding="latin-1")

    if "const GFXfont" in content:
        new_content = patch_variant(content)
        kind = "variant"
    elif "__FONTS_" in content and "#define" in content:
        new_content = patch_umbrella(content)
        kind = "umbrella"
    else:
        return "skip"

    if new_content is None:
        return "already-done"

    path.write_text(new_content, encoding="latin-1")
    return kind


def main(fonts_dir: Path) -> None:
    counts: dict[str, int] = {}
    for path in sorted(fonts_dir.rglob("*.h")):
        result = process(path)
        counts[result] = counts.get(result, 0) + 1
        if result not in ("skip", "already-done"):
            print(f"  [{result}] {path.relative_to(fonts_dir.parent)}")

    print(
        f"\nDone. variant={counts.get('variant', 0)}"
        f"  umbrella={counts.get('umbrella', 0)}"
        f"  already-done={counts.get('already-done', 0)}"
        f"  skip={counts.get('skip', 0)}"
    )


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <fonts-dir>")
        sys.exit(1)
    main(Path(sys.argv[1]))
