"""Stripboard layout for the VHS mould cleaner controller.

Board: stripboard, 24 strips (64.25 mm wide) cut to 41 holes long.
Hole (col, row): col 0..40 along the strips (left to right), row 0..23 is the
strip number (top to bottom), viewed from the COMPONENT side.

The copper strips run along the rows. A cut breaks a strip at one hole.
Wire links sit on the component side and join two holes in the same column.

Running this checks every connection (each net must be one piece of copper,
and no two nets may touch), then writes:
  stripboard.svg - component-side placement + copper-side cut map
  netlist.md     - nets, links, cuts
"""
from pathlib import Path

P = 2.54
COLS, ROWS = 41, 24


# The board is printed A-X across the strips and 1-41 along them. Everything written out
# uses those labels; the code below counts both from 0 (A1 = column 0, row 0).
def R(r):
    return "ABCDEFGHIJKLMNOPQRSTUVWX"[r]


def hole(c, r):
    return f"{R(r)}{c + 1}"


BW = (COLS + 1) * P          # cut through the hole lines either side
BH = 64.25
MX = P
MY = (BH - (ROWS - 1) * P) / 2

COL_P, COL_L = 9, 14          # driver power / logic rows
COL_E, COL_F = 20, 30         # ESP32 J1 / J3 header rows (10 holes apart, measured on the real board)
COL_H = 39                    # off-board connectors

parts = {}


def part(ref, desc, pins, outline=None, kind="part"):
    parts[ref] = dict(desc=desc, pins=pins, outline=outline, kind=kind)


# ---------------------------------------------------------------- ESP32
# ESP32-S3-DevKitC-1, antenna towards row 0, USB towards row 23.
J1 = ["3V3", "3V3", "RST", "4", "5", "6", "7", "15", "16", "17", "18", "8", "3", "46",
      "9", "10", "11", "12", "13", "14", "5V", "GND"]
J3 = ["GND", "43", "44", "1", "2", "42", "41", "40", "39", "38", "37", "36", "35", "0",
      "45", "48", "47", "21", "20", "19", "GND", "GND"]
j1_net = {"3V3": "3V3", "4": "DIR_S", "5": "STEP_S", "7": "UART", "17": "DIR_T", "18": "EN",
          "8": "UART_TX", "13": "STEP_T", "14": "EN", "5V": "5V", "GND": "GND"}
j3_net = {"GND": "GND", "1": "PH_L", "2": "PH_R", "42": "LED_DRV", "41": "SDA", "40": "SCL",
          "37": "ENC_CLK", "36": "ENC_DT", "35": "ENC_SW"}
esp = []
for i, n in enumerate(J1):
    esp.append(("GPIO" + n if n.isdigit() else n, COL_E, 1 + i, j1_net.get(n)))
for i, n in enumerate(J3):
    esp.append(("GPIO" + n if n.isdigit() else n, COL_F, 1 + i, j3_net.get(n)))
part("U1", "ESP32-S3-DevKitC-1 N8R2 in 2 x 22-way female headers (USB end towards the bottom edge)",
     esp, outline=(COL_E - 0.5, -2.5, COL_F + 0.5, 23.6))

# ---------------------------------------------------------------- drivers


# Seen from above, a StepStick has EN..DIR on its left and VM..GND on its right with EN/VM
# at the top. Here the drivers are turned 180 degrees, so power is on the left and DIR/GND
# are at the top.
def driver(ref, desc, r0, s, ms1, ms2):
    logic = [("EN", "EN"), ("MS1", ms1), ("MS2", ms2), ("UART", "UART"),
             ("pin5", "UART"), ("CLK", "GND"), ("STEP", "STEP_" + s), ("DIR", "DIR_" + s)]
    power = [("VM", "24V"), ("GND", "GND"), ("2B", s + "_2B"), ("2A", s + "_2A"),
             ("1A", s + "_1A"), ("1B", s + "_1B"), ("VDD", "3V3"), ("GND", "GND")]
    pins = [(l, COL_L, r0 + 7 - i, n) for i, (l, n) in enumerate(logic)]
    pins += [(l, COL_P, r0 + 7 - i, n) for i, (l, n) in enumerate(power)]
    part(ref, desc, pins, outline=(COL_P - 0.5, r0 - 0.5, COL_L + 0.5, r0 + 7.5))


