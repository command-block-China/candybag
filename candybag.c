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

static void show_list(void) {
    printf("\n" BOLD "candybag" RESET " —— 一个装满彩蛋的命令行口袋\n\n");
    printf("  ghost      幽灵终端：假装有人路过\n");
    printf("  potato     把系统变成一颗土豆\n");
    printf("  crash      假内核崩溃（别担心）\n");
    printf("  wisdom     终端贤者随机语录\n");
    printf("  secret     藏着一只猫\n");
    printf("  roulette   彩蛋轮盘\n");
    printf("  matrix     终端字符雨\n");
    printf("  random     随机触发一个彩蛋\n");
    printf("  list       显示这个菜单\n");
    printf("  help       用法说明\n\n");
    printf("  " DIM "独立命令：" RESET " ba / badapple   Bad Apple 字符动画\n\n");
    line();
}

static void show_help(void) {
    printf("\n用法：candybag <子命令>\n\n");
    printf("  ghost | potato | crash | wisdom | secret | roulette | matrix\n");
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
        "ghost", "potato", "crash", "wisdom", "secret", "roulette", "matrix"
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
