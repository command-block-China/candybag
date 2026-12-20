/* candybag.c —— a-shell 彩蛋扩展包（单文件多彩蛋）
 *
 * 编译（在 a-shell 里）：
 *     clang -O2 candybag.c -o candybag.wasm
 * 安装：
 *     cp candybag.wasm ~/Documents/bin/ && chmod +x ~/Documents/bin/candybag.wasm
 *
 * 注意：WASM 沙箱里不能 fork/exec，所以 ba / badapple 只能做成独立的
 *       shell 脚本，不能塞进这个 .wasm 里（见 install.sh）。
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ESC "\033"
#define DIM ESC "[2m"
#define BOLD ESC "[1m"
#define RED ESC "[31m"
#define GREEN ESC "[32m"
#define YELLOW ESC "[33m"
#define BLUE ESC "[34m"
#define MAGENTA ESC "[35m"
#define CYAN ESC "[36m"
#define GRAY ESC "[90m"
#define RESET ESC "[0m"

static void line(void) {
    printf(DIM "────────────────────────────────────────" RESET "\n");
}

#ifdef CB_NO_SLEEP
/* 某些 WASI 工具链没有 nanosleep，编译时加 -DCB_NO_SLEEP 即可走这个空实现 */
static void msleep(int ms) { (void)ms; }
#else
static void msleep(int ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}
#endif

static void prompt(const char *who) {
    printf(GRAY "%s@a-shell" RESET " " BLUE "~" RESET " %% ", who);
}

/* 1. 幽灵终端 ---------------------------------------------------------- */
static void egg_ghost(void) {
    printf(ESC "[2J" ESC "[H");
    printf(GRAY "[system] session restored from a forgotten window..." RESET "\n\n");
    msleep(400);

    printf(YELLOW "Last login: Thu Jan  1 03:14:15 1970 on ttys000" RESET "\n");
    prompt("ghost");
    printf("rm -rf / --no-preserve-root\n");
    msleep(500);
    printf(RED "rm: it is not wise to delete the ground you stand on." RESET "\n");
    msleep(400);

    prompt("ghost");
    printf("sudo make me a sandwich\n");
    msleep(300);
    printf(GREEN "[sudo] password for ghost: ********" RESET "\n");
    msleep(400);
    printf(YELLOW "What? Make it yourself." RESET "\n");
    msleep(300);

    prompt("ghost");
    printf("exit\n\n");
    msleep(300);
    printf(GRAY "[system] the ghost has left the terminal." RESET "\n");
    line();
    printf("彩蛋 " BOLD "ghost" RESET " —— 它只是路过，什么也没删。\n");
}

/* 2. 土豆化系统 -------------------------------------------------------- */
static void egg_potato(void) {
    printf("\n" YELLOW BOLD "[ POTATO.EXE ]" RESET "\n");
    printf("正在将系统转化为碳水化合物...\n  ");
    for (int i = 0; i < 20; i++) {
        printf("█");
        fflush(stdout);
        msleep(40);
    }
    printf(" 100%%\n\n");
    printf("  CPU:  马铃薯淀粉核心 × 4\n");
    printf("  内存: 约 2 颗土豆（其中 1 颗已发芽）\n");
    printf("  存储: 薯条卷，可用空间取决于切法\n");
    printf("  网络: 土豆电池供电，延迟 = 挖一颗土豆的时间\n");
    printf("  内核: Potato Kernel 3.14\n\n");
    printf(YELLOW "系统已成功土豆化。" RESET "\n");
    printf(DIM "（没有任何文件受伤害，除了你的期待。）" RESET "\n");
    line();
}

/* 3. 假内核崩溃 -------------------------------------------------------- */
static void egg_crash(void) {
    printf("\n" ESC "[41m" ESC "[97m" BOLD "  KERNEL  PANIC  " RESET "\n\n");
    printf("  a-shell has encountered an unexpected amount of whimsy.\n");
    printf("  Error code: 0xDEADBEEF (but not really)\n");
    printf("  Dumping fake memory... ");
    fflush(stdout);
    for (int i = 0; i < 48; i++) {
        printf("%02x", (unsigned)((i * 37 + 11) & 0xFF));
        if (i % 8 == 7) printf(" ");
        fflush(stdout);
        msleep(15);
    }
    printf("\n\n");
    msleep(600);
    printf(DIM "  just kidding. nothing is broken." RESET "\n");
    printf("  输入 " BOLD "candybag list" RESET " 看看其他彩蛋。\n");
    line();
}