driver("U2", "TMC2209 - SUPPLY reel (UART address 2: MS1 = GND, MS2 = 3V3)", 4, "S", "GND", "3V3")
driver("U3", "TMC2209 - TAKE-UP reel (UART address 0: MS1 = MS2 = GND)", 13, "T", "GND", "GND")

part("C1", "100 uF 35 V electrolytic, U2 motor supply (+ on strip L)", [("+", 7, 11, "24V"), ("-", 7, 10, "GND")], kind="cap")
part("C2", "100 uF 35 V electrolytic, U3 motor supply (+ on strip U)", [("+", 6, 20, "24V"), ("-", 6, 19, "GND")], kind="cap")

part("M1", "Supply motor, 4-pin header", [(n, 0, 6 + i, "S_" + n) for i, n in enumerate(["1B", "1A", "2A", "2B"])], kind="hdr")
part("M2", "Take-up motor, 4-pin header", [(n, 0, 15 + i, "T_" + n) for i, n in enumerate(["1B", "1A", "2A", "2B"])], kind="hdr")
part("P1", "24 V in from the PSU: 2-way 5.08 mm screw terminal", [("GND", 3, 21, "GND"), ("+24V", 3, 23, "24V")], kind="term")
part("P2", "24 V out to buck converter IN (2-pin header)", [("GND", 7, 22, "GND"), ("+24V", 7, 23, "24V")], kind="hdr")
part("P3", "5 V in from buck converter OUT (set it to 5.0 V first!)", [("+5V", 17, 21, "5V"), ("GND", 17, 22, "GND")], kind="hdr")

res = [("R1", "1 k - UART TX series resistor", 16, 12, "UART_TX", 7, "UART"),
       ("R2", "10 k - EN pull-up (drivers off at boot)", 15, 11, "EN", 2, "3V3"),
       ("R3", "47 k - left phototransistor pull-up", 33, 4, "PH_L", 0, "3V3"),
       ("R4", "47 k - right phototransistor pull-up", 34, 5, "PH_R", 0, "3V3"),
       ("R5", "100 R - IR LED current limit (~20 mA)", 31, 6, "LED_DRV", 2, "LED"),
       ("R6", "4.7 k - I2C SDA pull-up", 35, 7, "SDA", 0, "3V3"),
       ("R7", "4.7 k - I2C SCL pull-up", 36, 8, "SCL", 0, "3V3")]
for ref, desc, c, ra, na, rb, nb in res:
    part(ref, desc, [("a", c, ra, na), ("b", c, rb, nb)], kind="res")

H = COL_H
part("J_LED", "Sensor cable: GND (pin 8), A = IR LED long leg (pin 5)", [("GND", H, 1, "GND"), ("A", H, 2, "LED")], kind="hdr")
# emitters are grounded at the deck end of the sensor cable, so they have no hole here
part("J_PL", "Left phototransistor: C (short leg)", [("C", H, 4, "PH_L")], kind="hdr")
part("J_PR", "Right phototransistor: C (short leg)", [("C", H, 5, "PH_R")], kind="hdr")
part("J_AS", "AS5600: SDA, SCL, VCC, GND (tie DIR to GND on the sensor board)",
     [("SDA", H, 7, "SDA"), ("SCL", H, 8, "SCL"), ("VCC", H, 9, "3V3"), ("GND", H, 10, "GND")], kind="hdr")
part("J_ENC", "KY-040: CLK, DT, SW, +, GND",
     [("CLK", H, 11, "ENC_CLK"), ("DT", H, 12, "ENC_DT"), ("SW", H, 13, "ENC_SW"),
      ("+", H, 14, "3V3"), ("GND", H, 15, "GND")], kind="hdr")

