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
# 直连 → jsDelivr → gh-proxy → ghproxy
MIRRORS="
https://raw.githubusercontent.com/$REPO/$BRANCH
https://cdn.jsdelivr.net/gh/$REPO@$BRANCH
https://gh-proxy.com/https://raw.githubusercontent.com/$REPO/$BRANCH
https://ghproxy.net/https://raw.githubusercontent.com/$REPO/$BRANCH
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
        if [ -s "$_dest" ] && ! grep -qiE '^ *(<!doctype|<html|404:|500:|error)' "$_dest"; then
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
if [ -f "$DOC/candybag.c" ]; then
    if command -v clang >/dev/null 2>&1; then
        say "编译 candybag.wasm"
        if clang -O2 "$DOC/candybag.c" -o "$BIN/candybag.wasm" 2>/dev/null; then
            ok "编译成功"
        else
            warn "首次编译失败，改用 -DCB_NO_SLEEP 重试"
            clang -O2 -DCB_NO_SLEEP "$DOC/candybag.c" -o "$BIN/candybag.wasm" \
                && ok "降级编译成功" || warn "编译失败，把报错发我"
        fi
        [ -f "$BIN/candybag.wasm" ] && chmod +x "$BIN/candybag.wasm"
    else
        warn "找不到 clang（a-Shell 一般自带）"
    fi
fi

# ---------- 3. ba / badapple ----------
say "取 ba / badapple"
fetch ba "$BIN/ba"
fetch badapple "$BIN/badapple"
chmod +x "$BIN/ba" "$BIN/badapple" 2>/dev/null

# ---------- 4. badapple.py / maze.py ----------
say "取 badapple.py / maze.py"
fetch badapple.py "$DOC/badapple.py"
fetch maze.py "$DOC/maze.py"

# ---------- 4b. maze 命令 ----------
say "取 maze"
fetch maze "$BIN/maze"
chmod +x "$BIN/maze" 2>/dev/null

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
echo "    candybag yay       # 撒彩带"
echo "    maze               # 极光迷宫小游戏"
echo "    ba                 # Bad Apple（首次要等 1-2 分钟转换）"