/* 4. 终端贤者 ---------------------------------------------------------- */
static void egg_wisdom(void) {
    static const char *quotes[] = {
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
        "没有 bug，只有尚未被文档承认的特性。"
    };
    int n = (int)(sizeof(quotes) / sizeof(quotes[0]));
    printf("\n" CYAN "「%s」" RESET "\n", quotes[rand() % n]);
    printf(DIM "—— 终端贤者" RESET "\n");
    line();
}

/* 5. 藏起来的猫 -------------------------------------------------------- */
static void egg_cat(void) {
    printf("\n" MAGENTA);
    printf("        /\\_/\\   \n");
    printf("       ( o.o )  \n");
    printf("        > ^ <   \n");
    printf(RESET "\n");
    printf("   you found the cat.\n");
    printf("   it was here the whole time.\n");
    line();
}

/* 6. 彩蛋轮盘 ---------------------------------------------------------- */
static void egg_roulette(void) {
    static const char *outcomes[] = {
        GREEN "恭喜！你获得了一次免费的重启机会（但没人会去用）。" RESET,
        RED "不幸：你的文件正在生闷气，原因是文件名里有个空格。" RESET,
        YELLOW "命运：面包将在 3 秒后变凉，这与代码无关。" RESET,
        CYAN "启示：鱼不会说话，但它会记仇。" RESET,
        MAGENTA "魔术：你的帽子消失了。它一直都在，只是你换了视角。" RESET,
        BLUE "预言：月亮今天不上班，请自行发光。" RESET,
        DIM "[空]" RESET " 轮盘转到了空白——这就是生活。"
    };
    int n = (int)(sizeof(outcomes) / sizeof(outcomes[0]));
    int idx = rand() % n;

    printf("\n" DIM "彩蛋轮盘转动中" RESET);
    fflush(stdout);
    for (int i = 0; i < 12; i++) {
        printf(".");
        fflush(stdout);
        msleep(70 + (i * 13) % 90);
    }
    printf("\n\n" "  %s\n\n", outcomes[idx]);
    line();
}

/* 7. 字符雨 ------------------------------------------------------------ */
static void egg_matrix(void) {
    const char *pool = "01アイウエオカキクケコサシスセソタチツテト";
    int pool_n = (int)strlen(pool);
    printf(ESC "[2J" ESC "[H");
    for (int row = 0; row < 14; row++) {
        printf(GREEN);
        for (int col = 0; col < 56; col++) {
            if (rand() % 7 == 0) putchar(pool[rand() % pool_n]);
            else putchar(' ');
        }
        printf(RESET "\n");
        fflush(stdout);
        msleep(55);
    }
    printf("\n" DIM "（字符雨只是路过，你的文件一个都没被加密。）" RESET "\n");
    line();
}

/* 8. ba 提示 ----------------------------------------------------------- */
static void egg_badapple_hint(void) {
    printf("\n" YELLOW "Bad Apple 字符动画是一个独立命令，不在这个 .wasm 里。" RESET "\n");
    printf("原因：WASM 沙箱不能 fork/exec，跑不了 python3。\n\n");
    printf("请直接输入：\n\n");
    printf("  " BOLD "ba" RESET "          # 或 badapple\n\n");
    printf("如果提示找不到命令，重新运行一次 install.sh 即可。\n");
    line();
}