# ---------------------------------------------------------------- links
# (column, row a, row b, net) - insulated wire on the component side
links = [
    (1, 11, 20, "24V"), (10, 20, 23, "24V"),
    (4, 4, 10, "GND"), (5, 10, 13, "GND"), (4, 13, 19, "GND"), (8, 19, 21, "GND"), (9, 21, 22, "GND"),
    (2, 2, 5, "3V3"), (3, 5, 14, "3V3"),
    (12, 6, 10, "GND"),     # U2 CLK
    (17, 2, 9, "3V3"),      # U2 MS2
    (13, 7, 8, "UART"), (18, 7, 16, "UART"), (13, 16, 17, "UART"),
    (12, 15, 19, "GND"),    # U3 CLK
    (13, 18, 19, "GND"),    # U3 MS2
    (19, 11, 20, "EN"),
    (17, 10, 13, "DIR_T"), (16, 14, 19, "STEP_T"),
    (18, 0, 1, "3V3"),
    (37, 1, 3, "GND"), (38, 3, 6, "GND"), (33, 6, 10, "GND"), (34, 10, 15, "GND"),
    (32, 0, 9, "3V3"), (35, 9, 14, "3V3"),
]
# cuts made for the first layout that now have to be joined again: (column, row, net)
bridges = [(11, 10, "GND"), (11, 19, "GND"), (19, 5, "STEP_S")]

# ---------------------------------------------------------------- cuts
cuts = set()


def cut(c, rows):
    for r in rows:
        cuts.add((c, r))


cut(11, [4, 6, 7, 8, 9, 10, 11, 13, 15, 16, 17, 18, 19, 20])   # under the drivers
cut(11, [5, 14])
cut(15, [10, 12, 19])
cut(19, [3, 5, 6, 8, 9, 13, 14, 15, 16, 17, 18, 23])            # beside J1
cut(10, [21])                                                   # 24 V ground | 5 V
cut(25, range(1, 23))                                           # under the ESP32
cut(30, [2, 3, 9, 10, 14, 15, 16, 17, 18, 19, 20])              # under J3's unused pins, so those pins float
cut(32, [6])
cut(1, [0, 23]); cut(39, [0])                                   # isolate the mounting notches
# Screw centres sit on the enclosure's printed standoffs, 60.96 mm apart: half a hole
# pitch outside the first and last strips, so they are notches filed in the long edges.
STANDOFF_DY = 60.96
_m = (STANDOFF_DY / P - (ROWS - 1)) / 2
MOUNTS = [(c, r) for r in (-_m, ROWS - 1 + _m) for c in (0, COLS - 1)]

# ---------------------------------------------------------------- checks
used = {}


def use(c, r, what):
    assert 0 <= c < COLS and 0 <= r < ROWS, (what, c, r)
    assert (c, r) not in used, f"hole {c},{r}: {what} clashes with {used[(c, r)]}"
    used[(c, r)] = what


for ref, p in parts.items():
    for lab, c, r, n in p["pins"]:
        use(c, r, f"{ref}.{lab}")
for i, (c, a, b, n) in enumerate(links):
    use(c, a, f"link{i}"); use(c, b, f"link{i}")
for c, r in cuts:
    if used.get((c, r), "").startswith("U1."):                  # only an unused ESP32 pin may sit in a cut
        assert all(n is None for _, pc, pr, n in parts["U1"]["pins"] if (pc, pr) == (c, r)), (c, r)
        continue
    use(c, r, "cut")
for c in (0, COLS - 1):
    for r in (0, ROWS - 1):
        use(c, r, "mount")                                      # lost to the notches
for (c, r), what in used.items():
    if what not in ("mount", "cut"):
        for mc, mr in MOUNTS:
            assert ((c - mc) ** 2 + (r - mr) ** 2) ** 0.5 * P > 3.9, f"{what} is under a mounting screw head"

# nothing may be soldered or run under the screw terminal's body
for ref, p in parts.items():
    if p["kind"] == "term":
        tc, r0, r1 = p["pins"][0][1], p["pins"][0][2] - 1, p["pins"][1][2] + 1
        for c, a, b, n in links:
            assert not (abs(c - tc) < 1.5 and a <= r1 and b >= r0), f"link {n} {c}:{a}-{b} is under {ref}"

# things lying along a column must not overlap
spans = [(c, min(a, b), max(a, b), f"link {n} {c}:{a}-{b}") for c, a, b, n in links]
spans += [(p["pins"][0][1], min(q[2] for q in p["pins"]), max(q[2] for q in p["pins"]), ref)
          for ref, p in parts.items() if p["kind"] == "res"]
for i, s in enumerate(spans):
    for t in spans[i + 1:]:
        if s[0] == t[0]:
            assert s[2] < t[1] or t[2] < s[1], f"{s[3]} overlaps {t[3]}"


