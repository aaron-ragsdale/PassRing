from pathlib import Path
root=Path(__file__).resolve().parents[1]
src=(root/'index.html').read_text()
assert ')PRHTML"' not in src
(root/'firmware/PassRing/Dashboard.h').write_text('#pragma once\nstatic const char DASHBOARD[] PROGMEM = R"PRHTML('+src+')PRHTML";\n')