/* 9. 假入侵 ------------------------------------------------------------ */
static void egg_hack(void) {
    static const char *steps[] = {
        "[*] 扫描目标 192.168.%d.%d ...",
        "[+] 22/tcp 开放 (ssh)",
        "[+] 443/tcp 开放 (https)",
        "[!] 防火墙规则有点随缘，绕一下",
        "[*] 抓包中，已捕获 %d 个包",
        "[+] 哈希 0x%04x%04x 命中字典：hunter2",
        "[*] 提权中 ...",
        "[+] 已获得 root（并不是）",
        "[*] 正在把你的壁纸换成猫 ...",
        "[!] 检测到良心，进程已终止",
    };
    int n = (int)(sizeof(steps) / sizeof(steps[0]));
    printf(ESC "[2J" ESC "[H");
    printf(GREEN "root@a-shell" RESET ":" BLUE "~" RESET "# ./hack --target=phone\n\n");
    for (int i = 0; i < 16; i++) {
        const char *t = steps[rand() % n];
        if (strstr(t, "%04x")) {
            printf(GREEN); printf(t, rand() & 0xFFFF, rand() & 0xFFFF); printf(RESET "\n");
        } else if (strstr(t, "%d.%d")) {
            printf(GRAY); printf(t, rand() % 255, rand() % 255); printf(RESET "\n");
        } else if (strstr(t, "%d")) {
            printf(GRAY); printf(t, 1000 + rand() % 9000); printf(RESET "\n");
        } else {
            printf("%s%s\n", strstr(t, "[!]") ? YELLOW : GREEN, t);
            printf(RESET);
        }
        fflush(stdout);
        msleep(120 + rand() % 180);
    }
    printf("\n" ESC "[41m" ESC "[97m" BOLD "  ACCESS  GRANTED  " RESET "\n");
    msleep(700);
    printf(DIM "\n……开玩笑的。你的手机好好的，壁纸也还在。" RESET "\n");
    line();
}

/* 10. 火车过站 --------------------------------------------------------- */
static void egg_train(void) {
    static const char *art[4] = {
        "      __________      ",
        "  ___|  ________|___  ",
        " |___|_|        |___| ",
        "  (o)            (o)  "
    };
    int len = (int)strlen(art[0]);
    int width = 60;
    printf(ESC "[2J" ESC "[H");
    for (int x = width; x > -len; x -= 2) {
        printf(ESC "[H");
        for (int r = 0; r < 4; r++) {
            int pad = x > 0 ? x : 0;
            const char *body = x < 0 ? art[r] - x : art[r];
            for (int i = 0; i < pad; i++) putchar(' ');
            printf("%s" ESC "[K\n", body);
        }
        fflush(stdout);
        msleep(35);
    }
    printf(ESC "[H" ESC "[J");
    printf(DIM "（致敬 sl。这列火车不载人，也不耽误你上班。）" RESET "\n");
    line();
}

/* 11. 一杯咖啡 --------------------------------------------------------- */
static void egg_coffee(void) {
    static const char *steam[3][3] = {
        {"   ( (   ", "    ) )  ", "   ( (   "},
        {"   ) )   ", "  ( (    ", "   ) )   "},
        {"  ( (    ", "   ) )   ", "  ( (    "},
    };
    printf("\n");
    for (int f = 0; f < 6; f++) {
        if (f) printf(ESC "[4A");
        for (int i = 0; i < 3; i++)
            printf(YELLOW "%s" RESET "\n", steam[f % 3][i]);
        putchar('\n');
        fflush(stdout);
        msleep(260);
    }
    printf(GRAY "    ........\n");
    printf("    |      |]\n");
    printf("    \\      /\n");
    printf("     `----'\n" RESET);
    printf("\n你的咖啡好了。可惜它是画出来的。\n");
    line();
}

/* 12. 抛硬币 ----------------------------------------------------------- */
static void egg_coin(void) {
    static const char *frames[] = {"( - )", "( | )", "( O )", "( | )"};
    printf("\n  ");
    for (int i = 0; i < 14; i++) {
        printf("\r  " BOLD YELLOW "%s" RESET, frames[i % 4]);
        fflush(stdout);
        msleep(60 + i * 12);
    }
    int head = rand() & 1;
    printf("\r  " BOLD "%s —— %s" RESET "\n\n", head ? "正面" : "反面",
           head ? "今天适合先做最难的那件事。" : "今天适合先把桌面收拾了。");
    line();
}

/* 13. 掷骰子 ----------------------------------------------------------- */
static void egg_dice(void) {
    static const char *faces[6][5] = {
        {"+-----+", "|     |", "|  o  |", "|     |", "+-----+"},
        {"+-----+", "| o   |", "|     |", "|   o |", "+-----+"},
        {"+-----+", "| o   |", "|  o  |", "|   o |", "+-----+"},
        {"+-----+", "| o o |", "|     |", "| o o |", "+-----+"},
        {"+-----+", "| o o |", "|  o  |", "| o o |", "+-----+"},
        {"+-----+", "| o o |", "| o o |", "| o o |", "+-----+"},
    };
    printf("\n");
    for (int f = 0; f < 8; f++) {
        int v = rand() % 6;
        if (f) printf(ESC "[5A");
        for (int r = 0; r < 5; r++)
            printf("   " CYAN "%s" RESET "\n", faces[v][r]);
        fflush(stdout);
        msleep(70 + f * 25);
    }
    int v = rand() % 6;
    printf(ESC "[5A");
    for (int r = 0; r < 5; r++)
        printf("   " BOLD YELLOW "%s" RESET "\n", faces[v][r]);
    printf("\n   掷出 " BOLD "%d" RESET " 点。\n", v + 1);
    line();
}

