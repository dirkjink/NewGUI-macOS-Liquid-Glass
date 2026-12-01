#!/usr/bin/env python3
"""Measures the PNGs of MacReference.swift and prints a Markdown table:
bounds, corner radius, edge line width and colors per control.

Needs Pillow and numpy: python3 analyze.py [directory with the PNGs]
All lengths in points (the 2x images divided by 2).
"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

root = Path(sys.argv[1] if len(sys.argv) > 1 else "build/mac-reference")
PAD = 12  # the padding the renderer put around each control, in points
SCALE = 2
THRESH = 6  # smallest channel difference that counts as "not background"


def hexc(px):
	return "#%02X%02X%02X" % tuple(int(v) for v in px[:3])


def load(name, mode):
	img = Image.open(root / f"{name}.{mode}.{SCALE}x.png").convert("RGB")
	return np.asarray(img).astype(int)


def mask_of(a, thresh=THRESH):
	bg = a[0, 0]
	return np.abs(a - bg).max(axis=2) > thresh


def bbox(m):
	ys, xs = np.where(m)
	return xs.min(), ys.min(), xs.max() + 1, ys.max() + 1


def radius(m, box):
	"""Corner radius in points: the circle that fits best to the distance
	of the leftmost painted pixel from the left bounds, row by row, over
	the lower half of the corner (labels sit at the top)."""
	x0, y0, x1, y1 = box
	rows = []
	for dy in range((y1 - y0) // 2):
		row = np.where(m[y1 - 1 - dy, x0:x1])[0]
		rows.append(row[0] if len(row) else (x1 - x0))
	rows = np.array(rows, dtype=float)
	best, best_err = 0.0, float("inf")
	for r in np.arange(0, (y1 - y0) / 2 + 0.01, 0.25 * SCALE):
		dy = np.arange(len(rows)) + 0.5
		inset = np.where(dy < r, r - np.sqrt(np.maximum(r * r - (r - dy) ** 2, 0)), 0)
		err = ((inset - rows) ** 2).sum()
		if err < best_err:
			best, best_err = r, err
	return best / SCALE


def edge_line(a, box):
	"""Colors from the left bounds inwards at the vertical middle, until the
	color is stable: the border and the first fill pixels."""
	x0, y0, x1, y1 = box
	y = (y0 + y1) // 2
	return [hexc(a[y, x]) for x in range(x0, min(x0 + 6, x1))]


def glyph_box(name, box):
	"""Bounds without the label: check boxes and radio buttons are 16 pt."""
	x0, y0, x1, y1 = box
	if name.startswith(("checkbox", "radio")):
		return x0, y0, x0 + 16 * SCALE, y1
	return box


def vertical(a, box):
	"""Colors at the horizontal 20 % mark at the top, the middle and the
	bottom, a little inside the bounds: the vertical gradient."""
	x0, y0, x1, y1 = box
	x = x0 + 3 * SCALE
	return [hexc(a[y, x]) for y in (y0 + 2 * SCALE, (y0 + y1) // 2, y1 - 2 * SCALE - 1)]


def stroke_width(a, box):
	"""Width of the outermost line on the left, in points: pixels from the
	bounds on whose color is nearer the edge pixel than the fill."""
	x0, y0, x1, y1 = box
	y = (y0 + y1) // 2
	edge = a[y, x0]
	fill = a[y, min(x0 + 5 * SCALE, x1 - 1)]
	n = 0
	for x in range(x0, min(x0 + 6 * SCALE, x1)):
		if np.abs(a[y, x] - edge).sum() <= np.abs(a[y, x] - fill).sum():
			n += 1
		else:
			break
	return n / SCALE


names = sorted({p.name.split(".")[0] for p in root.glob("*.light.2x.png")})
print("| Control | Modus | Größe (pt) | Radius (pt) | Randfarben (2x-Pixel von außen) | Füllung oben / Mitte / unten |")
print("|---|---|---|---|---|---|")
for name in names:
	for mode in ("light", "dark"):
		a = load(name, mode)
		m = mask_of(a)
		if not m.any():
			continue
		box = glyph_box(name, bbox(m))
		m = m.copy()
		m[:, box[2]:] = False
		w = (box[2] - box[0]) / SCALE
		h = (box[3] - box[1]) / SCALE
		top, mid, bot = vertical(a, box)
		print(f"| {name} | {mode} | {w:g} × {h:g} | {radius(m, box):g} | "
			f"{' '.join(edge_line(a, box)[:4])} | {top} / {mid} / {bot} |")


def column_heights(a, m, box):
	"""Slider and progress bar: the painted height (pt) in a few columns
	from left to right, to read the track and the knob from."""
	x0, y0, x1, y1 = box
	out = []
	for x in range(x0, x1, 4 * SCALE):
		ys = np.where(m[:, x])[0]
		out.append((round((x - x0) / SCALE), round((ys.max() + 1 - ys.min()) / SCALE, 1)) if len(ys) else (None, 0))
	return out


print()
print("Spaltenhöhen (x in pt, Höhe in pt) für Slider und Scroller:")
for name in ("slider", "slider-vertical", "progress"):
	for mode in ("light", "dark"):
		a = load(name, mode)
		m = mask_of(a, 2)
		box = bbox(m)
		hs = column_heights(a, m, box)
		peak = max(hs, key=lambda t: t[1])
		print(f"- {name} {mode}: Grenzen {(box[2]-box[0])/SCALE:g} × {(box[3]-box[1])/SCALE:g}, größte Spalte {peak[1]} pt bei x={peak[0]}, kleinste {min(h for _, h in hs if h)} pt")


def runs(mask_1d):
	"""(start, length) of the runs of True."""
	out, start = [], None
	for i, v in enumerate(list(mask_1d) + [False]):
		if v and start is None:
			start = i
		elif not v and start is not None:
			out.append((start, i - start))
			start = None
	return out


print()
print("Scrollbalken (Handzeichnung der Teile, Länge × Dicke in pt):")
for style in ("legacy", "overlay"):
	for orient in ("v", "h"):
		for mode in ("light", "dark"):
			f = root / f"scroller-{orient}-{style}.{mode}.{SCALE}x.png"
			if not f.exists():
				continue
			a = np.asarray(Image.open(f).convert("RGB")).astype(int)
			bg = a[0, 0]
			if orient == "h":
				a = a.transpose(1, 0, 2)  # the long axis first, like "v"
			long_axis, thick = a.shape[0], a.shape[1]
			diff = np.abs(a - bg).max(axis=2)
			mid = diff[:, thick // 2]
			segs = runs(mid > 20)
			if not segs:
				print(f"- {style} {orient} {mode}: kein Knopf erkannt")
				continue
			start, length = max(segs, key=lambda t: t[1])
			cross = diff[start + length // 2, :]
			kr = runs(cross > 20)
			kstart, kthick = max(kr, key=lambda t: t[1])
			knob = hexc(a[start + length // 2, kstart + kthick // 2])
			slot = hexc(a[long_axis - 2, thick // 2])
			edge = hexc(a[long_axis - 2, 0])
			print(f"- {style} {orient} {mode}: Breite {thick / SCALE:g}, Knopf {length / SCALE:g} lang × "
				f"{kthick / SCALE:g} dick, Abstand zum Rand {kstart / SCALE:g}, Knopffarbe {knob}, "
				f"Spur {slot}, Spurrand {edge}, Hintergrund {hexc(bg)}")

print()
print("Menü (Auswahlzeile):")
for mode in ("light", "dark"):
	f = root / f"menu.{mode}.{SCALE}x.png"
	a = np.asarray(Image.open(f).convert("RGB")).astype(int)
	bg = a[0, 0]
	row = a[a.shape[0] // 3]
	blue = (row[:, 2] - row[:, 0]) > 60
	for y in range(a.shape[0]):
		if ((a[y, :, 2] - a[y, :, 0]) > 60).sum() > 40:
			break
	ys = [y for y in range(a.shape[0]) if ((a[y, :, 2] - a[y, :, 0]) > 60).sum() > 40]
	m = np.zeros(a.shape[:2], bool)
	m[ys[0]:ys[-1] + 1] = (a[ys[0]:ys[-1] + 1, :, 2] - a[ys[0]:ys[-1] + 1, :, 0]) > 60
	box = bbox(m)
	print(f"- {mode}: Zeile {(box[2]-box[0])/SCALE:g} × {(box[3]-box[1])/SCALE:g} pt, "
		f"links {box[0]/SCALE:g} pt vom Fensterrand, Bild {a.shape[1]/SCALE:g} pt breit, "
		f"Radius {radius(m, box):g} pt, Füllung {hexc(a[(box[1]+box[3])//2, box[0] + 3])}")

print()
print("Fensterrahmen (Titelleiste):")
for t in ("plain", "toolbar"):
	for state in ("active", "inactive"):
		for mode in ("light", "dark"):
			f = root / f"window-{t}-{state}.{mode}.{SCALE}x.png"
			a = np.asarray(Image.open(f).convert("RGB")).astype(int)
			h, w = a.shape[:2]
			bgc = a[h - 1, w // 2]
			lights = {}
			for name, test in (("rot", lambda p: p[:, 0] > 200 and False), ):
				pass
			sat = a.max(axis=2) - a.min(axis=2)
			colored = sat > 90
			cols = runs(colored[: 60 * SCALE].any(axis=0))
			parts = []
			for x0, lw in cols[:3]:
				if lw < 10:
					continue
				ys = np.where(colored[:60 * SCALE, x0:x0 + lw].any(axis=1))[0]
				cx = (x0 + lw / 2) / SCALE
				cy = (ys.min() + ys.max() + 1) / 2 / SCALE
				parts.append(f"Ø {lw / SCALE:g} bei x={cx:g}, y={cy:g}")
			# the separator line under the title bar: first row differing from the body
			col = a[:, w // 2]
			lines = [y for y in range(10, h - 2) if np.abs(col[y] - bgc).max() > 2 and np.abs(col[y - 1] - bgc).max() <= 2 + 100]
			sep = [y for y in range(10, h) if abs(int(col[y].sum()) - int(bgc.sum())) > 3]
			corner = radius(mask_of_corner := (np.abs(a - bgc).max(axis=2) > 0) | False, (0, 0, w, h))
			print(f"- {t} {state} {mode}: Ampel {'; '.join(parts) or 'keine'}; "
				f"Fenster {w / SCALE:g} × {h / SCALE:g} pt; Hintergrund {hexc(bgc)}; "
				f"erste Trennzeile y={(sep[0] / SCALE if sep else None)}")
