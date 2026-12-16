#include "games.h"

static int folder, web, prevpage[32], nbpage, forwardpage[32], nfwd, monthdelta, showtime;
static const char *places[] = {"home", "swamp", "weekly", "sound", "pond", "support"};
static const char *pages[] = {
    "Welcome to the World Wide Wetlands", "Meet the Budgett’s frog", "Your official weekly forecast",
    "The Wednesday sound archive",        "The Lily Pad Gallery",    "Polywog Technical Support"};
static int same(const char *a, const char *b) {
    while (*a && *b && (*a | 32) == (*b | 32)) {
        a++;
        b++;
    }
    return !*a && !*b;
}
static void navigate(int page) {
    if (page == -3) {
        char *addr = inbox;
        for (char *p = inbox; *p; ++p)
            if (*p == '/' && p[1])
                addr = p + 1;
        page = 6;
        for (int i = 0; i < 6; ++i)
            if (same(addr, places[i]))
                page = i;
    }
    if (page == -1 && nbpage > 0) {
        forwardpage[nfwd++] = web;
        web = prevpage[--nbpage];
    } else if (page == -2 && nfwd > 0) {
        prevpage[nbpage++] = web;
        web = forwardpage[--nfwd];
    } else if (page >= 0 && page <= 6 && web != page) {
        if (nbpage == 32) {
            for (int i = 1; i < 32; ++i)
                prevpage[i - 1] = prevpage[i];
            nbpage--;
        }
        prevpage[nbpage++] = web;
        nfwd = 0;
        web = page;
    }
    if (win[SURF].type) {
        foreground(SURF);
        app(SURF);
    } else
        open_app(SURF, 0);
}
static void browser(void) {
    add("<div class='tools'>");
    btn(A_WEB, -1, "← Back");
    btn(A_WEB, -2, "Forward →");
    btn(A_WEB, 0, "Home");
    btn(A_WEB, 5, "Support");
    fmt("</div><div class='address'>Address <input id='url' aria-label='Address' value='frog://%s'>",
        web == 6 ? "404" : places[web]);
    btn(A_WEB, -3, "Go");
    add("</div><article class='web'>");
    if (web == 6) {
        add("<h2>404 — Pond not found</h2><p>This machine can only reach the local frog:// network.</p>");
        btn(A_WEB, 0, "Back to the swamp");
    } else {
        fmt("<h2>%s</h2>", pages[web]);
        switch (web) {
        case 0:
            add("<div class='webmast'><div class='dude pic1'></div><div><b>FROG.NET</b><br>Best viewed in "
                "Froggy Explorer</div></div>");
            for (int i = 1; i < 6; ++i)
                btn(A_WEB, i, pages[i]);
            break;
        case 1:
            add("<div class='dude pic0 atlas'></div><p>Meet the Budgett’s frog. <i>Lepidobatrachus "
                "laevis</i> lives in the Gran Chaco and is famous here for an exceptionally wide "
                "mouth.</p><p>Approach quietly. This specimen has a very particular interest in the middle "
                "of the week.</p>");
            btn(A_OPEN, DUDE, "Meet your dude");
            break;
        case 2:
            add("<h3>Wednesday</h3><p>Heavy showers of pop-up windows. A brief spell of blue skies expected "
                "at 21.5 seconds.</p>");
            btn(A_OPEN, CLOCK, "Check local date");
            break;
        case 3:
            add("<p>Now playing on Swamp FM</p><p><b>It Is Wednesday, My Dudes</b><br>Original stereo "
                "recording • 00:23</p>");
            btn(A_OPEN, AMP, "Listen with Pondamp");
            break;
        case 4:
            add("<div class='gallery'></div><p><i>Green Hill, afternoon.</i> The default Polywog "
                "wallpaper.</p>");
            btn(A_BG, 0, "Set as wallpaper");
            btn(A_OPEN, ART, "Open Pond Paint");
            break;
        case 5:
            add("<p><b>Known issue</b> — Opening too many dudes may result in a blue screen.</p><p>Press Esc "
                "to leave a running demonstration. A click or any key will dismiss the final error "
                "screen.</p>");
            btn(A_OPEN, HELP, "View all help topics");
            break;
        }
    }
    add("</article>");
    status(SURF, "Local intranet     •     frog://");
}
static char logs[10][264];
static int chatcount;
static const char *answers[] = {"hey",
                                "it is wednesday my dudes",
                                "bring snacks to the lily pad",
                                "I just opened thirty-two windows.",
                                "aaaaaaaaAAAAAAAAA",
                                "Have a great day.",
                                "Me too thanks!"};
