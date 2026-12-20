#!/bin/sh
# install.sh —— candybag 联网安装（在 a-shell 里运行）
#
# 用法：
#   curl -L <这个文件的链接> | sh
#
# 上传前只需要改下面 REPO 这一行，换成你的 GitHub 用户名/仓库名
REPO="command-block-China/candybag"
BRANCH="main"

# ---------------------------------------------------------------
# 国内网络下 raw.githubusercontent.com 经常打不开，所以按顺序试这几个镜像：
# github(无缓存) → jsDelivr → raw(有缓存) → gh-proxy
# 注意顺序：raw.githubusercontent.com 有 CDN 缓存，刚提交的文件要好几分钟才更新，
# 所以把 github.com/.../raw/refs/heads/... 放第一位，它不走那层缓存。
MIRRORS="
https://github.com/$REPO/raw/refs/heads/$BRANCH
https://cdn.jsdelivr.net/gh/$REPO@$BRANCH
https://raw.githubusercontent.com/$REPO/$BRANCH
https://gh-proxy.com/https://raw.githubusercontent.com/$REPO/$BRANCH
"
# ---------------------------------------------------------------

BIN="$HOME/Documents/bin"
DOC="$HOME/Documents"

say()  { printf '\033[36m==>\033[0m %s\n' "$1"; }
warn() { printf '\033[33m[!]\033[0m %s\n' "$1"; }
ok()   { printf '\033[32m[ok]\033[0m %s\n' "$1"; }

mkdir -p "$BIN" "$DOC"

# fetch <文件名> <目标路径>
fetch() {
    _name="$1"
    _dest="$2"
    for _m in $MIRRORS; do
        rm -f "$_dest"
        curl -L --max-time 90 -o "$_dest" "$_m/$_name" 2>/dev/null
        # 镜像挂了会返回 404/500 的 HTML 页面，别把它当文件
        if [ -s "$_dest" ] && ! grep -qiE '^ *(<!doctype|<html|404:|500:|error|Couldn.t find|Failed to resolve|Package size exceeded)' "$_dest"; then
            ok "$_name（来自 $_m）"
            return 0
        fi
    done
    rm -f "$_dest"
    warn "$_name 下载失败（镜像都试过了）"
    return 1
}

# ---------- 1. 源码 ----------
say "取 candybag.c"
fetch candybag.c "$DOC/candybag.c" || warn "没有源码就没法编译，检查 REPO 是不是填对了：$REPO"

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
say "取 candybag.py / candybag"
fetch candybag.py "$DOC/candybag.py"
fetch candybag "$BIN/candybag"
chmod +x "$BIN/candybag" 2>/dev/null

# ---------- 3. ba / badapple ----------
say "取 ba / badapple"
fetch ba "$BIN/ba"
fetch badapple "$BIN/badapple"
chmod +x "$BIN/ba" "$BIN/badapple" 2>/dev/null

# ---------- 4. badapple.py / maze.py ----------
say "取 badapple.py / maze.py"
fetch badapple.py "$DOC/badapple.py"
fetch maze.py "$DOC/maze.py"
fetch yay.py "$DOC/yay.py"

# ---------- 4b. maze 命令 ----------
say "取 maze / yay"
fetch maze "$BIN/maze"
fetch yay "$BIN/yay"
chmod +x "$BIN/maze" "$BIN/yay" 2>/dev/null

# ---------- 5. 视频 ----------
if [ -f "$DOC/badapple.mp4" ]; then
    ok "badapple.mp4 已存在，跳过"
else
    say "取 badapple.mp4（13.8MB，慢就等一会儿）"
    fetch badapple.mp4 "$DOC/badapple.mp4" \
        || warn "视频没下下来，稍后手动放到 ~/Documents/badapple.mp4 即可"
fi

# ---------- 6. 依赖 ----------
command -v ffmpeg >/dev/null 2>&1 || warn "Bad Apple 需要 ffmpeg：pkg install ffmpeg"

echo
say "装完了，试试："
echo "    candybag list      # 全部彩蛋"
echo "    candybag           # 随机来一个"
echo "    candybag yay       # 撒彩带（candybag 里）"
echo "    yay                # 撒彩带（独立命令，和 ba / maze 一样）"
echo "    maze               # 极光迷宫小游戏"
echo "    ba                 # Bad Apple（首次要等 1-2 分钟转换）"

command -v candybag >/dev/null 2>&1 || warn 'candybag 还不在 PATH：先敲 export PATH="$HOME/Documents/bin:$PATH"，然后重启 a-Shell'
