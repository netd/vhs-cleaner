"""Turns tape_cleaner/page.html into page.h. Run it after changing the page."""
from pathlib import Path
d = Path(__file__).parent / "tape_cleaner"
html = (d / "page.html").read_text(encoding="utf-8")
assert ')PAGE"' not in html
(d / "page.h").write_text('#pragma once\n// Made from page.html by ../make_page.py: change that, not this.\n#include <Arduino.h>\n'
                          'static const char PAGE[] PROGMEM = R"PAGE(' + html + ')PAGE";\n', encoding="utf-8", newline="\n")
print("page.h:", len(html), "characters")
