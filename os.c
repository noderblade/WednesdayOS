/* WednesdayOS. All desktop state, commands, sound synthesis, programs and
   the choreography live in this freestanding WebAssembly module. */
typedef unsigned int u32;
typedef __SIZE_TYPE__ usize;
#define API(n) __attribute__((export_name(#n)))
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define FLAG(i) (1u << (i))

void *memcpy(void *d, const void *s, usize n) {
    for (usize i = 0; i < n; ++i)
        ((char *)d)[i] = ((const char *)s)[i];
    return d;
}
void *memset(void *d, int b, usize n) {
    for (usize i = 0; i < n; ++i)
        ((char *)d)[i] = (char)b;
    return d;
}
/* Synchronous DOM and device bindings in host.js */
__attribute__((import_module("env"))) extern void shell(int id, int type, int flags, int x, int y, int w,
                                                        int h, int z);
__attribute__((import_module("env"))) extern void paint(int id, const char *html);
__attribute__((import_module("env"))) extern void status(int id, const char *s);
__attribute__((import_module("env"))) extern int device(int what, int a, int b, int c);
__attribute__((import_module("env"))) extern void cue(int op, int a, int b, int c, int d);
__attribute__((import_module("env"))) extern void stamp(int id, int red, int x, int y, int w, int h);
__attribute__((import_module("env"))) extern void sample(int count, const short *buffer);

enum {
    NET = 1,
    INFO,
    CLUB,
    HOP,
    AMP,
    SURF,
    BIN,
    LILY,
    DUDE,
    PC,
    CARDS,
    PAD,
    PREF,
    ABOUT,
    CLOCK,
    ART,
    POWER,
    HELP,
    EXTRA,
    POP = 44,
    WIN_MAX = POP + 32
};
enum {
    A_OPEN = 1,
    A_CLOSE,
    A_MIN,
    A_MAX,
    A_TASK,
    A_START,
    A_MENU,
    A_ICON,
    A_DESK,
    A_DEMO,
    A_RESET,
    A_VOLUME,
    A_BG,
    A_AUDIO,
    A_STOP,
    A_RESTORE,
    A_TRASH,
    A_EMPTY,
    A_NOTE,
    A_WEB,
    A_CHAT,
    A_GAME,
    A_CARD,
    A_NEW,
    A_TOOL,
    A_COLOR,
    A_FULLSCREEN,
    A_FROG,
    A_POWER,
    A_SELECT,
    A_RUN,
    A_FOLDER,
    A_MUTE,
    A_SOUNDS,
    A_SIZE,
    A_PAUSE,
    A_CLONE,
    A_SET,
    A_TIME,
    A_SORT,
    A_ARRANGE,
    A_HINT,
    A_CLOCK,
    A_MIX,
    A_CASCADE
};
enum {
    D_PLAY = 1,
    D_STOP,
    D_VOLUME,
    D_BG,
    D_TRASH,
    D_SAVE,
    D_TEXT,
    D_FULLSCREEN,
    D_CLOSE_MENU,
    D_PREF,
    D_INPUT,
    D_PICK,
    D_POWER,
    D_TOOL,
    D_CLOCK,
    D_SELECT,
    D_SONG,
    D_REDRAW,
    D_TIP,
    D_SORT,
    D_NARROW,
    D_FOCUS,
    D_LIVE
};
enum { P_MENU = -1, P_BIOS = -2, P_CAPTION = -3 };
enum {
    M_START = 1,
    M_FILE,
    M_EDIT,
    M_VIEW,
    M_HELP,
    M_DESK,
    M_ICON,
    M_SOUND,
    M_PROGS,
    M_RECENT,
    M_NEW,
    M_SETTINGS,
    M_GAMES,
    M_CLOCK,
    M_WINDOW
};
static const char *names[] = {
    "Desktop",       "Network Swamps",  "InFrog",        "Frog Club Online", "World of Frogs",
    "Pondamp 2004",  "Froggy Explorer", "Recycle Bin",   "My Lily Pad",      "My Dudes",
    "My Computer",   "Solitaire",       "wednesday.txt", "Control Panel",    "About WednesdayOS",
    "Date and Time", "Pond Paint",      "Shut Down",     "WednesdayOS Help"};
