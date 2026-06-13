#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <sys/utsname.h>

// IF YOUR COMMANDS ARE LONGER THAN THIS, YOU'RE DOING IT WRONG.
#define MAX_LINE 4096
#define LOGO_LINES 7
#define INFO_LINES 12
#define EMOJI_COUNT 8

// popen() wrapper. Returns first line or "" if shit hits the fan.
static char *run_cmd(const char *fmt, ...) {
    char cmd[4096];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(cmd, sizeof(cmd), fmt, ap);
    va_end(ap);
    FILE *fp = popen(cmd, "r");
    if (!fp) return strdup("");
    char *buf = malloc(MAX_LINE);
    if (!buf) { pclose(fp); return strdup(""); }
    if (!fgets(buf, MAX_LINE, fp)) buf[0] = '\0';
    pclose(fp);
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        buf[--len] = '\0';
    return buf;
}

// Strips ANSI garbage, counts real characters. Like a diet for strings.
static int visible_len(const char *s) {
    int len = 0;
    while (*s) {
        if (*s == '\x1b' && *(s + 1) == '[') {
            s += 2;
            while (*s && !((*s >= 'A' && *s <= 'Z') || (*s >= 'a' && *s <= 'z')))
                s++;
            if (*s) s++;
        } else {
            if ((*s & 0xC0) != 0x80) len++;
            s++;
        }
    }
    return len;
}

// basename() without the licensing drama.
static char *my_basename(const char *path) {
    const char *p = strrchr(path, '/');
    return strdup(p ? p + 1 : path);
}