def seg(c, r):
    return (r, sum(1 for (cc, rr) in cuts if rr == r and cc < c))


parent = {}


def find(x):
    parent.setdefault(x, x)
    while parent[x] != x:
        parent[x] = parent[parent[x]]
        x = parent[x]
    return x


def join(a, b):
    parent[find(a)] = find(b)


for c, a, b, n in links:
    join(seg(c, a), seg(c, b))
for c, r, n in bridges:
    assert (c, r) in cuts
    join(seg(c, r), seg(c + 1, r))
# connections made inside a module (not by the board)
for ref, netname in [("U1", "GND"), ("U1", "3V3")]:
    ps = [q for q in parts[ref]["pins"] if q[3] == netname]
    for q in ps[1:]:
        join(seg(ps[0][1], ps[0][2]), seg(q[1], q[2]))

nets, comp_nets = {}, {}
for ref, p in parts.items():
    for lab, c, r, n in p["pins"]:
        if (c, r) in cuts:
            continue                                            # no copper there: not connected
        name = n or f"(unconnected {ref}.{lab})"
        root = find(seg(c, r))
        nets.setdefault(name, set()).add(root)
        comp_nets.setdefault(root, set()).add(name)
        if n:
            parts[ref].setdefault("netpins", []).append((n, lab, c, r))
for c, r, n in bridges:
    comp_nets.setdefault(find(seg(c, r)), set()).add(n)
for c, a, b, n in links:
    for r in (a, b):
        comp_nets.setdefault(find(seg(c, r)), set()).add(n)
errors = []
for n, roots in nets.items():
    if len(roots) > 1:
        errors.append(f"net {n} is split into {len(roots)} pieces")
for root, ns in comp_nets.items():
    if len(ns) > 1:
        errors.append(f"nets shorted together: {sorted(ns)}")
for n, roots in nets.items():
    if not n.startswith("(") and sum(1 for ref, p in parts.items() for q in p["pins"] if q[3] == n) < 2:
        errors.append(f"net {n} has only one pin")
assert not errors, "\n".join(errors)

# ---------------------------------------------------------------- svg
S = 8
fixed = {"24V": "#d62728", "GND": "#222222", "5V": "#ff7f0e", "3V3": "#c2185b", "UART": "#1f77b4"}
palette = ["#2ca02c", "#9467bd", "#8c564b", "#17becf", "#bcbd22", "#7f7f7f", "#e377c2",
           "#1f9e89", "#6a3d9a", "#b15928", "#3949ab", "#00897b", "#827717", "#ad1457"]
color = dict(fixed)
k = 0
for n in sorted(x for x in nets if not x.startswith("(")):
    if n not in color:
        color[n] = palette[k % len(palette)]
        k += 1

OX, OY1 = 40, 70
OY2 = OY1 + BH * S + 110
LX = OX + BW * S + 40
W = int(LX + 560)
H_SVG = int(OY2 + BH * S + 60)


def xy(c, r, oy, mirror=False):
    cc = (COLS - 1 - c) if mirror else c
    return OX + (MX + cc * P) * S, oy + (MY + r * P) * S


o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H_SVG}" viewBox="0 0 {W} {H_SVG}" '
     'font-family="Segoe UI, Arial, sans-serif">',
     f'<rect width="{W}" height="{H_SVG}" fill="#ffffff"/>']