API(name) const char *name(int i) {
    return i >= 0 && i < EXTRA ? names[i] : names[DUDE];
}
typedef struct {
    int type, mini, max, x, y, w, h, z, red, alone;
} Window;
static Window win[WIN_MAX];
static int sw, sh, topZ = 1, current = -1, volume = 62, muted, fx = 1, wallpaper, trashed, selected, mode,
                   audioAt = -1, priorVolume = 62;
static u32 random_state;
static u32 random_u32(void) {
    random_state ^= random_state << 13;
    random_state ^= random_state >> 17;
    random_state ^= random_state << 5;
    return random_state;
}
static int max(int a, int b) {
    return a > b ? a : b;
}
static int min(int a, int b) {
    return a < b ? a : b;
}
static int limit(int a, int l, int h) {
    return max(l, min(a, h));
}
static int len(const char *s) {
    int i = 0;
    while (s[i])
        ++i;
    return i;
}
static char output[49152], inbox[2048];
static int length;
API(input) char *input(void) {
    return inbox;
}
static void ch(char c) {
    if (length < (int)sizeof output - 1)
        output[length++] = c;
}
static void add(const char *s) {
    while (*s)
        ch(*s++);
}
static void number(int n) {
    if (n < 0) {
        ch('-');
        n = -n;
    }
    if (n > 9)
        number(n / 10);
    ch('0' + n % 10);
}
static void fmt(const char *format, ...) {
    __builtin_va_list args;
    __builtin_va_start(args, format);
    while (*format) {
        if (*format != '%') {
            ch(*format++);
            continue;
        }
        ++format;
        if (*format == 's')
            add(__builtin_va_arg(args, const char *));
        else if (*format == 'd')
            number(__builtin_va_arg(args, int));
        else if (*format == 'c')
            ch(__builtin_va_arg(args, int));
        else
            ch(*format);
        ++format;
    }
    __builtin_va_end(args);
}
static void escape(const char *s) {
    for (; *s; s++)
        switch (*s) {
        case '<':
            add("&lt;");
            break;
        case '>':
            add("&gt;");
            break;
        case '&':
            add("&amp;");
            break;
        case '"':
            add("&quot;");
            break;
        default:
            ch(*s);
        }
}
static const char *finish(void) {
    output[length] = 0;
    length = 0;
    return output;
}
static void display(int id) {
    paint(id, finish());
}
static void icon(int i) {
    fmt("<i data-icon='%d'></i>", i);
}
static void cmd(int c, int v) {
    fmt(" data-c='%d' data-v='%d'", c, v);
}
static void btn(int c, int v, const char *s) {
    add("<button");
    cmd(c, v);
    fmt(">%s</button>", s);
}
static void shortcut(int id) {
    add("<button class='shortcut'");
    cmd(A_OPEN, id);
    add(">");
    icon(id);
    add("<span>");
    add(name(id));
    add("</span></button>");
}
static void separator(void) {
    add("<hr>");
}
static void item(int ico, int c, int v, const char *title, const char *key) {
    add("<button class='item'");
    cmd(c, v);
    add(">");
    if (ico)
        icon(ico);
    fmt("<span>%s</span>", title);
    if (key)
        fmt("<small>%s</small>", key);
    add("</button>");
}
static void open_item(int id) {
    item(id, A_OPEN, id, name(id), 0);
}
static short wave[24000];
/* Simple additive synthesis with a smooth attack, decay and pitch glide. */
static float tone(float phase) {
    float x = phase - (int)phase;
    return (x < .5f ? 1.f : -1.f) * 16.f * (x < .5f ? x : .5f - x) * (x < .5f ? .5f - x : x - 1.f);
}
static void sound(int kind) {
    if (muted || !fx || mode)
        return;
    const int patches[][5] = {{1350, 780, 58, 0, 0},     {659, 659, 320, 988, 1318},
                              {494, 494, 300, 330, 247}, {1320, 1320, 175, 988, 0},
                              {165, 70, 275, 250, 0},    {880, 1180, 120, 0, 0},
                              {165, 165, 475, 196, 131}, {784, 784, 420, 988, 1175}};
    const int *p = patches[kind & 7];
    int n = p[2] * 48;
    float phase = 0;
    for (int i = 0; i < n; i++) {
        float f = i / (float)n;
        phase += (p[0] + (p[1] - p[0]) * f) / 48000.f;
        float a = tone(phase) * .6f;
        if (p[3] && f > .23f)
            a += tone((i - n * .23f) * p[3] / 48000.f) * .4f;
        if (p[4] && f > .45f)
            a += tone((i - n * .45f) * p[4] / 48000.f) * .33f;
        wave[i] = (short)(a * 13500.f * (i < 90 ? i / 90.f : 1.f) * (1.f - f) * (1.f - f));
    }
    sample(n, wave);
}
static void sync(int i) {
    Window *w = win + i;
    shell(i, w->type,
          (w->mini ? 1 : 0) | (w->max ? 2 : 0) | (i == current ? 4 : 0) | (w->red ? 8 : 0) |
              (w->alone ? 16 : 0),
          w->max ? 0 : w->x, w->max ? 0 : w->y, w->max ? sw : w->w, w->max ? sh : w->h, w->z);
}
static void foreground(int i) {
    int prev = current;
    if (i > 0 && win[i].type) {
        win[i].mini = 0;
        win[i].z = ++topZ;
        current = i;
    } else
        current = -1;
    if (prev > 0 && prev != current)
        sync(prev);
    if (current > 0)
        sync(current);
}
static void next_win(void) {
    int id = -1;
    for (int i = 1; i < WIN_MAX; ++i)
        if (win[i].type && !win[i].mini && (id < 0 || win[id].z > win[i].z))
            id = i;
    foreground(id);
}
static void close_win(int i) {
    if (i <= 0 || i >= WIN_MAX || !win[i].type)
        return;
    win[i] = (Window){0};
    sync(i);
    if (current == i) {
        current = -1;
        next_win();
    }
}
static void minimize(int i) {
    win[i].mini = 1;
    sync(i);
    if (i == current)
        next_win();
}
static void fit(Window *w) {
    w->w = min(w->w, sw);
    w->h = min(w->h, sh);
    w->x = limit(w->x, 0, sw - w->w);
    w->y = limit(w->y, 0, sh - w->h);
}
API(resize) void resize(int width, int height) {
    sw = width;
    sh = height;
    for (int i = 1; i < WIN_MAX; ++i)
        if (win[i].type) {
            fit(win + i);
            sync(i);
        }
}
API(drag) void drag(int id, int x, int y, int width, int height) {
    if (id <= 0 || id >= WIN_MAX)
        return;
    Window *w = &win[id];
    if (!w->type || w->max)
        return;
    w->x = limit(x, 0, max(0, sw - 200));
    w->y = limit(y, 0, max(0, sh - 140));
    w->w = min(sw - w->x, max(width, w->type == DUDE ? 235 : 274));
    w->h = min(sh - w->y, max(height, w->type == DUDE ? 175 : 184));
    fit(w);
    sync(id);
}
API(focus) void focus(int i) {
    if (i > 0 && i < WIN_MAX && win[i].type && current != i)
        foreground(i);
}
API(active) int active(void) {
    return current;
}
API(running) int running(void) {
    return mode;
}
static void app(int id);
static void open_app(int a, int variant) {
    if (a < 1 || a >= EXTRA)
        return;
    int i = a;
    if (a == DUDE && variant > 0) {
        for (i = EXTRA; i < POP && win[i].type; i++)
            ;
        if (i == POP) {
            i = EXTRA;
            close_win(i);
        }
    }
    if (!win[i].type) {
        static const int sizes[][2] = {{0, 0},     {458, 330}, {466, 352}, {476, 392}, {443, 480},
                                       {426, 370}, {568, 434}, {447, 322}, {463, 334}, {357, 310},
                                       {500, 390}, {610, 513}, {491, 348}, {441, 379}, {448, 327},
                                       {419, 368}, {540, 437}, {382, 215}, {487, 404}};
        int w = sizes[a][0], h = sizes[a][1];
        int x = (sw - w) / 2 + (sw > 780 ? 38 : 0), y = (sh - h) / 2 - 12;
        if (i >= EXTRA) {
            int k = i - EXTRA + 1;
            x = (x + 36 * k) % max(1, sw - w);
            y = (y + 36 * k) % max(1, sh - h);
        } else if (current > 0 && a != POWER) {
            x += ((topZ % 4) - 1) * 19;
            y += ((topZ % 4) - 1) * 19;
        }
        win[i] = (Window){.type = a, .x = x, .y = y, .w = w, .h = h, .red = variant == 2};
        fit(&win[i]);
        foreground(i);
        app(i);
    } else
        foreground(i);
    if (a == PAD || a == CLUB)
        device(D_FOCUS, a, 0, 0);
}
static void select_icon(int a) {
    selected = a;
    device(D_SELECT, a, 0, 0);
}
static void render_if(int i) {
    if (win[i].type)
        app(i);
}
#include "apps.h"
#include "show.h"