static void send_chat(void) {
    if (!inbox[0])
        return;
    if (chatcount == 10) {
        for (int i = 1; i < 10; i++)
            memcpy(logs[i - 1], logs[i], 264);
        chatcount--;
    }
    int n = min(260, len(inbox));
    while (n && ((unsigned char)inbox[n] & 192) == 128)
        n--;
    memcpy(logs[chatcount], inbox, n);
    logs[chatcount++][n] = 0;
}
static void chat(void) {
    add("<div class='clubhead'>");
    icon(CLUB);
    add("<b>Frog Club Online</b><s></s>#wednesday</div><div class='chatbox'><div class='chatlog'><b>*** "
        "Welcome to the pond ***</b><p><strong>polywog</strong> hey</p>");
    for (int i = 0; i < chatcount; i++) {
        add("<p><b>you</b> ");
        escape(logs[i]);
        fmt("</p><p><strong>polywog</strong> %s</p>", answers[(i + 1) % COUNT(answers)]);
    }
    add("</div><aside>• you<br>• polywog<br>• dat_boi</aside></div><div class='address'><input id='msg' "
        "aria-label='Message' placeholder='Type a message' maxlength='130'>");
    btn(A_CHAT, 0, "Send");
    add("</div>");
    status(CLUB, "Local chat simulation     •     3 dudes in the room");
}
static const int tracks[][2] = {{0, 23061},     {0, 2530},      {2530, 5767},   {6470, 9067},  {9067, 12367},
                                {12367, 15700}, {15700, 19000}, {19000, 21500}, {21500, 23061}};
static const char *songs[] = {
    "Full WednesdayOS demo", "Fetching weekday", "Polywog startup", "It is Wednesday, my dudes",
    "Blue chorus",           "Red chorus",       "Too many dudes",  "One final scream",
    "System halted"};
