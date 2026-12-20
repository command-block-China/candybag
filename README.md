# candybag —— a-shell 彩蛋扩展包

一个命令，一堆没用的但好玩的彩蛋。外加一个 `ba` 专门放 Bad Apple 字符动画。

## 包里有什么

| 文件 | 作用 | 装到哪 |
|---|---|---|
| `candybag.c` | 全部彩蛋的源码（单文件） | `~/Documents/candybag.c` |
| `candybag` | 启动器：**优先用 Python 版**，没有才退回 wasm | `~/Documents/bin/candybag` |
| `candybag.py` | 彩蛋本体（纯 Python，不需要编译，推荐主力） | `~/Documents/candybag.py` |
| `candybag.wasm` | 可选：用 clang 在设备上编译的 wasm 版 | `~/Documents/bin/candybag.wasm` |
| `ba` | Bad Apple 启动器（shell 脚本） | `~/Documents/bin/ba` |
| `badapple` | `ba` 的别名 | `~/Documents/bin/badapple` |
| `maze` | 极光迷宫启动器 | `~/Documents/bin/maze` |
| `yay` | 撒彩带启动器（独立命令，和 ba / maze 一样） | `~/Documents/bin/yay` |
| `yay.py` | 撒彩带本体（纯 Python） | `~/Documents/yay.py` |
| `maze.py` | 极光迷宫本体（会自动判断单键/指令模式） | `~/Documents/maze.py` |
| `badapple.py` | 字符动画播放器（音轨、终端宽度都修过了） | `~/Documents/badapple.py` |
| `badapple.mp4` | 视频（512×384, 30fps, 219 秒, 13.8MB） | `~/Documents/badapple.mp4` |
| `install_local.sh` | **离线安装**：文件已在手机上，一点网都不用 | 不用装，跑一次 |
| `install.sh` | **联网安装**：从 GitHub 拉，带国内镜像 | 不用装，跑一次 |

**为什么 `ba` 不能做成 `candybag ba`：** a-shell 的 WASM 沙箱里没有 `fork`/`exec`，`candybag.wasm` 没法启动 `python3`。所以彩蛋归彩蛋（WASM），Bad Apple 归 Bad Apple（shell 脚本调 python3）。

---

## 路线 A：离线安装（推荐，不需要 GitHub、不需要联网）

适合：文件已经在这台手机上，或者 GitHub 打不开。

1. 把 `candybag.c`、`ba`、`badapple`、`maze`、`badapple.py`、`maze.py`、`badapple.mp4`、`install_local.sh` 下载到手机；
2. 打开「文件」App → 「我的 iPhone」→ **a-Shell** → 进入 `Documents`，把上面这些全丢进去；
3. 回到 a-Shell，敲：

   ```sh
   cd ~/Documents
   sh install_local.sh
   ```

脚本会自己编译 `candybag.wasm`、装 `ba`/`badapple` 到 `bin/`、放好 py 和视频、检查 ffmpeg。编译失败会自动加 `-DCB_NO_SLEEP` 重试一次（给缺 `nanosleep` 的工具链兜底）。全程不访问网络。

---

## 路线 B：联网安装（仓库已建好）

仓库：<https://github.com/command-block-China/candybag>（public，main 分支）

在 a-Shell 里三选一，哪条通就用哪条：

```sh
# 1. 直连（国内可能连不上）
curl -L https://raw.githubusercontent.com/command-block-China/candybag/main/install.sh | sh

# 2. jsDelivr CDN（国内一般能通）
curl -L https://cdn.jsdelivr.net/gh/command-block-China/candybag@main/install.sh | sh

# 3. gh-proxy 反代（国内一般能通）
curl -L https://gh-proxy.com/https://raw.githubusercontent.com/command-block-China/candybag/main/install.sh | sh
```

`install.sh` 内部还会再自动试一遍这四个源（直连 → jsDelivr → gh-proxy → ghproxy），
哪一个先通就用哪一个，并打印实际生效的镜像；镜像返回的 404/500 错误页会被识别出来跳过，不会当成文件写进系统。

### 改代码后怎么更新

本地改完 `candybag.c`，重新 push 或者网页上传覆盖，然后：

```sh
clang -O2 ~/Documents/candybag.c -o ~/Documents/bin/candybag.wasm   # 或重跑 install.sh
```

> 13.8MB 的视频走镜像会慢。想快就把 `badapple.mp4` 传到仓库的 **Releases**，
> 然后手动 `curl -o ~/Documents/badapple.mp4 <Release 链接>`，其余文件用脚本装。

---

## 能玩什么

| 命令 | 效果 |
|---|---|
| `candybag` | 随机来一个（默认行为） |
| `candybag list` | 全部彩蛋菜单 |
| `candybag ghost` | 幽灵终端：假装有个 ghost 在你机器上敲过命令 |
| `candybag potato` | 系统土豆化，带进度条 |
| `candybag crash` | 假内核崩溃，最后告诉你「开玩笑的」 |
| `candybag wisdom` | 终端贤者随机语录 |
| `candybag secret` | 藏着一只猫（`candybag cat` 也行） |
| `candybag roulette` | 彩蛋轮盘，转速不均匀 |
| `candybag matrix` | 终端字符雨 |
| `candybag hack` | 假入侵滚屏，最后坦白「开玩笑的」 |
| `candybag train` | 一列火车横穿终端（致敬 `sl`，别名 `candybag sl`） |
| `candybag coffee` | 一杯会冒热气的 ASCII 咖啡 |
| `candybag coin` | 抛硬币 + 一句今日建议 |
| `candybag dice` | 掷骰子，带滚动动画 |
| `candybag progress` | 假安装进度条（装了个寂寞） |
| `candybag luck` | 今日运势，种子是当天日期，一天内稳定 |
| `candybag crt` | 老式显示器关机的收缩特效 |
| `candybag weather` | 终端市天气预报 |
| `candybag yay` | 撒彩带，从屏幕上方慢慢飘落（别名 `yeah` / `confetti`） |
| `candybag badapple` | 提示你改用 `ba`（WASM 跑不了 python） |
| `ba` / `badapple` | Bad Apple 字符动画 |
| `maze` | 极光迷宫小游戏（WASD 走迷宫，R 重开，L 改大小） |
| `yay` | 撒彩带，从屏幕上方慢慢飘落（独立命令，不用 candybag 前缀） |