def board(oy, mirror, title, sub):
    o.append(f'<text x="{OX}" y="{oy-42}" font-size="17" font-weight="bold">{title}</text>')
    o.append(f'<text x="{OX}" y="{oy-24}" font-size="12" fill="#555">{sub}</text>')
    o.append(f'<rect x="{OX}" y="{oy}" width="{BW*S:.1f}" height="{BH*S:.1f}" fill="#e9d8a6" stroke="#9c7b3c"/>')
    for r in range(ROWS):
        x0, y = xy(0, r, oy)
        x1, _ = xy(COLS - 1, r, oy)
        op = 0.95 if mirror else 0.35
        o.append(f'<rect x="{OX+1:.1f}" y="{y-0.95*S:.1f}" width="{BW*S-2:.1f}" height="{1.9*S:.1f}" '
                 f'fill="#c98b4a" fill-opacity="{op}"/>')
    for c in range(COLS):
        for r in range(ROWS):
            x, y = xy(c, r, oy, mirror)
            o.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="2.3" fill="#fff8e6" stroke="#8a6a3a" stroke-width="0.5"/>')
    for c, r in MOUNTS:
        x, y = xy(c, r, oy, mirror)
        o.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{1.6*S:.1f}" fill="#ffffff" stroke="#333" stroke-width="1.2"/>')
    for c, r in cuts:
        x, y = xy(c, r, oy, mirror)
        if mirror:
            o.append(f'<rect x="{x-0.95*S:.1f}" y="{y-0.95*S:.1f}" width="{1.9*S:.1f}" height="{1.9*S:.1f}" fill="#e9d8a6"/>')
            o.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="2.3" fill="#fff8e6" stroke="#8a6a3a" stroke-width="0.5"/>')
        d = 6 if mirror else 4.5
        w = 2.6 if mirror else 2
        o.append(f'<path d="M{x-d:.1f} {y-d:.1f}L{x+d:.1f} {y+d:.1f}M{x-d:.1f} {y+d:.1f}L{x+d:.1f} {y-d:.1f}" '
                 f'stroke="#e00000" stroke-width="{w}"/>')
    for c, r, n in bridges:
        x0, y = xy(c - 1, r, oy, mirror)
        x1, _ = xy(c + 1, r, oy, mirror)
        o.append(f'<line x1="{x0:.1f}" y1="{y:.1f}" x2="{x1:.1f}" y2="{y:.1f}" stroke="#0057ff" stroke-width="5" stroke-linecap="round"/>')
    for c in range(COLS):
        x, _ = xy(c, 0, oy, mirror)
        n = c + 1
        if n % 5 == 0 or n == 1 or mirror:
            fs = 9 if n % 5 else 11
            fw = "bold" if n % 5 == 0 else "normal"
            o.append(f'<text x="{x:.1f}" y="{oy-6}" font-size="{fs}" font-weight="{fw}" text-anchor="middle" fill="#444">{n}</text>')
    for r in range(ROWS):
        _, y = xy(0, r, oy)
        o.append(f'<text x="{OX-6}" y="{y+3.5:.1f}" font-size="10" text-anchor="end" fill="#444">{R(r)}</text>')
        o.append(f'<text x="{OX+BW*S+6:.1f}" y="{y+3.5:.1f}" font-size="10" fill="#444">{R(r)}</text>')


board(OY1, False, "Component side",
      f"Stripboard {BH:.2f} x {BW:.0f} mm: {ROWS} strips, {COLS} holes long. Strips (faint) run left-right. "
      "Red x = strip cut. Coloured lines = wire links.")
board(OY2, True, "Copper side: where to cut the strips",
      "The board turned over left-to-right, so column numbers run right-to-left. Cut at each red x "
      "(twist a 3-4 mm drill bit by hand until the copper is gone).")

oy = OY1
LABEL_AT = {"U1": (22.8, 11.5), "U2": (11.5, 3), "U3": (11.5, 12)}
# outlines
for ref, p in parts.items():
    if p["outline"]:
        c0, r0, c1, r1 = p["outline"]
        x0, y0 = xy(c0, r0, oy)
        x1, y1 = xy(c1, r1, oy)
        o.append(f'<rect x="{x0:.1f}" y="{max(y0, oy):.1f}" width="{x1-x0:.1f}" height="{y1-max(y0, oy):.1f}" rx="4" '
                 'fill="#ffffff" fill-opacity="0.35" stroke="#555" stroke-dasharray="6 3"/>')
        lc, lr = LABEL_AT[ref]
        lx, ly_ = xy(lc, lr, oy)
        o.append(f'<text x="{lx:.1f}" y="{ly_+5:.1f}" font-size="14" font-weight="bold" '
                 f'text-anchor="middle" fill="#444">{ref}</text>')
# links
for c, a, b, n in links:
    x, ya = xy(c, a, oy)
    _, yb = xy(c, b, oy)
    o.append(f'<line x1="{x:.1f}" y1="{ya:.1f}" x2="{x:.1f}" y2="{yb:.1f}" stroke="{color[n]}" '
             'stroke-width="4" stroke-linecap="round" stroke-opacity="0.85"/>')
    for y in (ya, yb):
        o.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="3.6" fill="{color[n]}" stroke="#000" stroke-width="0.6"/>')
