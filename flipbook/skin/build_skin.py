#!/usr/bin/env python3
"""Builds Flipbook's MPC touch pages into ../skins/, with the helpers of Chop Lab's build_skin.py.

  F1 RECIPES   the loop, the 16 steps, 21 packs and what each recipe does
  F2 STEPS     change any step by hand
  F3 CHOP      how the loop is cut when no recipe is on, a chop's start, tempo, pitch, pads
  F4 FIND      the samples: any folder on any drive

    node skin/art/render.js; python3 skin/build_skin.py params.json      (params.json: host_sim <native build> dump)
"""
import importlib.util, os
HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("base", os.path.join(HERE, "../../mpc/skin/build_skin.py"))
base = importlib.util.module_from_spec(spec); spec.loader.exec_module(base)
base.HERE, base.PLUGIN = HERE, os.path.dirname(HERE)
INK, SOFT, LEFT = base.INK, base.SOFT, base.LEFT
chop_lab_pages = base.tabs


def rename(tab, number, name):
    return base.Obj([(k, name if k == "tabName" else number if k == "fnKeyIndex" else v) for k, v in tab])


def recipes(g):
    base.head(g, "bg_recipes")
    base.loop(g, "c")
    for i in range(16):
        x = 32 + i * 76
        g.follow("mini", "Step Chop %d" % (i + 1), x)
        g.follow("minipit", "Step Pit %d" % (i + 1), x)
        g.follow("minimark", "Step Mark %d" % (i + 1), x)
        g.picture("mininow", [g.when(i + 1, 17, "Now Step")], x - 2)
        g.press("ministep", "Step Tap", i + 1, 17, x, 169)
    for i in range(21):
        q = g.pics["pack%d_off" % i]
        g.press("pack%d" % i, "Pack Tap", i + 1, 22)
        g.picture("pack_lit%d" % i, [g.when(i + 1, 22, "Pack Lit")], q["x"], q["y"])
    for r in range(5):
        y = 250 + r * 75
        g.picture("row_lit", [g.when(r + 1, 6, "Row Lit")], 474, y)
        g.value("Row Name %d" % (r + 1), 490, y + 2, 236, 38, 32, INK, LEFT)
        g.value("Row Tags %d" % (r + 1), 490, y + 36, 240, 28, 23, SOFT, LEFT, "SemiBold")
        for c in range(8):
            g.follow("cell", "Cell %d" % (r * 8 + c + 1), 738 + c * 33, y + 17)
        g.press("row", "Row Tap", r + 1, 6, 474, y)
    base.do(g, "rows_up", "rows_up")
    base.do(g, "rows_down", "rows_down")
    g.value("Recipe Page", 1012, 412, 70, 40, 26, SOFT)
    for name, what in (("surprise", "surprise"), ("surprise_all", "any"), ("back2", "back"), ("off", "off")):
        base.do(g, name, what)
    return g.tab(0, "RECIPES")


def tabs(g):
    yield recipes(g)
    theirs = chop_lab_pages(g)
    yield rename(next(theirs), 1, "STEPS")
    yield rename(next(theirs), 2, "CHOP")
    # Chop Lab's own RECIPES page is not used: its pictures have other places here, so FIND is made on its own below
    yield find(g)


def find(g):
    base.head(g, "bg_find")
    for i in range(12):
        x, y = 16 + (i // 6) * 592, 66 + (i % 6) * 78
        g.picture("file_lit", [g.when(i + 1, 13, "File Lit")], x, y)
        g.follow("kind", "Kind %d" % (i + 1), x + 14, y + 14)
        g.value("File %d" % (i + 1), x + 70, y + 8, 500, 56, 42, INK, LEFT)
        g.press("file", "File Tap", i + 1, 13, x, y)
    base.do(g, "files_up", "files_up")
    base.do(g, "files_down", "files_down")
    g.value("File Page", 1194, 280, 76, 40, 30, SOFT)
    g.value("Where", 34, 546, 560, 36, 32, INK, LEFT)
    g.value("Part", 34, 582, 560, 32, 28, SOFT, LEFT, "SemiBold")
    for name in ("part_back", "part_next", "folder_up", "drives", "refresh", "save_chops"):
        base.do(g, name, name)
    return g.tab(3, "FIND")


base.tabs = tabs
q = base.QLINKS
base.QLINKS = [["Recipe Pack", "Recipe", "Swing", "Volume", "Pitch", "Key Lock", "BPM", "Sample", "Surprise Me", "Surprise All", "Play Flip", "With MPC", "Cutoff", "Resonance", "Drive", "Filter"], q[0], q[1], q[3]]
if __name__ == "__main__":
    base.main()