// The whole shebang. You wanted a fetch script? Here's your damn fetch script.
int main(void) {
    // 7 lines of ASCII art that someone actually spent time on.
    // Meanwhile, you're still using neofetch like a pleb.
    const char *logo[LOGO_LINES] = {
        " \x1b[47m                \x1b[0m  \x1b[1m",
        " \x1b[47m  \x1b[0m            \x1b[0;37m\x1b[47m .\x1b[0m",
        " \x1b[47m  \x1b[0m  \x1b[47m  \x1b[0m        \x1b[47m  \x1b[0m  \x1b[1m",
        " \x1b[47m  \x1b[0m  \x1b[47m  \x1b[0m        \x1b[47m  \x1b[0m  \x1b[1m",
        " \x1b[47m  \x1b[0m            \x1b[47m  \x1b[0m  \x1b[1m",
        " \x1b[47m  \x1b[0m            \x1b[0;37m\x1b[47m .\x1b[0m",
        " \x1b[47m                \x1b[0m  ",
    };

    // Nerd Font icons. If they show as boxes, skill issue.
    const char *emojis[EMOJI_COUNT] = {
        "󰀄", "󰅟", "󰎆", "󰒱", "󰁆", "󰈸", "󰋼", "󰙯"
    };
    int bg_colors[EMOJI_COUNT] = {41, 42, 43, 44, 45, 46, 100, 102};

    // Gathering your system's tea. Spill it.
    const char *user = getenv("USER");
    if (!user) user = "termux";

    char *host = run_cmd("uname -n 2>/dev/null");
    if (!*host) { free(host); host = strdup("localhost"); }

    char *os = run_cmd("uname -o");

    const char *termux_ver = getenv("TERMUX_VERSION");
    if (!termux_ver) termux_ver = "unknown";

    char *android_ver = run_cmd("getprop ro.build.version.release 2>/dev/null");
    if (!*android_ver) { free(android_ver); android_ver = strdup("unknown"); }

    struct utsname uts;
    uname(&uts);
    char *kernel = strdup(uts.release);

    char *device = run_cmd("getprop ro.product.model 2>/dev/null");
    if (!*device) { free(device); device = strdup("Unknown device"); }

    char *uptime_str = run_cmd("uptime -s 2>/dev/null");

    char *packages = run_cmd("dpkg-query -f '${Package}\\n' -W 2>/dev/null | wc -l");

    const char *sh_path = getenv("SHELL");
    char *shell = sh_path ? my_basename(sh_path) : strdup("");

    char *cpu = run_cmd("sed -n 's/^Hardware[[:space:]]*: //p' /proc/cpuinfo | head -1");
    if (!*cpu) { free(cpu); cpu = run_cmd("sed -n 's/^Processor[[:space:]]*: //p' /proc/cpuinfo | head -1"); }
    if (!*cpu) { free(cpu); cpu = strdup("Unknown ARM"); }

    char *mem = run_cmd("free -m | awk '/^Mem:/ {print $3 \"MiB / \" $2 \"MiB\"}'");

    char *machine = strdup(uts.machine);

    // Format info. Colors. Icons. The works.
    char info[INFO_LINES][MAX_LINE];
    snprintf(info[0], MAX_LINE, "\x1b[0m\x1b[36m󰣇 %s\x1b[0m@\x1b[32m%s\x1b[0m", user, host);
    snprintf(info[1], MAX_LINE, "\x1b[0m\x1b[33m󰌋 OS:\x1b[0m %s", os);
    snprintf(info[2], MAX_LINE, "\x1b[0m\x1b[33m󰏗 Termux Version:\x1b[0m %s", termux_ver);
    snprintf(info[3], MAX_LINE, "\x1b[0m\x1b[33m󱖐 Android:\x1b[0m %s", android_ver);
    snprintf(info[4], MAX_LINE, "\x1b[0m\x1b[33m󰌆 Kernel:\x1b[0m %s", kernel);
    snprintf(info[5], MAX_LINE, "\x1b[0m\x1b[33m󰄛 Device:\x1b[0m %s", device);
    snprintf(info[6], MAX_LINE, "\x1b[0m\x1b[33m󰅐 Uptime:\x1b[0m %s", uptime_str);
    snprintf(info[7], MAX_LINE, "\x1b[0m\x1b[33m󰏗 Packages:\x1b[0m %s", packages);
    snprintf(info[8], MAX_LINE, "\x1b[0m\x1b[33m󰞓 CPU:\x1b[0m %s", cpu);
    snprintf(info[9], MAX_LINE, "\x1b[0m\x1b[33m󰍛 Memory:\x1b[0m %s", mem);
    snprintf(info[10], MAX_LINE, "\x1b[0m\x1b[33m󰆍 Shell:\x1b[0m %s", shell);
    snprintf(info[11], MAX_LINE, "\x1b[0m\x1b[33m󰢻 Aarch:\x1b[0m %s", machine);

    // Figure out how wide the logo is so things don't look like trash.
    int max_len = 0;
    for (int i = 0; i < LOGO_LINES; i++) {
        int len = visible_len(logo[i]);
        if (len > max_len) max_len = len;
    }
    int col_width = max_len + 2;

    // Fancy header. Because first impressions matter or whatever.
    printf("\x1b[1;34m╭──────────────────────────────────────────╮\x1b[0m\n");
    printf("\x1b[1;34m│              \x1b[1;37mTERMUXFETCH\x1b[1;34m                 │\x1b[0m\n");
    printf("\x1b[1;34m╰──────────────────────────────────────────╯\x1b[0m\n\n");

    // Logo on the left, info on the right. Like a poorly balanced meal.
    for (int i = 0; i < LOGO_LINES; i++) {
        printf("%s", logo[i]);
        int cur_len = visible_len(logo[i]);
        int spaces = col_width - cur_len;
        printf("%*s", spaces, "");
        if (i < INFO_LINES)
            printf("%s\n", info[i]);
        else
            printf("\n");
    }

    // Extra info that couldn't fit next to the logo. The overflow.
    for (int i = LOGO_LINES; i < INFO_LINES; i++)
        printf("%*s%s\n", col_width, "", info[i]);

    // Rainbow emoji bar. Useless but pretty.
    printf("\n");
    printf("%*s", col_width, "");
    for (int i = 0; i < EMOJI_COUNT; i++) {
        if (i > 0) printf(" ");
        printf("\x1b[%d;37m %s \x1b[0m", bg_colors[i], emojis[i]);
    }
    printf("\n");

    // Memory cleanup. Be a responsible adult for once.
    free(host); free(os); free(android_ver); free(kernel);
    free(device); free(uptime_str); free(packages);
    free(shell); free(cpu); free(mem); free(machine);
    return 0;
}