/* 14. 假安装进度条 ----------------------------------------------------- */
static void egg_progress(void) {
    static const char *stages[] = {
        "解压宇宙基础包",
        "编译量子内核",
        "下载更多内存",
        "重写物理定律",
        "校准你的耐心",
    };
    int n = (int)(sizeof(stages) / sizeof(stages[0]));
    printf("\n");
    for (int s = 0; s < n; s++) {
        printf("  [%d/%d] %s\n  ", s + 1, n, stages[s]);
        for (int p = 0; p <= 20; p++) {
            printf("\r  ");
            for (int i = 0; i < 20; i++) putchar(i < p ? '#' : '.');
            printf(" %3d%%", p * 5);
            fflush(stdout);
            msleep(8 + rand() % 60);
        }
        printf("\n");
    }
    printf("\n" GREEN "安装完成。" RESET "\n");
    printf(DIM "（实际上什么也没安装，磁盘占用 0 字节。）" RESET "\n");
    line();
}

/* 15. 今日运势 --------------------------------------------------------- */
static void egg_luck(void) {
    static const char *mood[] = {
        "大吉", "中吉", "小吉", "平", "末吉", "凶（但没人在意）"
    };
    static const char *advice[] = {
        "今天写下的代码，明天会成为别人的谜题。",
        "适合备份，不适合 rm -rf。",
        "有人会在你身后看你屏幕，请把窗口调小。",
        "今日宜早睡，忌硬撑。",
        "会有一个 bug 自己消失，别问为什么。",
        "你的终端今天心情不错，可以多敲两条命令。",
        "别在深夜重构，你会恨早上的自己。",
        "今天适合把「以后再说」的事做掉一件。",
    };
    int mn = (int)(sizeof(mood) / sizeof(mood[0]));
    int an = (int)(sizeof(advice) / sizeof(advice[0]));
    /* 用「第几天」做种子：同一天反复问，答案稳定 */
    srand((unsigned)(time(NULL) / 86400));
    int m = rand() % mn;
    printf("\n  " BOLD "今日运势：%s" RESET "\n\n", mood[m]);
    printf("  %s\n\n", advice[rand() % an]);
    printf(DIM "  （种子来自今天的日期，明天会自动换一份。）" RESET "\n");
    line();
    srand((unsigned)time(NULL) ^ (unsigned)(size_t)&m);   /* 恢复随机性 */
}

/* 16. 关机特效 --------------------------------------------------------- */
static void egg_crt(void) {
    printf(ESC "[2J" ESC "[H");
    for (int rows = 12; rows > 0; rows /= 2) {
        printf(ESC "[H");
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < 56; c++) printf(GRAY "▒" RESET);
            putchar('\n');
        }
        fflush(stdout);
        msleep(180);
    }
    printf(ESC "[H" ESC "[2J");
    printf(DIM "  ▪\n" RESET);
    msleep(400);
    printf(ESC "[2J" ESC "[H");
    printf(GRAY "  signal lost." RESET "\n\n");
    printf("  别担心，屏幕没坏，你的手机也没关机。\n");
    line();
}

/* 17. 天气预报 --------------------------------------------------------- */
static void egg_weather(void) {
    static const char *sky[] = {
        "   \\ . /      ", "  - ( ) -     ", "   / ' \\      "
    };
    static const char *report[] = {
        "晴，气温 22°C，体感像周五下午。",
        "多云，局部地区会有 bug 落下。",
        "小雨，建议带伞，也建议带备份。",
        "大风，注意你的窗口别被吹跑。",
        "雾，能见度低，看不清前路很正常。",
    };
    static const char *city[] = {
        "终端市", "壳区", "光标县", "缓冲镇", "沙箱港"
    };
    int rn = (int)(sizeof(report) / sizeof(report[0]));
    int cn = (int)(sizeof(city) / sizeof(city[0]));

    printf("\n");
    for (int i = 0; i < 3; i++) printf(CYAN "%s" RESET "\n", sky[i]);
    printf("\n  " BOLD "%s" RESET " 今日天气\n", city[rand() % cn]);
    printf("  %s\n\n", report[rand() % rn]);
    printf(DIM "  数据来源：一台不太可靠的想象力。\n" RESET);
    line();
}


