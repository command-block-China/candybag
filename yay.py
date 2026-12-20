#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""yay —— 屏幕撒彩带，慢慢飘落（a-shell 单条命令）

用法：
    yay

装好后在 a-shell 里直接敲 yay 就行，和 ba、maze 一样。
"""

import os
import random
import sys
import time

E = "\033"
RESET = E + "[0m"
DIM = E + "[2m"
BOLD = E + "[1m"
RED = E + "[31m"
GREEN = E + "[32m"
YELLOW = E + "[33m"
BLUE = E + "[34m"
MAGENTA = E + "[35m"
CYAN = E + "[36m"

GLYPH = "*+oxv."
COLORS = [RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN]


def term_size():
    try:
        s = os.get_terminal_size()
        return s.columns, s.lines
    except Exception:
        return 52, 24


def main():
    w, h = term_size()
    cols = max(24, min(w - 2, 60))
    rows = max(8, min(h - 7, 18))
    n = max(24, min(60, cols + 8))

    fx = [random.uniform(0, cols - 1) for _ in range(n)]
    fy = [-random.uniform(0, rows) for _ in range(n)]     # 从屏幕上方陆续落下
    vy = [random.uniform(0.18, 0.40) for _ in range(n)]   # 每帧 0.18~0.40 行：慢
    ci = [random.randrange(6) for _ in range(n)]

    out = sys.stdout
    out.write(E + "[2J" + E + "[H" + E + "[?25l")
    out.write(BOLD + YELLOW + "   \\o/    \\o/    \\o/     耶！！！" + RESET + "\n")
    out.write(DIM + "   " + "~" * min(cols, 40) + RESET + "\n")
    out.flush()

    try:
        for f in range(52):
            grid = [[" "] * cols for _ in range(rows)]
            cidx = [[0] * cols for _ in range(rows)]
            for i in range(n):
                fy[i] += vy[i]
                fx[i] += (random.randrange(5) - 2) * 0.12
                fx[i] = min(max(fx[i], 0.0), cols - 1.0)
                if fy[i] > rows - 1:
                    fy[i] = rows - 1.0          # 落到底部就停住，慢慢堆起来
                r, c = int(fy[i]), int(fx[i])
                if r < 0:
                    continue                     # 还在屏幕上方，先不画
                grid[r][c] = GLYPH[ci[i] % 6]
                cidx[r][c] = ci[i] + 1

            if f:
                out.write(E + "[%dA" % rows)
            buf = []
            for r in range(rows):
                last = 0
                for c in range(cols):
                    cc = cidx[r][c]
                    if cc != last:
                        buf.append(RESET if cc == 0 else COLORS[cc - 1])
                        last = cc
                    buf.append(grid[r][c])
                if last:
                    buf.append(RESET)
                buf.append("\n")
            out.write("".join(buf))
            out.flush()
            time.sleep(0.105)
    except KeyboardInterrupt:
        pass
    finally:
        out.write(E + "[?25h")

    out.write("\n" + BOLD + MAGENTA + "  耶！彩带飘完了，地上有点乱。" + RESET + "\n")
    out.write(DIM + "  （虚拟彩带，不用扫。）" + RESET + "\n")
    out.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