# resistors
for ref, p in parts.items():
    if p["kind"] == "res":
        (la, c, ra, na), (lb, _, rb, nb) = p["pins"]
        x, ya = xy(c, ra, oy)
        _, yb = xy(c, rb, oy)
        y0, y1 = min(ya, yb), max(ya, yb)
        o.append(f'<line x1="{x:.1f}" y1="{y0:.1f}" x2="{x:.1f}" y2="{y1:.1f}" stroke="#777" stroke-width="1.5"/>')
        mid = (y0 + y1) / 2
        o.append(f'<rect x="{x-4.5:.1f}" y="{mid-12:.1f}" width="9" height="24" rx="3" fill="#cfe3f5" stroke="#333"/>')
        o.append(f'<text x="{x:.1f}" y="{mid+3:.1f}" font-size="7.5" font-weight="bold" text-anchor="middle" '
                 f'transform="rotate(-90 {x:.1f} {mid:.1f})">{ref}</text>')
    if p["kind"] == "cap":
        (_, c, ra, _), (_, _, rb, _) = p["pins"]
        x, ya = xy(c, ra, oy)
        _, yb = xy(c, rb, oy)
        o.append(f'<circle cx="{x:.1f}" cy="{(ya+yb)/2:.1f}" r="{3.15*S:.1f}" fill="#3b5998" fill-opacity="0.18" stroke="#3b5998"/>')
        o.append(f'<text x="{x-3.15*S-3:.1f}" y="{(ya+yb)/2+4:.1f}" font-size="10" font-weight="bold" text-anchor="end">{ref}</text>')
        o.append(f'<text x="{x+7:.1f}" y="{ya-2:.1f}" font-size="10" font-weight="bold" fill="#d62728">+</text>')
    if p["kind"] == "term":
        cs = [q[1] for q in p["pins"]]
        rs = [q[2] for q in p["pins"]]
        x0, y0 = xy(min(cs) - 1.5, min(rs) - 1, oy)
        x1, y1 = xy(max(cs) + 1.5, max(rs) + 1, oy)
        o.append(f'<rect x="{x0:.1f}" y="{y0:.1f}" width="{x1-x0:.1f}" height="{y1-y0:.1f}" rx="2" fill="#4caf50" fill-opacity="0.35" stroke="#2e7d32"/>')
# pins
for ref, p in parts.items():
    for lab, c, r, n in p["pins"]:
        x, y = xy(c, r, oy)
        fill = color[n] if n else "#ffffff"
        o.append(f'<rect x="{x-4.5:.1f}" y="{y-4.5:.1f}" width="9" height="9" fill="{fill}" stroke="#000" stroke-width="0.8"/>')
        if ref == "U1":
            anchor, dx = ("start", 7) if c == COL_E else ("end", -7)
            o.append(f'<text x="{x+dx:.1f}" y="{y+3.2:.1f}" font-size="8" text-anchor="{anchor}">{lab}</text>')
        elif ref in ("U2", "U3"):
            anchor, dx = ("start", 7) if c == COL_P else ("end", -7)
            o.append(f'<text x="{x+dx:.1f}" y="{y+3.2:.1f}" font-size="8" text-anchor="{anchor}">{lab}</text>')
        elif p["kind"] in ("hdr", "term"):
            if c == COL_H:
                o.append(f'<text x="{x+8:.1f}" y="{y+3.2:.1f}" font-size="8">{lab}</text>')
            else:
                o.append(f'<text x="{x+7:.1f}" y="{y-3:.1f}" font-size="7.5">{lab}</text>')
    if p["kind"] in ("hdr", "term"):
        cs = [q[1] for q in p["pins"]]
        rs = [q[2] for q in p["pins"]]
        if cs[0] == COL_H:
            x, y0 = xy(COL_H, min(rs), oy)
            _, y1 = xy(COL_H, max(rs), oy)
            o.append(f'<line x1="{x+34:.1f}" y1="{y0-3:.1f}" x2="{x+34:.1f}" y2="{y1+3:.1f}" stroke="#333" stroke-width="1.5"/>')
            o.append(f'<text x="{x+38:.1f}" y="{(y0+y1)/2+3.5:.1f}" font-size="9" font-weight="bold">{ref}</text>')
        else:
            x, y = xy(min(cs), min(rs), oy)
            o.append(f'<text x="{x:.1f}" y="{y-11:.1f}" font-size="9" font-weight="bold" text-anchor="middle">{ref}</text>')