/* 18. 耶！撒彩带 ------------------------------------------------------- */
static void egg_yay(void) {
    enum { ROWS = 16, COLS = 52, N = 60 };
    static unsigned char cbuf[ROWS][COLS];
    static char gbuf[ROWS][COLS];
    static float fx[N], fy[N], vy[N];
    static int ci[N];
    static const char glyph[] = "*+oxv.";
    static const char *col[6] = {RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN};
    char out[COLS * 10 + 64];

    srand((unsigned)time(NULL));
    for (int i = 0; i < N; i++) {
        fx[i] = 1.0f + (float)(rand() % (COLS - 3));
        fy[i] = -(float)(rand() % 18);                  /* 从屏幕上方陆续落下 */
        vy[i] = 0.18f + (float)(rand() % 45) / 200.0f;  /* 0.18~0.40 行/帧：慢 */
        ci[i] = rand() % 6;
    }

    printf(ESC "[2J" ESC "[H" ESC "[?25l");
    printf(BOLD YELLOW "   \\o/    \\o/    \\o/     耶！！！" RESET "\n");
    printf(DIM "   ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" RESET "\n");

    for (int f = 0; f < 52; f++) {
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++) { cbuf[r][c] = 0; gbuf[r][c] = ' '; }

        for (int i = 0; i < N; i++) {
            fy[i] += vy[i];
            fx[i] += ((float)((rand() % 5) - 2)) * 0.12f;   /* 左右轻轻飘 */
            if (fx[i] < 0.0f) fx[i] = 0.0f;
            if (fx[i] > (float)(COLS - 1)) fx[i] = (float)(COLS - 1);
            if (fy[i] > (float)(ROWS - 1)) fy[i] = (float)(ROWS - 1);

            int r = (int)fy[i], c = (int)fx[i];
            if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                gbuf[r][c] = glyph[ci[i] % 6];
                cbuf[r][c] = (unsigned char)(ci[i] + 1);
            }
        }

        if (f) printf(ESC "[%dA", ROWS);   /* 回到彩带区域顶部重画 */
        for (int r = 0; r < ROWS; r++) {
            int k = 0, last = 0;
            for (int c = 0; c < COLS; c++) {
                int cc = cbuf[r][c];
                if (cc != last) {
                    const char *e = (cc == 0) ? (ESC "[0m") : col[cc - 1];
                    for (int q = 0; e[q]; q++) out[k++] = e[q];
                    last = cc;
                }
                out[k++] = gbuf[r][c];
            }
            if (last != 0) {
                const char *e = ESC "[0m";
                for (int q = 0; e[q]; q++) out[k++] = e[q];
            }
            out[k++] = '\n';
            out[k] = 0;
            fputs(out, stdout);
        }
        fflush(stdout);
        msleep(105);
    }
    printf("\n" BOLD MAGENTA "  耶！彩带飘完了，地上有点乱。" RESET "\n");
    printf(DIM "  （虚拟彩带，不用扫。）" RESET "\n");
    printf(ESC "[?25h");
    line();
}

static void show_list(void) {
    printf("\n" BOLD "candybag" RESET " —— 一个装满彩蛋的命令行口袋\n\n");
    printf("  ghost      幽灵终端：假装有人路过\n");
    printf("  potato     把系统变成一颗土豆\n");
    printf("  crash      假内核崩溃（别担心）\n");
    printf("  wisdom     终端贤者随机语录\n");
    printf("  secret     藏着一只猫\n");
    printf("  roulette   彩蛋轮盘\n");
    printf("  matrix     终端字符雨\n");
    printf("  hack       假入侵滚屏（最后会坦白）\n");
    printf("  train      一列火车横穿终端\n");
    printf("  coffee     画一杯会冒热气的咖啡\n");
    printf("  coin       抛硬币\n");
    printf("  dice       掷骰子\n");
    printf("  progress   假安装进度条\n");
    printf("  luck       今日运势（按日期固定）\n");
    printf("  crt        关机特效\n");
    printf("  weather    终端市天气预报\n");
    printf("  yay        撒彩带（耶！）\n");
    printf("  random     随机触发一个彩蛋\n");
    printf("  list       显示这个菜单\n");
    printf("  help       用法说明\n\n");
    printf("  " DIM "独立命令：" RESET " ba / badapple   Bad Apple 字符动画\n\n");
    line();
}

