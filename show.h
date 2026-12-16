/* Milliseconds at the frame transitions of the 30 fps reference.
   Every rectangle is in the logical 460 x 344 coordinate system. */
static const struct {
    short t, x, y;
} events[] = {{9067, 69, 10},    {9900, 88, 29},    {10100, 107, 48},  {10300, 126, 67},  {10533, 145, 86},
              {10733, 164, 105}, {10933, 184, 125}, {11133, 203, 144}, {11333, 222, 163}, {11533, 241, 182},
              {11767, 260, 201}, {12367, 252, 10},  {13200, 232, 29},  {13400, 213, 48},  {13600, 194, 67},
              {13833, 175, 86},  {14033, 156, 105}, {14233, 137, 125}, {14433, 118, 144}, {14633, 99, 163},
              {14833, 80, 182},  {15067, 60, 201},  {15700, -5, 201},  {16533, 46, 5},    {16733, 61, 183},
              {16933, 102, 21},  {17133, 135, 153}, {17333, 199, 88},  {17533, 221, 179}, {17767, 311, 9},
              {17967, 309, 210}, {19000, 160, 113}};
static const struct {
    short t, w, h;
} grow[] = {{19833, 179, 120}, {20033, 179, 155}, {20233, 234, 155}, {20467, 234, 197},
            {20667, 338, 197}, {20867, 338, 269}, {21067, 460, 269}, {21267, 460, 326}};
static const char *bios[] = {"fetching weedkday...",
                             "initializing dudes...",
                             "producing tadpoles...",
                             "WED_32 READY",
                             "RESOURCE_DATA BEING ANALYZED",
                             "feeding froglets...",
                             "applying A E S T H E T I C S",
                             "hacking database mainframe...",
                             "PING google.com",
                             "Pinging google.com [216.58.211.142] with 32 bytes of data:",
                             "Reply from 216.58.211.142: bytes=32 time=11ms TTL=52",
                             "Reply from 216.58.211.142: bytes=32 time=11ms TTL=52",
                             "Reply from 216.58.211.142: bytes=32 time=11ms TTL=52",
                             "Reply from 216.58.211.142: bytes=32 time=11ms TTL=52",
                             "Loading old memes...",
                             "returned object: \"wednesday memes will never die\"",
                             "successful :---DDD",
                             "zimo stop making dumb jokes ane make quality videos instead",
                             "lol no never",
                             "stop reading these",
                             "* Monday",
                             "* Tuesday",
                             "* Wednesday <---",
                             "* Thursday",
                             "* Friday",
                             "* Saturday",
                             "* Sunday",
                             "    --it is wednesday--",
                             "          _____",
                             "        /       \\__",
                             "      /             \\",
                             "    /  0   0         |",
                             "   |    ..            |",
                             "   /|       _/       /",
                             "  /  \\_____/       /",
                             " /|\\     \\___/  |__/",
                             "            v  /",
                             "            / v",
                             "      --my dudes--",
                             "All frogs done loading",
                             "Starting WednesdayOS",
                             "Have a great day",
                             "Me too thanks!",
                             "uhh...",
                             "UNROLL THE RTADPOLE",
                             "UNCLOG THE FROG",
                             "HERE COME DAT BOI",
                             "O SHIT WADDUP",
                             "watch him: --rollin",
                             "watch him: --go",
                             "watch him: --rollin",
                             "watch him: --go",
                             "he be rollin { \"down the street\" }",
                             "he be rollin { \"to the beat\" }",
                             "he be rollin { \"down the street\" }",
                             "he be rollin { \"to the beat\" }",
                             "watch him roll",
                             "shit waddup",
                             "watch him roll",
                             "shit waddup"};
enum { DESKTOP = 0, DEMO = 1, STARTUP = 2, DESKTOP_MS = 5767 };
static int scene = -1, lines, placed, growth, assistant, skipFrame;
static int progress(int t, int a, int b) {
    return limit((t - a) * 1000 / (b - a), 0, 1000);
}
static int smooth(int m) {
    return (m * m / 1000) * (3000 - 2 * m) / 1000;
}
static int mix(int a, int b, int m) {
    return a + (b - a) * m / 1000;
}
static void boottext(int t) {
    static const short first[] = {0,    233,  433,  633,  733,  867,  967,  1033, 1100, 1133,
                                  1200, 1267, 1333, 1400, 1433, 1500, 1567, 1633, 1700, 1767};
    int n = 0;
    while (n < COUNT(first) && first[n] <= t)
        n++;
    if (t >= 1800)
        n = min(27, 21 + (t - 1800) / 30);
    if (t >= 2000)
        n = min(39, 28 + (t - 2000) / 16);
    if (t >= 2200)
        n = min(COUNT(bios), 40 + (t - 2200) / 12);
    if (n == lines)
        return;
    for (int i = max(0, n - 21); i < n; ++i) {
        escape(bios[i]);
        ch('\n');
    }
    add("_");
    display(P_BIOS);
    lines = n;
}
static void pointer(int t) {
    static const short keys[][3] = {
        {5767, 225, 151},  {7233, 225, 151},  {7600, 318, 202},  {8033, 300, 189},
        {8800, 199, 171},  {9000, 171, 140},  {9067, 75, 77},    {10000, 80, 80},
        {11333, 195, 126}, {12367, 192, 226}, {14333, 206, 228}, {15067, 176, 276},
        {16333, 121, 285}, {17533, 150, 308}, {19000, 214, 278}, {21000, 265, 231}};
    int j = 1;
    while (j < COUNT(keys) - 1 && t > keys[j][0])
        j++;
    const short *a = keys[j - 1], *b = keys[j];
    int p = smooth(progress(t, a[0], b[0]));
    cue(3, mix(a[1], b[1], p), mix(a[2], b[2], p), progress(t, 7233, 7500), t);
}
/* In free play the chorus uses the real window manager. Keep a separate
   range of IDs so dismissal cannot destroy programs the user opened. */