static void menu(int id, int m) {
    int a = win[id].type;
    switch (m) {
    case M_START:
        add("<div class='startbrand'>Wednesday<span>OS</span></div><div class='startitems'>");
        item(9, A_MENU, M_PROGS, "Programs", "▶");
        item(11, A_MENU, M_GAMES, "Games", "▶");
        open_item(LILY);
        open_item(PREF);
        open_item(HELP);
        separator();
        item(20, A_DEMO, 0, "Play demo", "F9");
        open_item(ABOUT);
        separator();
        item(17, A_OPEN, POWER, "Shut Down…", 0);
        add("</div>");
        break;
    case M_PROGS:
    case M_GAMES:
        item(0, A_MENU, M_START, "◀  Start", 0);
        separator();
        if (m == M_GAMES) {
            open_item(HOP);
            open_item(CARDS);
        } else {
            int list[] = {DUDE, PAD, ART, AMP, SURF, CLUB, INFO, NET, PC, BIN};
            for (int i = 0; i < COUNT(list); ++i)
                open_item(list[i]);
        }
        break;
    case M_FILE:
        if (a == DUDE) {
            item(9, A_CLONE, 0, "New Dude", "Ctrl+N");
            item(20, A_FROG, 0, "Play chorus", 0);
            item(0, A_DEMO, 0, "Play full demo", "F9");
        } else if (a == PAD) {
            item(12, A_NOTE, 0, "Save", "Ctrl+S");
            item(0, A_NOTE, 1, "Download .txt", 0);
        } else if (a == ART) {
            item(0, A_TOOL, 3, "Save as PNG", 0);
            item(0, A_TOOL, 2, "Clear drawing", 0);
        } else if (a == AMP) {
            item(20, A_AUDIO, lastTrack, "Play", 0);
            item(0, A_STOP, 0, "Stop", 0);
        } else if (a == CARDS || a == HOP) {
            item(0, A_NEW, a, "New game", "F2");
        } else if (a == BIN) {
            item(0, A_RESTORE, 0, "Restore all", 0);
            item(0, A_EMPTY, 0, "Empty Recycle Bin", 0);
        } else
            open_item(PC);
        separator();
        item(0, A_CLOSE, 0, "Close", "Alt+F4");
        break;
    case M_EDIT:
        if (a == PAD) {
            const char *tools[] = {"Undo", "Cut", "Copy", "Paste", "Select all"};
            for (int i = 0; i < 5; i++)
                item(0, A_NOTE, i + 2, tools[i], 0);
        } else if (a == ART)
            item(0, A_TOOL, 1, "Undo", "Ctrl+Z");
        else if (a == CARDS)
            item(0, A_CARD, -1, "Undo move", "Ctrl+Z");
        else if (a == DUDE) {
            item(9, A_CLONE, 0, "Duplicate", 0);
            item(0, A_SET, !win[id].red, "Switch color", 0);
        } else {
            open_item(PREF);
            open_item(PAD);
        }
        break;
    case M_VIEW:
    case M_WINDOW:
        if (a == DUDE) {
            item(0, A_SET, 0, win[id].red ? "Blue dude" : "✓ Blue dude", 0);
            item(0, A_SET, 1, win[id].red ? "✓ Red dude" : "Red dude", 0);
            separator();
        }
        item(0, A_MIN, 0, "Minimize", 0);
        item(0, A_MAX, 0, win[id].max ? "Restore" : "Maximize", 0);
        item(0, A_CASCADE, 0, "Cascade windows", 0);
        item(0, A_DESK, 0, "Show desktop", 0);
        break;
    case M_HELP:
        open_item(HELP);
        separator();
        open_item(ABOUT);
        break;
    case M_ICON:
        item(selected, A_OPEN, selected, "Open", "Enter");
        if (selected != BIN)
            item(7, A_TRASH, selected, "Delete shortcut", "Del");
        else
            item(0, A_EMPTY, 0, "Empty Recycle Bin", 0);
        separator();
        open_item(PREF);
        break;
    case M_DESK:
        item(0, A_ARRANGE, 0, "Arrange icons", 0);
        item(0, A_SORT, 0, "Sort by name", 0);
        item(0, A_CASCADE, 0, "Cascade windows", 0);
        item(0, A_DESK, 0, "Show desktop", 0);
        separator();
        item(9, A_CLONE, 0, "New Dude", 0);
        item(20, A_DEMO, 0, "Play demo", "F9");
        separator();
        item(0, A_FULLSCREEN, 0, "Full screen", 0);
        item(13, A_OPEN, PREF, "Properties", 0);
        break;
    case M_SOUND:
        fmt("<div class='soundpanel'><b>Volume</b><div><input aria-label='Volume' data-volume type='range' "
            "min='0' max='100' value='%d'><output>%d</output></div>",
            muted ? 0 : volume, muted ? 0 : volume);
        btn(A_MUTE, 0, muted ? "Unmute" : "Mute");
        btn(A_OPEN, AMP, "Pondamp");
        add("</div>");
        break;
    }
    display(P_MENU);
}
static void save_prefs(void) {
    device(D_PREF, volume, wallpaper, (fx ? 1 : 0) | (muted ? 2 : 0) | (showtime ? 4 : 0));
    device(D_VOLUME, muted ? 0 : volume, 0, 0);
}
static void shortcuts(void) {
    device(D_TRASH, trashed, 0, 0);
    select_icon(0);
    render_if(BIN);
}
static void play(int v) {
    if (live)
        stop_live(1);
    if (v < 0 || v >= COUNT(tracks))
        return;
    audioAt = lastTrack = v;
    device(D_PLAY, tracks[v][0], tracks[v][1], 0);
    render_if(AMP);
}
API(ended) void ended(void) {
    audioAt = -1;
    if (!mode)
        render_if(AMP);
}
API(action) void action(int id, int c, int v) {
    if (id < 0 || id >= WIN_MAX)
        id = 0;
    Window *w = win + id;
    if (c != A_MENU && c != A_VOLUME)
        device(D_CLOSE_MENU, 0, 0, 0);
    if (c == A_RESET) {
        if (live)
            stop_live(1);
        exit_demo();
        return;
    }
    if (mode)
        return;
    switch (c) {
    case A_OPEN:
        if (selected)
            select_icon(0);
        if (v == PC)
            folder = 0;
        open_app(v, 0);
        if (v == PC)
            app(PC);
        if (v == DUDE)
            sound(4);
        else
            sound(0);
        break;
    case A_CLOSE:
        close_win(id);
        sound(0);
        break;
    case A_MIN:
        if (id)
            minimize(id);
        break;
    case A_MAX:
        if (id) {
            w->max = !w->max;
            foreground(id);
        }
        break;
    case A_TASK:
        if (id) {
            if (id == current && !w->mini)
                minimize(id);
            else
                foreground(id);
        }
        break;
    case A_MENU:
        menu(id, v);
        break;
    case A_SELECT:
        select_icon(v);
        break;
    case A_DESK: {
        int hide = current > 0;
        for (int i = 1; i < WIN_MAX; ++i)
            if (win[i].type) {
                win[i].mini = hide;
                sync(i);
            }
        next_win();
        break;
    }
    case A_FROG:
        if (live) {
            if (w->type == DUDE) {
                w->red = !w->red;
                sync(id);
                sound(4);
            }
        } else
            start_live(6480);
        break;
    case A_ICON:
        select_icon(0);
        if (!live)
            start_live(9067);
        else {
            open_app(DUDE, 1);
            sound(4);
        }
        break;
    case A_DEMO:
        start_sequence(DEMO);
        break;
    case A_VOLUME:
        volume = limit(v, 0, 100);
        muted = !volume;
        if (volume)
            priorVolume = volume;
        save_prefs();
        break;
    case A_MUTE:
        muted = !muted;
        if (!volume)
            volume = priorVolume;
        save_prefs();
        render_if(PREF);
        break;
    case A_SOUNDS:
        fx = !fx;
        save_prefs();
        sound(1);
        render_if(PREF);
        break;
    case A_BG:
        wallpaper = limit(v, 0, 3);
        device(D_BG, wallpaper, 0, 0);
        save_prefs();
        render_if(PREF);
        break;
    case A_FULLSCREEN:
        device(D_FULLSCREEN, 0, 0, 0);
        break;
    case A_AUDIO:
        play(v);
        break;
    case A_STOP:
        if (live)
            stop_live(1);
        device(D_STOP, 0, 0, 0);
        ended();
        break;
    case A_TRASH:
        if (v > 0 && v <= 12 && v != BIN) {
            trashed |= FLAG(v);
            close_win(v);
            shortcuts();
            sound(2);
        }
        break;
    case A_RESTORE:
        if (v > 0 && v <= 12)
            trashed &= ~FLAG(v);
        else {
            trashed = 0;
            device(D_REDRAW, 0, 0, 0);
        }
        shortcuts();
        sound(1);
        break;
    case A_EMPTY:
        device(D_REDRAW, trashed, 1, 0);
        trashed = 0;
        shortcuts();
        sound(2);
        break;
    case A_NOTE:
        device(D_TEXT, v, 0, 0);
        if (v == 0)
            sound(1);
        break;
    case A_WEB:
        navigate(v);
        break;
    case A_CHAT:
        send_chat();
        app(CLUB);
        device(D_FOCUS, CLUB, 0, 0);
        sound(3);
        break;
    case A_GAME:
        if (v > 0 && v <= 5) {
            hop(v);
            app(HOP);
        }
        break;
    case A_CARD:
        card_action(v);
        app(CARDS);
        break;
    case A_NEW:
        if (v == HOP)
            hop(0);
        if (v == CARDS)
            deal_cards();
        render_if(v);
        break;
    case A_TOOL:
        if (v == 3)
            device(D_TOOL, 3, 0, 0);
        else {
            if (v == 1)
                for (int i = 0; i < PW * PH; ++i) {
                    u32 t = pixels[i];
                    pixels[i] = undo_pixels[i];
                    undo_pixels[i] = t;
                }
            if (v == 2) {
                memcpy(undo_pixels, pixels, sizeof pixels);
                memset(pixels, 255, sizeof pixels);
            }
            device(D_TOOL, 0, 0, 0);
        }
        break;
    case A_SIZE:
        brush = limit(v, 1, 12);
        app(ART);
        break;
    case A_COLOR:
        color = limit(v, 0, COUNT(palette) - 1);
        app(ART);
        break;
    case A_POWER:
        if (live)
            stop_live(1);
        close_win(POWER);
        sound(2);
        device(D_STOP, 0, 0, 0);
        ended();
        device(D_POWER, v, 0, 0);
        if (v == 2) {
            current = -1;
            for (int i = 1; i < WIN_MAX; ++i)
                close_win(i);
            select_icon(0);
            start_sequence(STARTUP);
        }
        break;
    case A_FOLDER:
        folder = v;
        app(PC);
        break;
    case A_CLONE:
        open_app(DUDE, w->red ? 2 : 1);
        sound(4);
        break;
    case A_SET:
        if (w->type == DUDE) {
            w->red = v;
            sync(id);
            sound(4);
        }
        break;
    case A_TIME:
        monthdelta = v ? limit(monthdelta + v, -1200, 1200) : 0;
        app(CLOCK);
        break;
    case A_CLOCK:
        showtime = !showtime;
        save_prefs();
        app(CLOCK);
        break;
    case A_SORT:
    case A_ARRANGE:
        device(D_SORT, c == A_SORT, 0, 0);
        break;
    case A_CASCADE: {
        int z = 0;
        for (int i = 1; i < WIN_MAX; ++i)
            if (win[i].type) {
                win[i].max = 0;
                win[i].x = 16 + z;
                win[i].y = 13 + z;
                fit(win + i);
                foreground(i);
                z = (z + 27) % min(280, max(1, sh - 280));
            }
        break;
    }
    }
}
API(init) void init(int width, int height, int vol, int wall, int flags, int bin, int seed) {
    random_state = (u32)seed | 1;
    sw = width;
    sh = height;
    volume = limit(vol, 0, 100);
    wallpaper = limit(wall, 0, 3);
    if (volume)
        priorVolume = volume;
    fx = flags & 1;
    muted = (flags >> 1) & 1;
    showtime = (flags >> 2) & 1;
    save_prefs();
    device(D_BG, wallpaper, 0, 0);
    trashed = bin & 0x1f7e;
    shortcuts();
    start_sequence(STARTUP);
}
