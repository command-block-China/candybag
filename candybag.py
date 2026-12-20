#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""candybag —— 一个装满彩蛋的命令行口袋（纯 Python 版）

和 candybag.c 是同一套彩蛋，但不需要 clang 编译，a-Shell 里装了 python3 就能跑。
用法：
    candybag            随机来一个
    candybag list       列出全部彩蛋
    candybag yay        撒彩带
"""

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
GRAY = E + "[90m"


def w(s):
    sys.stdout.write(s)


def flush():
    sys.stdout.flush()


def ms(v):
    time.sleep(v / 1000.0)


def line():
    w(DIM + "────────────────────────────────────────" + RESET + "\n")


def prompt(who):
    w(GRAY + who + "@a-shell" + RESET + " " + BLUE + "~" + RESET + " % ")


# ---------- 1. 幽灵终端 ----------
def egg_ghost():
    w(E + "[2J" + E + "[H")
    w(GRAY + "[system] session restored from a forgotten window..." + RESET + "\n\n")
    ms(400)
    w(YELLOW + "Last login: Thu Jan  1 03:14:15 1970 on ttys000" + RESET + "\n")
    prompt("ghost")
    w("rm -rf / --no-preserve-root\n")
    ms(500)
    w(RED + "rm: it is not wise to delete the ground you stand on." + RESET + "\n")
    ms(400)
    prompt("ghost")
    w("sudo make me a sandwich\n")
    ms(300)
    w(GREEN + "[sudo] password for ghost: ********" + RESET + "\n")
    ms(400)
    w(YELLOW + "What? Make it yourself." + RESET + "\n")
    ms(300)
    prompt("ghost")
    w("exit\n\n")
    ms(300)
    w(GRAY + "[system] the ghost has left the terminal." + RESET + "\n")
    line()
    w("彩蛋 " + BOLD + "ghost" + RESET + " —— 它只是路过，什么也没删。\n")


# ---------- 2. 土豆化系统 ----------
def egg_potato():
    w("\n" + YELLOW + BOLD + "[ POTATO.EXE ]" + RESET + "\n")
    w("正在将系统转化为碳水化合物...\n  ")
    for _ in range(20):
        w("█")
        flush()
        ms(40)
    w(" 100%\n\n")
    w("  CPU:  马铃薯淀粉核心 × 4\n")
    w("  内存: 约 2 颗土豆（其中 1 颗已发芽）\n")
    w("  存储: 薯条卷，可用空间取决于切法\n")
    w("  网络: 土豆电池供电，延迟 = 挖一颗土豆的时间\n")
    w("  内核: Potato Kernel 3.14\n\n")
    w(YELLOW + "系统已成功土豆化。" + RESET + "\n")
    w(DIM + "（没有任何文件受伤害，除了你的期待。）" + RESET + "\n")
    line()


# ---------- 3. 假内核崩溃 ----------
def egg_crash():
    w("\n" + E + "[41m" + E + "[97m" + BOLD + "  KERNEL  PANIC  " + RESET + "\n\n")
    w("  a-shell has encountered an unexpected amount of whimsy.\n")
    w("  Error code: 0xDEADBEEF (but not really)\n")
    w("  Dumping fake memory... ")
    flush()
    for i in range(48):
        w("%02x" % ((i * 37 + 11) & 0xFF))
        if i % 8 == 7:
            w(" ")
        flush()
        ms(15)
    w("\n\n")
    ms(600)
    w(DIM + "  just kidding. nothing is broken." + RESET + "\n")
    w("  输入 " + BOLD + "candybag list" + RESET + " 看看其他彩蛋。\n")
    line()


# ---------- 4. 终端贤者 ----------
QUOTES = [
    "你无法两次踏进同一条终端，因为 a-shell 会重置窗口。",
    "rm -rf 是唯一一个「越确认越后悔」的命令。",
    "There is no place like ~/",
    "The best way to predict the future is to git commit it.",
    "如果你迷路了，输入 pwd，然后接受现实。",
    "A shell is just a window with commitment issues.",
    "不要害怕 404，它只是宇宙在说「这里什么都没有，包括答案」。",
    "编译失败是编译器在保护你，免受自己代码的伤害。",
    "所谓「生产环境」，就是一台没有人敢碰的机器。",
    "今天也是适合备份的一天。",
    "写代码五分钟，改错号两小时——这说明写的时候很快乐。",
    "没有 bug，只有尚未被文档承认的特性。",
]


def egg_wisdom():
    w("\n" + CYAN + "「" + random.choice(QUOTES) + "」" + RESET + "\n")
    w(DIM + "—— 终端贤者" + RESET + "\n")
    line()


# ---------- 5. 藏起来的猫 ----------
def egg_cat():
    w("\n" + MAGENTA)
    w("        /\\_/\\   \n")
    w("       ( o.o )  \n")
    w("        > ^ <   \n")
    w(RESET + "\n")
    w("   you found the cat.\n")
    w("   it was here the whole time.\n")
    line()


# ---------- 6. 彩蛋轮盘 ----------
OUTCOMES = [
    GREEN + "恭喜！你获得了一次免费的重启机会（但没人会去用）。" + RESET,
    RED + "不幸：你的文件正在生闷气，原因是文件名里有个空格。" + RESET,
    YELLOW + "命运：面包将在 3 秒后变凉，这与代码无关。" + RESET,
    CYAN + "启示：鱼不会说话，但它会记仇。" + RESET,
    MAGENTA + "魔术：你的帽子消失了。它一直都在，只是你换了视角。" + RESET,
    BLUE + "预言：月亮今天不上班，请自行发光。" + RESET,
    DIM + "[空]" + RESET + " 轮盘转到了空白——这就是生活。",
]


def egg_roulette():
    print()
    w(DIM + "彩蛋轮盘转动中" + RESET)
    flush()
    for i in range(12):
        w(".")
        flush()
        ms(70 + (i * 13) % 90)
    w("\n\n  " + random.choice(OUTCOMES) + "\n\n")
    line()


# ---------- 7. 字符雨 ----------
def egg_matrix():
    pool = "01アイウエオカキクケコサシスセソタチツテト"
    w(E + "[2J" + E + "[H")
    for _ in range(14):
        w(GREEN)
        for _ in range(56):
            w(random.choice(pool) if random.randrange(7) == 0 else " ")
        w(RESET + "\n")
        flush()
        ms(55)
    w("\n" + DIM + "（字符雨只是路过，你的文件一个都没被加密。）" + RESET + "\n")
    line()


# ---------- 8. ba 提示 ----------
def egg_badapple_hint():
    w("\n" + YELLOW + "Bad Apple 字符动画是一个独立命令，不在 candybag 里。" + RESET + "\n")
    w("原因：字符动画要调 ffmpeg + python 播放，交给大家伙各自去跑更稳。\n\n")
    w("请直接输入：\n\n")
    w("  " + BOLD + "ba" + RESET + "          # 或 badapple\n\n")
    w("如果提示找不到命令，重新运行一次 install.sh 即可。\n")
    line()


# ---------- 9. 假入侵 ----------
def egg_hack():
    w(E + "[2J" + E + "[H")
    w(GREEN + "root@a-shell" + RESET + ":" + BLUE + "~" + RESET + "# ./hack --target=phone\n\n")
    for _ in range(16):
        k = random.randrange(10)
        if k == 0:
            w(GREEN + "[*] 扫描目标 192.168.%d.%d ..." % (random.randrange(255), random.randrange(255)) + RESET + "\n")
        elif k == 1:
            w(GREEN + "[+] 22/tcp 开放 (ssh)" + RESET + "\n")
        elif k == 2:
            w(GREEN + "[+] 443/tcp 开放 (https)" + RESET + "\n")
        elif k == 3:
            w(YELLOW + "[!] 防火墙规则有点随缘，绕一下" + RESET + "\n")
        elif k == 4:
            w(GRAY + "[*] 抓包中，已捕获 %d 个包" % (1000 + random.randrange(9000)) + RESET + "\n")
        elif k == 5:
            w(GREEN + "[+] 哈希 0x%04x%04x 命中字典：hunter2" % (random.randrange(65536), random.randrange(65536)) + RESET + "\n")
        elif k == 6:
            w(GREEN + "[*] 提权中 ..." + RESET + "\n")
        elif k == 7:
            w(GREEN + "[+] 已获得 root（并不是）" + RESET + "\n")
        elif k == 8:
            w(GREEN + "[*] 正在把你的壁纸换成猫 ..." + RESET + "\n")
        else:
            w(YELLOW + "[!] 检测到良心，进程已终止" + RESET + "\n")
        flush()
        ms(120 + random.randrange(180))
    w("\n" + E + "[41m" + E + "[97m" + BOLD + "  ACCESS  GRANTED  " + RESET + "\n")
    ms(700)
    w(DIM + "\n……开玩笑的。你的手机好好的，壁纸也还在。" + RESET + "\n")
    line()


# ---------- 10. 火车过站 ----------
def egg_train():
    art = [
        "      __________      ",
        "  ___|  ________|___  ",
        " |___|_|        |___| ",
        "  (o)            (o)  ",
    ]
    ln = len(art[0])
    w(E + "[2J" + E + "[H")
    x = 60
    while x > -ln:
        w(E + "[H")
        for row in art:
            pad = x if x > 0 else 0
            body = row[-x:] if x < 0 else row
            w(" " * pad + body + E + "[K\n")
        flush()
        ms(35)
        x -= 2
    w(E + "[H" + E + "[J")
    w(DIM + "（致敬 sl。这列火车不载人，也不耽误你上班。）" + RESET + "\n")
    line()


# ---------- 11. 一杯咖啡 ----------
def egg_coffee():
    steam = [
        ["   ( (   ", "    ) )  ", "   ( (   "],
        ["   ) )   ", "  ( (    ", "   ) )   "],
        ["  ( (    ", "   ) )   ", "  ( (    "],
    ]
    w("\n")
    for f in range(6):
        if f:
            w(E + "[4A")
        for s in steam[f % 3]:
            w(YELLOW + s + RESET + "\n")
        w("\n")
        flush()
        ms(260)
    w(GRAY + "    ........\n")
    w("    |      |]\n")
    w("    \\      /\n")
    w("     `----'\n" + RESET)
    w("\n你的咖啡好了。可惜它是画出来的。\n")
    line()


# ---------- 12. 抛硬币 ----------
def egg_coin():
    frames = ["( - )", "( | )", "( O )", "( | )"]
    w("\n  ")
    for i in range(14):
        w("\r  " + BOLD + YELLOW + frames[i % 4] + RESET)
        flush()
        ms(60 + i * 12)
    head = random.randrange(2) == 0
    w("\r  " + BOLD + ("正面 —— 今天适合先做最难的那件事。" if head
                        else "反面 —— 今天适合先把桌面收拾了。") + RESET + "\n\n")
    line()


# ---------- 13. 掷骰子 ----------
FACES = [
    ["+-----+", "|     |", "|  o  |", "|     |", "+-----+"],
    ["+-----+", "| o   |", "|     |", "|   o |", "+-----+"],
    ["+-----+", "| o   |", "|  o  |", "|   o |", "+-----+"],
    ["+-----+", "| o o |", "|     |", "| o o |", "+-----+"],
    ["+-----+", "| o o |", "|  o  |", "| o o |", "+-----+"],
    ["+-----+", "| o o |", "| o o |", "| o o |", "+-----+"],
]


def egg_dice():
    w("\n")
    for f in range(8):
        v = random.randrange(6)
        if f:
            w(E + "[5A")
        for r in FACES[v]:
            w("   " + CYAN + r + RESET + "\n")
        flush()
        ms(70 + f * 25)
    v = random.randrange(6)
    w(E + "[5A")
    for r in FACES[v]:
        w("   " + BOLD + YELLOW + r + RESET + "\n")
    w("\n   掷出 " + BOLD + str(v + 1) + RESET + " 点。\n")
    line()


# ---------- 14. 假安装进度条 ----------
def egg_progress():
    stages = ["解压宇宙基础包", "编译量子内核", "下载更多内存", "重写物理定律", "校准你的耐心"]
    n = len(stages)
    w("\n")
    for s, name in enumerate(stages, 1):
        w("  [%d/%d] %s\n  " % (s, n, name))
        for p in range(21):
            w("\r  " + "".join("#" if i < p else "." for i in range(20)) + " %3d%%" % (p * 5))
            flush()
            ms(8 + random.randrange(60))
        w("\n")
    w("\n" + GREEN + "安装完成。" + RESET + "\n")
    w(DIM + "（实际上什么也没安装，磁盘占用 0 字节。）" + RESET + "\n")
    line()


# ---------- 15. 今日运势 ----------
MOOD = ["大吉", "中吉", "小吉", "平", "末吉", "凶（但没人在意）"]
ADVICE = [
    "今天写下的代码，明天会成为别人的谜题。",
    "适合备份，不适合 rm -rf。",
    "有人会在你身后看你屏幕，请把窗口调小。",
    "今日宜早睡，忌硬撑。",
    "会有一个 bug 自己消失，别问为什么。",
    "你的终端今天心情不错，可以多敲两条命令。",
    "别在深夜重构，你会恨早上的自己。",
    "今天适合把「以后再说」的事做掉一件。",
]


def egg_luck():
    seed = int(time.time()) // 86400
    r = random.Random(seed)          # 同一天结果固定
    w("\n  " + BOLD + "今日运势：" + r.choice(MOOD) + RESET + "\n\n")
    w("  " + r.choice(ADVICE) + "\n\n")
    w(DIM + "  （种子来自今天的日期，明天会自动换一份。）" + RESET + "\n")
    line()


# ---------- 16. 关机特效 ----------
def egg_crt():
    w(E + "[2J" + E + "[H")
    rows = 12
    while rows > 0:
        w(E + "[H")
        for _ in range(rows):
            w((GRAY + "▒" + RESET) * 56 + "\n")
        flush()
        ms(180)
        rows //= 2
    w(E + "[H" + E + "[2J")
    w(DIM + "  ▪\n" + RESET)
    ms(400)
    w(E + "[2J" + E + "[H")
    w(GRAY + "  signal lost." + RESET + "\n\n")
    w("  别担心，屏幕没坏，你的手机也没关机。\n")
    line()


# ---------- 17. 天气预报 ----------
def egg_weather():
    sky = ["   \\ . /      ", "  - ( ) -     ", "   / ' \\      "]
    report = [
        "晴，气温 22°C，体感像周五下午。",
        "多云，局部地区会有 bug 落下。",
        "小雨，建议带伞，也建议带备份。",
        "大风，注意你的窗口别被吹跑。",
        "雾，能见度低，看不清前路很正常。",
    ]
    city = ["终端市", "壳区", "光标县", "缓冲镇", "沙箱港"]
    w("\n")
    for s in sky:
        w(CYAN + s + RESET + "\n")
    w("\n  " + BOLD + random.choice(city) + RESET + " 今日天气\n")
    w("  " + random.choice(report) + "\n\n")
    w(DIM + "  数据来源：一台不太可靠的想象力。\n" + RESET)
    line()


# ---------- 18. 耶！撒彩带 ----------
def egg_yay():
    ROWS, COLS, N = 16, 52, 60
    glyph = "*+oxv."
    col = [RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN]

    fx = [1.0 + random.random() * (COLS - 4) for _ in range(N)]
    fy = [-random.random() * 18 for _ in range(N)]
    vy = [0.18 + random.randrange(45) / 200.0 for _ in range(N)]
    ci = [random.randrange(6) for _ in range(N)]

    w(E + "[2J" + E + "[H" + E + "[?25l")
    w(BOLD + YELLOW + "   \\o/    \\o/    \\o/     耶！！！" + RESET + "\n")
    w(DIM + "   ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" + RESET + "\n")

    try:
        for f in range(52):
            grid = [[" "] * COLS for _ in range(ROWS)]
            cidx = [[0] * COLS for _ in range(ROWS)]
            for i in range(N):
                fy[i] += vy[i]
                fx[i] += (random.randrange(5) - 2) * 0.12
                fx[i] = min(max(fx[i], 0.0), COLS - 1.0)
                fy[i] = min(max(fy[i], 0.0), ROWS - 1.0)
                r, c = int(fy[i]), int(fx[i])
                if 0 <= r < ROWS and 0 <= c < COLS:
                    grid[r][c] = glyph[ci[i] % 6]
                    cidx[r][c] = ci[i] + 1
            if f:
                w(E + "[%dA" % ROWS)
            buf = []
            for r in range(ROWS):
                last = 0
                for c in range(COLS):
                    cc = cidx[r][c]
                    if cc != last:
                        buf.append(RESET if cc == 0 else col[cc - 1])
                        last = cc
                    buf.append(grid[r][c])
                if last:
                    buf.append(RESET)
                buf.append("\n")
            w("".join(buf))
            flush()
            ms(105)
    finally:
        w(E + "[?25h")
    w("\n" + BOLD + MAGENTA + "  耶！彩带飘完了，地上有点乱。" + RESET + "\n")
    w(DIM + "  （虚拟彩带，不用扫。）" + RESET + "\n")
    line()


# ---------- 菜单 ----------
def show_list():
    w("\n" + BOLD + "candybag" + RESET + " —— 一个装满彩蛋的命令行口袋\n\n")
    for k, v in [
        ("ghost", "幽灵终端：假装有人路过"),
        ("potato", "把系统变成一颗土豆"),
        ("crash", "假内核崩溃（别担心）"),
        ("wisdom", "终端贤者随机语录"),
        ("secret", "藏着一只猫"),
        ("roulette", "彩蛋轮盘"),
        ("matrix", "终端字符雨"),
        ("hack", "假入侵滚屏（最后会坦白）"),
        ("train", "一列火车横穿终端"),
        ("coffee", "画一杯会冒热气的咖啡"),
        ("coin", "抛硬币"),
        ("dice", "掷骰子"),
        ("progress", "假安装进度条"),
        ("luck", "今日运势（按日期固定）"),
        ("crt", "关机特效"),
        ("weather", "终端市天气预报"),
        ("yay", "撒彩带（耶！）"),
        ("random", "随机触发一个彩蛋"),
        ("list", "显示这个菜单"),
        ("help", "用法说明"),
    ]:
        w("  %-10s %s\n" % (k, v))
    w("  " + DIM + "独立命令：" + RESET + " ba / badapple   Bad Apple 字符动画\n\n")
    line()


def show_help():
    w("\n用法：candybag <子命令>\n\n")
    w("  ghost | potato | crash | wisdom | secret | roulette | matrix\n")
    w("  hack | train | coffee | coin | dice | progress | luck | crt | weather | yay\n")
    w("  random   随机触发一个彩蛋\n")
    w("  list     列出全部彩蛋\n")
    w("  help     显示这段帮助\n\n")
    w("不带参数 = 随机来一个。\n")
    w("想玩 Bad Apple 字符动画？输入：" + BOLD + "ba" + RESET + "\n")
    line()


EGGS = ["ghost", "potato", "crash", "wisdom", "secret", "roulette", "matrix",
        "hack", "train", "coffee", "coin", "dice", "progress", "luck", "crt",
        "weather", "yay"]

MAP = {
    "ghost": egg_ghost, "potato": egg_potato, "crash": egg_crash,
    "wisdom": egg_wisdom, "secret": egg_cat, "cat": egg_cat,
    "roulette": egg_roulette, "matrix": egg_matrix, "hack": egg_hack,
    "train": egg_train, "sl": egg_train, "coffee": egg_coffee,
    "coin": egg_coin, "dice": egg_dice, "progress": egg_progress,
    "luck": egg_luck, "crt": egg_crt, "weather": egg_weather,
    "yay": egg_yay, "yeah": egg_yay, "confetti": egg_yay,
    "ba": egg_badapple_hint, "badapple": egg_badapple_hint,
    "list": show_list, "help": show_help, "-h": show_help, "--help": show_help,
}


def egg_maze_hint():
    w("\n迷宫是交互式的，candybag 里跑不了，请直接输入：\n\n  " + BOLD + "maze" + RESET + "\n\n")
    line()


MAP["maze"] = egg_maze_hint


def main(argv):
    random.seed()
    if len(argv) < 2:
        pick = random.choice(EGGS)
        MAP[pick]()
        w(DIM + "（输入 candybag list 查看全部彩蛋）" + RESET + "\n")
        return 0
    name = argv[1]
    if name == "random":
        pick = random.choice(EGGS)
        w(DIM + "随机彩蛋：" + pick + RESET + "\n")
        MAP[pick]()
        return 0
    fn = MAP.get(name)
    if fn:
        fn()
        return 0
    w("candybag: 不认识的子命令 '%s'\n" % name)
    w("试试 " + BOLD + "candybag list" + RESET + "\n")
    return 1


if __name__ == "__main__":
    try:
        code = main(sys.argv)
    except KeyboardInterrupt:
        code = 0
    finally:
        w(E + "[?25h" + RESET)
        flush()
    sys.exit(code)
