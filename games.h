/* Klondike. Bit 6 is the exposed side of a card. */
typedef struct {
    int n[13], s[13][52], moves;
} Table;
static Table board, history[96];
static int history_count, oldest, source = -1, offset, deal;
static int suit(int a) {
    return (a & 63) / 13;
}
static int red(int a) {
    return suit(a) == 1 || suit(a) == 2;
}
static int rank(int a) {
    return (a & 63) % 13;
}
static int top(int pile) {
    return board.s[pile][board.n[pile] - 1];
}
static void remember(void) {
    history[history_count++ % 96] = board;
    oldest = max(oldest, history_count - 96);
    board.moves++;
}
static void transfer(int from, int to, int face) {
    int card = board.s[from][--board.n[from]] & 63;
    board.s[to][board.n[to]++] = card | face;
}
static void deal_cards(void) {
    board = (Table){0};
    history_count = oldest = 0;
    source = -1;
    deal++;
    board.n[7] = 52;
    for (int i = 0; i < 52; i++) {
        int j = random_u32() % (i + 1);
        board.s[7][i] = board.s[7][j];
        board.s[7][j] = i;
    }
    for (int i = 0; i < 7; ++i)
        for (int j = 0; j <= i; ++j)
            transfer(7, i, j == i ? 64 : 0);
}
static int accepts(int card, int dest, int single) {
    int n = board.n[dest];
    if (dest >= 9)
        return single && suit(card) == dest - 9 && rank(card) == n;
    if (dest > 6)
        return 0;
    return n ? (red(card) != red(top(dest)) && rank(card) + 1 == rank(top(dest))) : rank(card) == 12;
}
static int won(void) {
    return board.n[9] + board.n[10] + board.n[11] + board.n[12] == 52;
}
static void card_action(int v) {
    if (v == -1) {
        if (history_count > oldest)
            board = history[(--history_count) % 96];
        source = -1;
        return;
    }
    if (v < 0)
        return;
    int dest = v / 64, pos = v % 64;
    if (dest > 12)
        return;
    if (dest == 7) {
        remember();
        source = -1;
        if (board.n[7])
            transfer(7, 8, 64);
        else
            while (board.n[8])
                transfer(8, 7, 0);
        return;
    }
    if (source >= 0) {
        int n = board.n[source] - offset, card = board.s[source][offset];
        if (dest == source && pos == offset) {
            dest = 9 + suit(card);
            if (!accepts(card, dest, n == 1)) {
                source = -1;
                return;
            }
        }
        if (source != dest && accepts(card, dest, n == 1)) {
            remember();
            for (int j = offset; j < board.n[source]; ++j)
                board.s[dest][board.n[dest]++] = board.s[source][j];
            board.n[source] = offset;
            if (offset > 0)
                board.s[source][offset - 1] |= 64;
            source = -1;
            sound(won() ? 7 : 0);
            return;
        }
    }
    source = -1;
    if (pos < board.n[dest] && (board.s[dest][pos] & 64)) {
        source = dest;
        offset = pos;
    }
}
static void pile(int i) {
    static const char *suits[] = {"♠", "♥", "♦", "♣"};
    static const char *values[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    add("<div class='pile'>");
    if (!board.n[i]) {
        fmt("<button class='card empty' data-c='%d' data-v='%d'>%s</button>", A_CARD, i * 64,
            i >= 9   ? suits[i - 9]
            : i == 7 ? "↻"
                     : "");
    }
    for (int j = i >= 7 ? max(0, board.n[i] - 1) : 0; j < board.n[i]; j++) {
        int card = board.s[i][j];
        fmt("<button class='card %s %s' data-c='%d' data-v='%d' style='--dy:%d%%'>",
            card & 64 ? red(card) ? "redink" : "" : "back", source == i && j >= offset ? "picked" : "",
            A_CARD, i * 64 + j, i >= 7 ? 0 : min(22, 143 / max(1, board.n[i] - 1)) * j);
        if (card & 64)
            fmt("<b>%s%s</b><em>%s</em>", values[rank(card)], suits[suit(card)], suits[suit(card)]);
        add("</button>");
    }
    add("</div>");
}
static void solitaire(void) {
    if (!deal)
        deal_cards();
    add("<div class='tools'>");
    btn(A_NEW, CARDS, "New deal");
    btn(A_CARD, -1, "Undo");
    fmt("<span>Moves &nbsp;%d</span></div><div class='felt'><div class='piles'>", board.moves);
    pile(7);
    pile(8);
    add("<div></div>");
    for (int i = 9; i <= 12; ++i)
        pile(i);
    add("</div><div class='piles'>");
    for (int i = 0; i < 7; ++i)
        pile(i);
    if (won())
        btn(A_NEW, CARDS, "You won! Deal again");
    add("</div></div>");
    status(CARDS, "Select a stack, then its destination. Click twice to send a card home.");
}

/* World of Frogs, a small turn-based pond crossing puzzle. Each move
   advances the water by one tile. Even rows are stable banks. */
static int px = 3, py = 6, turn, level = 1, lives = 3, best;
static int safe(int x, int y, int t) {
    if (!(y & 1))
        return 1;
    int v = (x + (y == 3 ? t : -t) + level * y + 7000) % 7;
    return v == 0 || v == 1 || v == 4 || (level < 3 && v == 5);
}
static void hop(int dir) {
    if (!dir) {
        level = 1;
        turn = 0;
        lives = 3;
        py = 6;
        px = 3;
        return;
    }
    if (lives <= 0)
        return;
    int x = px + (dir == 3) - (dir == 1), y = py + (dir == 4) - (dir == 2);
    if (x < 0 || x > 6 || y < 0 || y > 6)
        return;
    if (!safe(x, y, turn)) {
        lives--;
        x = 3;
        y = 6;
        sound(4);
    } else if (!y) {
        best = max(best, level);
        level++;
        x = 3;
        y = 6;
        sound(7);
    } else
        sound(5);
    if (y & 1)
        x = (x + (y == 3 ? 6 : 1)) % 7;
    px = x;
    py = y;
    turn++;
}
static void pond(void) {
    fmt("<div class='tools'><b>Pond %d</b> &nbsp; Lives %d &nbsp; Best %d <s></s>", level, lives, best);
    btn(A_NEW, HOP, "Restart");
    add("</div><div class='pond'>");
    for (int y = 0; y < 7; y++)
        for (int x = 0; x < 7; x++) {
            int dx = x - px, dy = y - py,
                dir = !dx && !dy        ? 5
                      : dx == -1 && !dy ? 1
                      : dx == 1 && !dy  ? 3
                      : dy == -1 && !dx ? 2
                      : dy == 1 && !dx  ? 4
                                        : 0;
            fmt("<button data-c='%d' data-v='%d' class='%s' aria-label='Tile %d, %d'>", A_GAME, dir,
                !(y & 1)           ? "bank"
                : safe(x, y, turn) ? "leaf"
                                   : "water",
                x + 1, y + 1);
            if (x == px && y == py)
                icon(DUDE);
            else if (y == 0 && x == 3)
                add("★");
            else if (dir)
                add(dir == 1 ? "←" : dir == 2 ? "↑" : dir == 3 ? "→" : "↓");
            add("</button>");
        }
    add("</div><div class='padkeys'>");
    if (!lives)
        btn(A_NEW, HOP, "Out of lives! Play again");
    else {
        btn(A_GAME, 1, "←");
        btn(A_GAME, 2, "↑");
        btn(A_GAME, 4, "↓");
        btn(A_GAME, 3, "→");
        btn(A_GAME, 5, "Wait");
    }
    add("</div>");
    status(HOP, "Reach the top. Land on lily pads before they drift.");
}

/* Canvas is an output device. Store the picture, stroke and history in WASM. */
#define PW 640
#define PH 400
static const u32 palette[] = {0x000000, 0x808080, 0xbb0000, 0xfd7019, 0xffdb00, 0x108043,
                              0x15cedc, 0x1e3fe2, 0x800080, 0xff779b, 0x864422, 0xffffff};
static int brush = 3, color, paint_init;
static u32 pixels[PW * PH], undo_pixels[PW * PH];
API(surface) u32 *surface(void) {
    return pixels;
}
static void dot(int x, int y) {
    u32 rgb = palette[color];
    u32 value = 0xff000000u | ((rgb >> 16) & 255) | (rgb & 0xff00) | ((rgb & 255) << 16);
    for (int dy = -brush; dy <= brush; dy++)
        for (int dx = -brush; dx <= brush; dx++) {
            if ((u32)(x + dx) < PW && (u32)(y + dy) < PH && dx * dx + dy * dy <= brush * brush)
                pixels[(y + dy) * PW + x + dx] = value;
        }
}
API(stroke) void stroke(int x, int y, int endX, int endY, int start) {
    if (start)
        memcpy(undo_pixels, pixels, sizeof pixels);
    int dx = endX - x, dy = endY - y, v = max(max(dx, -dx), max(dy, -dy));
    dot(x, y);
    for (int i = 1; i <= v; ++i)
        dot(x + dx * i / v, y + dy * i / v);
}
static void paint_tools(void) {
    if (!paint_init) {
        memset(pixels, 255, sizeof pixels);
        memset(undo_pixels, 255, sizeof pixels);
        paint_init = 1;
    }
    add("<div class='tools'>");
    btn(A_TOOL, 1, "Undo");
    btn(A_TOOL, 2, "Clear");
    btn(A_TOOL, 3, "Save PNG");
    add("<s></s>");
    btn(A_SIZE, 1, "·");
    btn(A_SIZE, 3, "●");
    btn(A_SIZE, 8, "⬤");
    add("</div><div class='paper'><canvas width='640' height='400' aria-label='Drawing "
        "area'></canvas></div><div class='palette'>");
    for (int i = 0; i < COUNT(palette); i++) {
        fmt("<button data-c='%d' data-v='%d' title='Color %d' style='background:#", A_COLOR, i, i + 1);
        for (int j = 20; j >= 0; j -= 4)
            ch("0123456789abcdef"[(palette[i] >> j) & 15]);
        fmt("' class='%s'></button>", i == color ? "sel" : "");
    }
    add("</div>");
    status(ART, brush == 1   ? "Fine brush   •   640 × 400"
                : brush == 3 ? "Round brush   •   640 × 400"
                             : "Broad brush   •   640 × 400");
}
