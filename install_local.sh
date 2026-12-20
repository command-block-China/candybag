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
# a-Shell 自带的 clang 默认目标是 iOS 原生（Mach-O），直接 clang x.c -o x.wasm
# 产出的是原生二进制，a-Shell 加载时会报错。必须显式指定 wasm32-wasi 目标，
# 编完再用魔数 \0asm 验一遍，确认真的是 WebAssembly。
is_wasm() {
    [ -s "$1" ] || return 1
    if command -v python3 >/dev/null 2>&1; then
        python3 -c 'import sys;sys.exit(0 if open(sys.argv[1],"rb").read(4)==b"\x00asm" else 1)' "$1"
    else
        return 0
    fi
}

build_wasm() {
    _log="$DOC/.cb_build.log"
    : > "$_log"
    _n=0
    for _flags in \
        "-O2 -target wasm32-wasi" \
        "-O2 -target wasm32-wasi -DCB_NO_SLEEP" \
        "-O2 -target wasm32-wasi -Wl,--export-all" \
        "-O2 -target wasm32-wasi -DCB_NO_SLEEP -Wl,--export-all"; do
        _n=$((_n + 1))
        rm -f "$BIN/candybag.wasm"
        clang $_flags "$DOC/candybag.c" -o "$BIN/candybag.wasm" 2>>"$_log" \
            && is_wasm "$BIN/candybag.wasm" \
            && { ok "编译成功（clang $_flags）"; return 0; }
        warn "第 $_n 组参数不行，换下一组"
    done
    rm -f "$BIN/candybag.wasm"
    return 1
}

if [ -f "$DOC/candybag.c" ]; then
    if command -v clang >/dev/null 2>&1; then
        say "编译 candybag.wasm"
        if build_wasm; then
            chmod +x "$BIN/candybag.wasm"
        else
            warn "wasm 没编出来 —— 不影响使用，等一下会装 Python 版 candybag"
            if [ -s "$DOC/.cb_build.log" ]; then
                warn "编译日志最后 10 行（想看原因就看）："
                tail -10 "$DOC/.cb_build.log"
            else
                warn "编译器没报错，但产物不是 wasm（目标架构不对）"
            fi
            warn "把上面这几行发我，我按你的 clang 版本改参数"
        fi
    else
        warn "找不到 clang（a-Shell 一般自带；精简版先 pkg install clang）"
    fi
fi

# ---------- 2c. candybag 本体（python 版，不依赖编译）----------
if [ -f "$HERE/candybag.py" ]; then
    cp "$HERE/candybag.py" "$DOC/candybag.py"
    ok "candybag.py -> ~/Documents/candybag.py"
else
    warn "缺少 candybag.py"
fi
if [ -f "$HERE/candybag" ]; then
    cp "$HERE/candybag" "$BIN/candybag"
    chmod +x "$BIN/candybag"
    ok "candybag -> ~/Documents/bin/candybag"
else
    warn "缺少 candybag 启动器"
fi

# ---------- 3. ba / badapple / maze ----------
for cmd in ba badapple maze yay; do
    if [ -f "$HERE/$cmd" ]; then
        cp "$HERE/$cmd" "$BIN/$cmd"
        chmod +x "$BIN/$cmd"
        ok "$cmd -> ~/Documents/bin/$cmd"
    else
        warn "缺少 $cmd"
    fi
done

# ---------- 4. badapple.py / maze.py ----------
for pyf in badapple.py maze.py yay.py; do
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

command -v candybag >/dev/null 2>&1 || warn 'candybag 还不在 PATH：先敲 export PATH="$HOME/Documents/bin:$PATH"，然后重启 a-Shell'