static int lastTrack;
static void player(void) {
    int song = audioAt < 0 ? lastTrack : audioAt;
    add("<div class='ampbody'><div class='readout'><div class='meter'>");
    for (int i = 0; i < 24; ++i)
        fmt("<i style='--delay:-%dms'></i>", (i * 137) % 540);
    fmt("</div><div><small>STEREO &nbsp; 48 kHz</small><br><span id='counter'>00:00</span></div></div><div "
        "class='playlist'>");
    for (int i = 0; i < COUNT(songs); i++) {
        fmt("<button class='%s' data-c='%d' data-v='%d'>%d. &nbsp;%s <span>0:%s%d</span></button>",
            i == song ? "highlight" : "", A_AUDIO, i, i + 1, songs[i], i ? "0" : "",
            (tracks[i][1] - tracks[i][0] + 500) / 1000);
    }
    add("</div><div class='ampkeys'>");
    btn(A_AUDIO, (song + 8) % 9, "|◀︎");
    btn(A_AUDIO, song, "▶︎ Play");
    btn(A_STOP, 0, "■ Stop");
    btn(A_AUDIO, (song + 1) % 9, "▶︎|");
    add("</div></div>");
    status(AMP, audioAt < 0 ? "Ready" : "Playing");
}
static void folder_view(int type) {
    if (type == PC) {
        add("<div class='tools'>");
        btn(A_FOLDER, 0, "My Computer");
        btn(A_FOLDER, 1, "Local Disk (C:)");
        btn(A_FOLDER, 2, "CD-ROM (D:)");
        add("</div>");
    }
    add("<div class='files'>");
    if (type == BIN) {
        for (int i = 1; i <= 12; ++i)
            if (trashed & FLAG(i)) {
                fmt("<button class='shortcut' title='Restore %s' data-c='%d' data-v='%d'>", name(i),
                    A_RESTORE, i);
                icon(i);
                fmt("<span>%s</span></button>", name(i));
            }
        if (!trashed)
            add("<p>The Recycle Bin is empty.</p>");
    } else if (type == LILY) {
        shortcut(PAD);
        shortcut(ART);
        shortcut(AMP);
        shortcut(CARDS);
        shortcut(DUDE);
    } else if (type == NET) {
        shortcut(CLUB);
        shortcut(SURF);
        shortcut(INFO);
        shortcut(LILY);
    } else if (folder == 0) {
        for (int i = 1; i <= 2; ++i) {
            fmt("<button class='shortcut' data-c='%d' data-v='%d'>", A_FOLDER, i);
            icon(i == 1 ? 23 : 24);
            fmt("<span>%s</span></button>", i == 1 ? "Local Disk (C:)" : "CD-ROM (D:)");
        }
        shortcut(LILY);
        shortcut(NET);
        shortcut(PREF);
        shortcut(ABOUT);
    } else if (folder == 1) {
        for (int i = 1; i <= 16; ++i)
            if (i != PC && i != BIN)
                shortcut(i);
    } else {
        shortcut(AMP);
        shortcut(DUDE);
        shortcut(HELP);
        shortcut(ABOUT);
    }
    add("</div>");
    if (type == BIN && trashed) {
        add("<div class='tools'>");
        btn(A_RESTORE, 0, "Restore all");
        btn(A_EMPTY, 0, "Empty Recycle Bin");
        add("</div>");
    }
    status(type, type == BIN   ? "Select a shortcut to restore it."
                 : type == NET ? "Local Polywog network"
                 : type == PC  ? "Polywog 32     •     System folders"
                               : "5 objects");
}
static void settings(void) {
    add("<fieldset><legend>Desktop background</legend><div class='papers'>");
    const char *walls[] = {"Meadow", "Teal", "Cloudless", "Midnight"};
    for (int i = 0; i < 4; i++)
        fmt("<button class='paperbtn %s' data-c='%d' data-v='%d'><div class='tile wall%d'></div>%s</button>",
            wallpaper == i ? "pressed" : "", A_BG, i, i, walls[i]);
    add("</div></fieldset><fieldset><legend>Sound</legend><div class='tools'>");
    btn(A_MUTE, 0, muted ? "Unmute" : "Mute");
    fmt("<input aria-label='Volume' data-volume type='range' min='0' max='100' value='%d'>", volume);
    btn(A_SOUNDS, 0, fx ? "■ Effects" : "□ Effects");
    add("</div></fieldset><div class='tools'>");
    btn(A_FULLSCREEN, 0, "Full screen");
    btn(A_ARRANGE, 0, "Arrange icons");
    btn(A_RESTORE, 0, "Restore shortcuts");
    add("</div>");
    status(PREF, "Personal settings are saved on this device.");
}
static void calendar(void) {
    static const char *months[] = {"January", "February", "March",     "April",   "May",      "June",
                                   "July",    "August",   "September", "October", "November", "December"};
    int date = device(D_CLOCK, monthdelta, 0, 0);
    int yr = date / 100000, mon = date / 1000 % 100, weekday = date / 100 % 10, day = date % 100;
    int previous[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mon > 11 || mon < 0)
        mon = 0;
    int days = previous[mon] + (mon == 1 && yr % 4 == 0 && (yr % 100 != 0 || yr % 400 == 0));
    add("<div class='tools date'>");
    btn(A_TIME, -1, "◀");
    fmt("<b>%s %d</b>", months[mon], yr);
    btn(A_TIME, 1, "▶");
    add("</div><div class='calendar'><b>Mo</b><b>Tu</b><b>We</b><b>Th</b><b>Fr</b><b>Sa</b><b>Su</b>");
    for (int i = 0; i < weekday; i++)
        add("<span></span>");
    for (int i = 1; i <= days; i++)
        fmt("<span class='%s'>%d</span>", i == day ? "today" : "", i);
    add("</div><div class='tools date'>");
    btn(A_TIME, 0, "Today");
    add("<b id='clockBig'></b>");
    btn(A_CLOCK, 0, showtime ? "12 hour" : "24 hour");
    add("</div>");
    status(CLOCK, "Local time     •     Wednesdays highlighted");
}
static void app(int id) {
    int type = win[id].type;
    switch (type) {
    case DUDE:
        add("<button class='portrait' data-c='28' title='It is Wednesday, my dudes! Click to unleash the "
            "chorus.' aria-label='Play the frog chorus'><span class='dude pic1'></span></button>");
        status(id, "it is wednesday");
        break;
    case PC:
    case NET:
    case BIN:
    case LILY:
        folder_view(type);
        break;
    case INFO:
        add("<div class='info'><div class='webmast'><div class='dude pic0'></div><b>InFrog</b></div><p>Local "
            "services</p>");
        item(3, A_OPEN, 3, "Frog Club Online", "Connected");
        item(6, A_WEB, 0, "World Wide Wetlands", "Local");
        item(1, A_OPEN, 1, "Network Swamps", "3 hosts");
        item(15, A_OPEN, 15, "Wednesday calendar", "Open");
        add("</div>");
        status(id, "Polywog Intranet Services");
        break;
    case PREF:
        settings();
        break;
    case AMP:
        player();
        break;
    case CLUB:
        chat();
        break;
    case SURF:
        browser();
        break;
    case CLOCK:
        calendar();
        break;
    case HOP:
        pond();
        break;
    case CARDS:
        solitaire();
        break;
    case ART:
        paint_tools();
        break;
    case PAD:
        add("<textarea id='editor' aria-label='wednesday.txt' spellcheck='false'></textarea>");
        status(id, "AutoSave on");
        break;
    case ABOUT:
        add("<div class='copy'><div class='aboutlogo'><span "
            "class='logo'></span><b>Wednesday<span>OS</span></b></div><p><b>Polywog WednesdayOS</b> &nbsp; "
            "Version 1.0</p><p>Interactive fan recreation of <i>It Is Wednesday My Dudes</i> by ZimoNitrome. "
            "Original soundtrack from the supplied 23-second clip.</p><p>32-bit WebAssembly &nbsp; • &nbsp; "
            "WED_32 READY</p>");
        btn(A_DEMO, 0, "▶︎ Play demo");
        add("</div>");
        status(id, "Local edition");
        break;
    case HELP:
        add("<article class='copy'><h2>WednesdayOS Help</h2><p><b>Boot</b> — Press Esc to skip startup. Use "
            "Start → Programs → My Dudes to open a single frog.</p><p><b>Desktop</b> — Double-click an icon "
            "or tap "
            "once on a touch screen. Right-click for more options. Drag a title bar to move a window, or its "
            "bottom corner to resize it.</p><p><b>My Dudes</b> — Click the frog or open the My Dudes desktop "
            "icon to play the chorus. Move or close any window while it sings. Press Esc to stop. File → New "
            "Dude adds a separate window. View changes the pose.</p><p><b>F9</b> plays the original "
            "sequence. Esc returns to your workspace. Any key dismisses the blue "
            "screen.</p><p><b>Solitaire</b> — Pick a card or stack, then the destination. Select the same "
            "card twice to move it to the matching suit.</p><p><b>World of Frogs</b> — Use the arrow keys to "
            "reach the top. Press Space to wait.</p><p><b>Privacy</b> — Files and settings stay in this "
            "browser. The network, chat and shutdown are simulated.</p>");
        btn(A_OPEN, ABOUT, "About WednesdayOS");
        add("</article>");
        status(id, "F1 opens this window.");
        break;
    case POWER:
        add("<div class='power'><div>");
        icon(17);
        add("<b>Shut down WednesdayOS?</b></div><div>");
        btn(A_POWER, 1, "Shut down");
        btn(A_POWER, 2, "Restart");
        btn(A_CLOSE, 0, "Cancel");
        add("</div></div>");
        status(id, "Polywog Corporation");
        break;
    }
    display(id);
}