static int live;
static void stop_live(int stop_sound) {
    live = 0;
    for (int i = POP; i < WIN_MAX; i++)
        if (win[i].type) {
            win[i] = (Window){0};
            sync(i);
        }
    if (current >= POP) {
        current = -1;
        next_win();
    }
    if (stop_sound)
        device(D_STOP, 0, 0, 0);
    device(D_LIVE, 0, 0, 0);
}
static void pop_window(int i, int red, int w, int h, int resize_only) {
    int id = POP + i;
    if (resize_only && !win[id].type)
        return;
    int base = min(357, min(sw * 7 / 10, sh * 138 / 315));
    int wide = base + (sw - base) * (w - 138) / 322;
    int tall = base * 120 / 138 + (sh - base * 120 / 138) * (h - 120) / 206;
    int x = i == 31 ? (sw - wide) / 2 : events[i].x * (sw - wide) / 322;
    int y = i == 31 ? (sh - tall) / 2 : events[i].y * (sh - tall) / 206;
    Window *f = win + id;
    f->x = x;
    f->y = y;
    f->w = wide;
    f->h = tall;
    fit(f);
    if (resize_only)
        sync(id);
    else {
        f->type = DUDE;
        f->red = red;
        foreground(id);
        app(id);
    }
}
static void start_live(int seek) {
    live = 1;
    audioAt = -1;
    placed = growth = assistant = 0;
    device(D_LIVE, 1, 0, 0);
    device(D_PLAY, seek, 23061, 2);
    render_if(AMP);
}
/* A cold boot and the F9 demo share one BIOS, splash and timeline. A late
   browser frame must never cross from the cold boot into the demo. */
static void enter_desktop(int reveal) {
    mode = DESKTOP;
    device(D_STOP, 0, 0, 0);
    cue(0, DESKTOP, reveal, 0, 0);
    render_if(AMP);
}
API(frame) void frame(int t) {
    if (mode == STARTUP && t >= DESKTOP_MS) {
        enter_desktop(1);
        return;
    }
    if (live && t >= 21500) {
        stop_live(0);
        mode = DEMO;
        scene = -1;
        cue(0, 1, 0, 0, 0);
    }
    if (!mode && !live)
        return;
    if (mode) {
        int next = t < 2533 ? 0 : t < DESKTOP_MS ? 1 : t < 21500 ? 2 : t < 22333 ? 3 : t < 23035 ? 4 : 3;
        if (next != scene) {
            scene = next;
            cue(1, next, 0, 0, 0);
        }
        if (scene == 0) {
            boottext(t);
            return;
        }
        if (scene == 1) {
            cue(5, progress(t, 2533, 3300), progress(t, 3167, 5767), t, 0);
            return;
        }
        if (scene != 2)
            return;
        int zoom = t < 9067 ? smooth(progress(t, 7233, 7500)) : 0;
        int count = limit((t - 5767) / 122 + 1, 1, 12);
        if (skipFrame != count || zoom || t < 9250) {
            cue(2, count, zoom, t >= 8967 && t < 9067, t);
            skipFrame = count;
        }
    }
    while (placed < COUNT(events) && t >= events[placed].t) {
        int i = placed++;
        int red = (i >= 11 && i < 22) || i == 31;
        if (live)
            pop_window(i, red, 138, 120, 0);
        else
            stamp(i, red, events[i].x, events[i].y, 138, 120);
    }
    while (growth < COUNT(grow) && t >= grow[growth].t) {
        int w = grow[growth].w, h = grow[growth].h;
        if (live)
            pop_window(31, 1, w, h, 1);
        else
            stamp(31, 1, (460 - w) / 2, h == 326 ? 0 : (346 - h) / 2, w, h);
        growth++;
    }
    int start = t >= 18133 ? 18133 : t >= 15267 ? 15267 : 11967;
    int elapsed = t - start;
    int h = min(progress(elapsed, -34, 95), 1000 - progress(elapsed, 264, 396));
    if (h || assistant)
        cue(4, h, elapsed < 300, start == 18133, 0);
    assistant = h;
    if (mode)
        pointer(t);
}
static void start_sequence(int kind) {
    if (live)
        stop_live(1);
    placed = growth = assistant = lines = 0;
    scene = skipFrame = -1;
    mode = kind;
    audioAt = -1;
    device(D_STOP, 0, 0, 0);
    cue(0, kind, 0, 0, 0);
    frame(0);
    if (kind == STARTUP)
        device(D_PLAY, 0, DESKTOP_MS, 3);
    else
        device(D_PLAY, 0, 23061, 1);
}
static void exit_demo(void) {
    if (!mode)
        return;
    enter_desktop(0);
}
