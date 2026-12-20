#!/bin/sh
# install_local.sh —— candybag 离线安装（不联网，文件都在当前目录）
#
# 用法：把这一堆文件放进 a-Shell 的 Documents，然后
#     cd ~/Documents
#     sh install_local.sh

HERE=$(cd "$(dirname "$0")" 2>/dev/null && pwd) || HERE="$PWD"
[ -d "$HERE" ] || HERE="$PWD"

BIN="$HOME/Documents/bin"
DOC="$HOME/Documents"

say()  { printf '\033[36m==>\033[0m %s\n' "$1"; }
warn() { printf '\033[33m[!]\033[0m %s\n' "$1"; }
ok()   { printf '\033[32m[ok]\033[0m %s\n' "$1"; }

mkdir -p "$BIN" "$DOC"

# ---------- 1. 源码 ----------
if [ -f "$HERE/candybag.c" ]; then
    cp "$HERE/candybag.c" "$DOC/candybag.c"
    ok "candybag.c -> ~/Documents/candybag.c"
else
    warn "缺少 candybag.c，跳过编译"
fi

# ---------- 2. 编译 ----------
if [ -f "$DOC/candybag.c" ]; then
    if command -v clang >/dev/null 2>&1; then
        say "编译 candybag.wasm（几秒钟）"
        if clang -O2 "$DOC/candybag.c" -o "$BIN/candybag.wasm" 2>/dev/null; then
            ok "编译成功"
        else
            warn "首次编译失败（多半是 nanosleep），改用 -DCB_NO_SLEEP 重试"
            if clang -O2 -DCB_NO_SLEEP "$DOC/candybag.c" -o "$BIN/candybag.wasm"; then
                ok "降级编译成功（动画会变成瞬间输出，功能正常）"
            else
                warn "编译仍失败，把终端里的报错发我"
            fi
        fi
        [ -f "$BIN/candybag.wasm" ] && chmod +x "$BIN/candybag.wasm"
    else
        warn "找不到 clang（a-Shell 一般自带；若是精简版请先 pkg install clang）"
    fi
fi

# ---------- 3. ba / badapple / maze ----------
for cmd in ba badapple maze; do
    if [ -f "$HERE/$cmd" ]; then
        cp "$HERE/$cmd" "$BIN/$cmd"
        chmod +x "$BIN/$cmd"
        ok "$cmd -> ~/Documents/bin/$cmd"
    else
        warn "缺少 $cmd"
    fi
done

# ---------- 4. badapple.py / maze.py ----------
for pyf in badapple.py maze.py; do
    if [ -f "$HERE/$pyf" ]; then
        cp "$HERE/$pyf" "$DOC/$pyf"
        ok "$pyf -> ~/Documents/$pyf"
    else
        warn "缺少 $pyf"
    fi
done

# ---------- 5. 视频 ----------
if [ -f "$HERE/badapple.mp4" ]; then
    if [ -f "$DOC/badapple.mp4" ]; then
        ok "badapple.mp4 已在 ~/Documents，未覆盖"
    else
        say "复制视频（13.8MB，稍等）"
        cp "$HERE/badapple.mp4" "$DOC/badapple.mp4"
        ok "badapple.mp4 -> ~/Documents/badapple.mp4"
    fi
elif [ ! -f "$DOC/badapple.mp4" ]; then
    warn "没找到 badapple.mp4，Bad Apple 会跑不起来（放到 ~/Documents 即可）"
fi

# ---------- 6. 依赖 ----------
if ! command -v ffmpeg >/dev/null 2>&1; then
    warn "Bad Apple 需要 ffmpeg：运行 pkg install ffmpeg"
fi

echo
say "装完了，试试："
echo "    candybag list      # 全部彩蛋"
echo "    candybag           # 随机来一个"
echo "    candybag yay       # 撒彩带"
echo "    maze               # 极光迷宫"
echo "    ba                 # Bad Apple（首次要等 1-2 分钟转换）"