static void show_help(void) {
    printf("\n用法：candybag <子命令>\n\n");
    printf("  ghost | potato | crash | wisdom | secret | roulette | matrix\n");
    printf("  hack | train | coffee | coin | dice | progress | luck | crt | weather | yay\n");
    printf("  random   随机触发一个彩蛋\n");
    printf("  list     列出全部彩蛋\n");
    printf("  help     显示这段帮助\n\n");
    printf("不带参数 = 随机来一个。\n");
    printf("想玩 Bad Apple 字符动画？输入：" BOLD "ba" RESET "\n");
    line();
}

static int dispatch(const char *name) {
    if (!strcmp(name, "ghost"))    { egg_ghost();    return 1; }
    if (!strcmp(name, "potato"))   { egg_potato();   return 1; }
    if (!strcmp(name, "crash"))    { egg_crash();    return 1; }
    if (!strcmp(name, "wisdom"))   { egg_wisdom();   return 1; }
    if (!strcmp(name, "secret") || !strcmp(name, "cat")) { egg_cat(); return 1; }
    if (!strcmp(name, "roulette")) { egg_roulette(); return 1; }
    if (!strcmp(name, "matrix"))   { egg_matrix();   return 1; }
    if (!strcmp(name, "hack"))     { egg_hack();     return 1; }
    if (!strcmp(name, "train") || !strcmp(name, "sl")) { egg_train(); return 1; }
    if (!strcmp(name, "coffee"))   { egg_coffee();   return 1; }
    if (!strcmp(name, "coin"))     { egg_coin();     return 1; }
    if (!strcmp(name, "dice"))     { egg_dice();     return 1; }
    if (!strcmp(name, "progress")) { egg_progress(); return 1; }
    if (!strcmp(name, "luck"))     { egg_luck();     return 1; }
    if (!strcmp(name, "crt"))      { egg_crt();      return 1; }
    if (!strcmp(name, "weather"))  { egg_weather();  return 1; }
    if (!strcmp(name, "yay") || !strcmp(name, "yeah") || !strcmp(name, "confetti")) {
        egg_yay(); return 1;
    }
    if (!strcmp(name, "maze")) {
        printf("\n迷宫是交互式的,在 WASM 里跑不了,请直接输入:\n\n  " BOLD "maze" RESET "\n\n");
        line();
        return 1;
    }
    if (!strcmp(name, "ba") || !strcmp(name, "badapple")) {
        egg_badapple_hint(); return 1;
    }
    if (!strcmp(name, "list"))     { show_list();    return 1; }
    if (!strcmp(name, "help") || !strcmp(name, "-h") || !strcmp(name, "--help")) {
        show_help(); return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    static const char *eggs[] = {
        "ghost", "potato", "crash", "wisdom", "secret", "roulette", "matrix",
        "hack", "train", "coffee", "coin", "dice", "progress", "luck", "crt",
        "weather", "yay"
    };
    int egg_n = (int)(sizeof(eggs) / sizeof(eggs[0]));

    srand((unsigned)time(NULL) ^ (unsigned)(size_t)&argc);

    if (argc < 2) {
        /* 不带参数：随机来一个，末尾提示怎么继续玩 */
        const char *pick = eggs[rand() % egg_n];
        dispatch(pick);
        printf(DIM "（输入 candybag list 查看全部彩蛋）" RESET "\n");
        return 0;
    }

    if (dispatch(argv[1])) return 0;

    if (!strcmp(argv[1], "random")) {
        const char *pick = eggs[rand() % egg_n];
        printf(DIM "随机彩蛋：%s" RESET "\n", pick);
        dispatch(pick);
        return 0;
    }

    printf("candybag: 不认识的子命令 '%s'\n", argv[1]);
    printf("试试 " BOLD "candybag list" RESET "\n");
    return 1;
}