# unused ESP32 pins that sit on a cut: mark them, they stay unsoldered
for _, c, r, n in parts["U1"]["pins"]:
    if (c, r) in cuts:
        x, y = xy(c, r, oy)
        o.append(f'<path d="M{x-4.5:.1f} {y-4.5:.1f}L{x+4.5:.1f} {y+4.5:.1f}M{x-4.5:.1f} {y+4.5:.1f}L{x+4.5:.1f} {y-4.5:.1f}" '
                 'stroke="#e00000" stroke-width="2"/>')

# copper side: show solder points faintly so it's easy to keep your place
for (c, r), what in used.items():
    if what in ("cut", "mount") or (c, r) in cuts:
        continue
    x, y = xy(c, r, OY2, True)
    o.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="3.2" fill="#9e9e9e"/>')

# legend
ly = OY1 - 40
o.append(f'<text x="{LX}" y="{ly}" font-size="17" font-weight="bold">Tape cleaner controller - stripboard</text>')
ly += 22
for ref, p in parts.items():
    o.append(f'<text x="{LX}" y="{ly}" font-size="11"><tspan font-weight="bold">{ref}</tspan>  {p["desc"]}</text>')
    ly += 15
ly += 12
o.append(f'<text x="{LX}" y="{ly}" font-size="12" font-weight="bold">Nets (pin and link colours)</text>')
ly += 16
named = sorted((n for n in nets if not n.startswith("(")), key=lambda n: (n not in fixed, n))
for i, n in enumerate(named):
    x = LX + (i % 3) * 170
    y = ly + (i // 3) * 15
    o.append(f'<rect x="{x}" y="{y-9}" width="14" height="10" fill="{color[n]}"/><text x="{x+20}" y="{y}" font-size="11">{n}</text>')
ly += (len(named) + 2) // 3 * 15 + 14
for line in ["White pins are not connected. Grey dots on the copper side are solder joints.",
             "Before soldering the ESP32 headers, check its two pin rows are 10 holes apart.",
             "Blue bar = join the strip again across that cut, with a short wire on the copper side.",
             "Drivers: DIR and GND go at the TOP (nearest strip A), GND on the left. EN and VM at the bottom.",
             "ESP32 pins sitting on a red x are unused: leave them unsoldered.",
             f"{len(cuts)} cuts, {len(links)} links. Mounting: 3.2 mm notches in the long edges, on columns 1 and 41."]:
    o.append(f'<text x="{LX}" y="{ly}" font-size="11" fill="#333">{line}</text>')
    ly += 15
o.append("</svg>")

here = Path(__file__).parent
(here / "stripboard.svg").write_text("\n".join(o), encoding="utf-8")

# ---------------------------------------------------------------- netlist
md = ["# Netlist (generated by stripboard.py - do not edit by hand)", "",
      "Holes use the board's printed labels: letter = strip (A at the top), number = position along it (1 at the left), seen from the component side.", "",
      "## Nets", ""]
for n in named:
    pins = [f"{ref}.{lab} ({hole(c, r)})" for ref, p in parts.items() for lab, c, r, nn in p["pins"] if nn == n]
    md.append(f"**{n}**: " + ", ".join(pins))
    md.append("")
md += ["## Wire links (component side)", "", "| From | To | Net |", "|---|---|---|"]
for c, a, b, n in sorted(links):
    md.append(f"| {hole(c, a)} | {hole(c, b)} | {n} |")
md += ["", "## Bridges across cuts (copper side)", "", "| Cut | Net |", "|---|---|"]
for c, r, n in bridges:
    md.append(f"| {hole(c, r)} | {n} |")
md += ["", "## Strip cuts", "", "Numbers as seen from the component side (on the copper side they run right to left).", "",
       "| Column | Strips |", "|---|---|"]
for c in sorted({c for c, r in cuts}):
    md.append(f"| {c + 1} | {', '.join(R(r) for r in sorted(r for cc, r in cuts if cc == c))} |")
(here / "netlist.md").write_text("\n".join(md) + "\n", encoding="utf-8")
print(f"OK: {len(parts)} parts, {len(named)} nets, {len(links)} links, {len(cuts)} cuts")