所有彩蛋都有停顿和逐字输出，不是一下子糊满屏幕。

**想跑 WebAssembly 版**（默认走 Python，因为它永远不会因为编译失败而消失）：

```
CB_USE_WASM=1 candybag list
```

**`candybag: command not found` 怎么办**（两种原因，一条命令区分）：

```
ls -l ~/Documents/bin ; echo "PATH=$PATH"
```

- `bin` 里没有 `candybag` → 没装上，重跑 `sh ~/Documents/install.sh`
- 有 `candybag` 但 PATH 里没有 `~/Documents/bin` → 敲 `export PATH="$HOME/Documents/bin:$PATH"`

## Bad Apple 的可调参数

```sh
ba                  # 全屏播放（宽度自动适配终端，最多 107 列）
ba --width 80       # 手动限制宽度
ba --fps 24         # 改帧率（默认 20）
ba --no-audio       # 静音
ba --rebuild        # 强制重新转换视频帧
ba --sync 0.4       # 画面抢跑 0.4 秒，用来对音画不同步
ba --test 30        # 只渲染 30 帧就退出（自检用）
```

第一次运行会用 ffmpeg 把视频转成原始灰度帧（约 1–2 分钟，终端里会滚 ffmpeg 的进度），之后走缓存，秒开。

**换了终端宽度或帧率**会自动重新转一次，因为缓存按 `宽×高@帧率` 记。缓存文件是 `~/Documents/badapple_frames.raw`（约 6–19MB）和 `badapple_frames.meta`，不想要了直接 `rm`。音轨会被抽成 `~/Documents/badapple.m4a`（约 3.4MB），也只抽一次。

## 依赖

- `candybag`：无（`clang` 只在安装时用一次，a-shell 自带）
- `ba`：`ffmpeg`（`pkg install ffmpeg`）+ a-shell 自带的 `play`

## 自己加彩蛋

在 `candybag.c` 里照 `egg_cat()` 的写法加一个函数，然后两处各加一行：

```c
/* dispatch() 里 */
if (!strcmp(name, "mine")) { egg_mine(); return 1; }

/* main() 顶部的 eggs[] 里，加进去才会被 random 抽到 */
```

改完重新编译：

```sh
clang -O2 ~/Documents/candybag.c -o ~/Documents/bin/candybag.wasm
```

## 常见问题

**编译报 `nanosleep` 相关的错**
安装脚本已自动加 `-DCB_NO_SLEEP` 重试。手动编译时：

```sh
clang -O2 -DCB_NO_SLEEP ~/Documents/candybag.c -o ~/Documents/bin/candybag.wasm
```

**`candybag: command not found`**

```sh
ls -l ~/Documents/bin/
chmod +x ~/Documents/bin/candybag.wasm
```

**`ba` 报找不到视频**
视频必须在 `~/Documents/badapple.mp4`，`ba` 会自动 `cd` 到那里。

**画面折行 / 只剩几列**
`ba` 会读终端列数自动缩放；如果还是不对，`ba --width 40` 手动压一下。

**想进官方源（让别人 `pkg install candybag`）**
`pkg` 只认仓库根目录下 `名字.wasm` 形式的预编译文件。需要你把 `candybag.wasm` 也放上去，然后给 [holzschu/a-Shell-commands](https://github.com/holzschu/a-Shell-commands) 提 PR。

---

## 装不上怎么办（a-Shell 常见坑）

**坑 1：`curl ... | sh` 在 a-Shell 里用不了** —— a-Shell 的 `sh` 只接受文件名参数，不吃管道。必须分两步：

```
cd ~/Documents
curl -L -o install.sh https://raw.githubusercontent.com/command-block-China/candybag/main/install.sh
sh install.sh
```

**坑 2：GitHub 打不开。** 换成镜像下载同一份 `install.sh`，再 `sh install.sh`：

```
curl -L -o install.sh https://cdn.jsdelivr.net/gh/command-block-China/candybag@main/install.sh
# 或
curl -L -o install.sh https://gh-proxy.com/https://raw.githubusercontent.com/command-block-China/candybag/main/install.sh
```

**坑 3：一点网都不想用。** 用完整包（zip 或 tar.gz），解压到 `~/Documents`，然后：

```
cd ~/Documents
sh install_local.sh
```

**坑 4：`curl` 也报错 / 只有 Safari 能上网。** 在 Safari 里下载完整包 → 文件 App 里点一下解压 → 长按全选「移动」到「我的 iPhone → a-Shell → Documents」→ 回到 a-Shell 执行 `sh install_local.sh`。

**排错三连（把输出发我就能定位）：**

```
which curl sh python3 clang unzip tar
curl -sIL https://raw.githubusercontent.com/command-block-China/candybag/main/install.sh | head -3
python3 -c 'import sys;print(sys.version)'
```
