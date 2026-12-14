================================================================================
FILE 01: 01_pairit.h
================================================================================

// ============================================================================
// COMPONENT 1: System Definitions, Types, Constants & Prototypes
//
// Strict Domain:
//   Shared data contracts ONLY. This header defines constants, ANSI colour
//   codes, enums, structs, and function prototypes so every other .c module
//   knows how to talk to the rest of the program.
//   Notice: NO OS-specific headers (<windows.h>, <unistd.h>) and NO function
//   implementations live here.
// ============================================================================
#ifndef PAIRIT_H   // Include guard: prevents double-inclusion errors
#define PAIRIT_H

// Standard C Library Headers used across the project
#include <stdio.h>    // printf, fgets, sscanf, FILE, fopen, fread, fwrite
#include <stdlib.h>   // malloc, free, rand, srand, atoi, exit
#include <stdbool.h>  // bool, true, false
#include <time.h>     // time, ctime, struct timespec
#include <string.h>   // strlen, strcmp, strcpy, memcpy, memmove, strchr
#include <ctype.h>    // isdigit, isalpha, isalnum, isspace, tolower, toupper
#include <stdarg.h>   // va_list, va_start, va_end (for variadic logEvent)

// ============================================================================
// ANSI 256-COLOUR THEMES
//   Change VISUAL_THEME to 1, 2, or 3 to switch the 3D Mahjong colour palette.
// ============================================================================
#define VISUAL_THEME 1

// Basic ANSI escape sequences for terminal text styling
#define C_RESET   "\033[0m"      // Resets foreground, background & bold to default
#define C_BOLD    "\033[1m"      // Bright / bold text
#define C_DIM     "\033[2m"      // Faded / dim text (used for inactive players & hints)
#define C_RED     "\033[1;31m"   // Bold Red (errors, AI turn, abort)
#define C_GREEN   "\033[1;32m"   // Bold Green (matches, Player 1, victory)
#define C_YELLOW  "\033[1;33m"   // Bold Yellow (menus, prompts, streaks, gold rank)
#define C_BLUE    "\033[1;34m"   // Bold Blue (grid divider line)
#define C_MAGENTA "\033[1;35m"   // Bold Magenta (power-ups, achievements, bronze rank)
#define C_CYAN    "\033[1;36m"   // Bold Cyan (box frames, headers, turn banner)
#define C_WHITE   "\033[1;37m"   // Bold White (primary text, scores, silver rank)

// Macros that build 256-colour ANSI foreground (FG) and background (BG) codes
#define FG(n)     "\033[38;5;" #n "m"
#define BG(n)     "\033[48;5;" #n "m"

// 3D Mahjong layer palettes (TOP = upper layer, BOT = lower layer)
#if VISUAL_THEME == 1            // Theme 1: Neon Night (purple top, teal bottom)
  #define TOP_HIDDEN  BG(91)  FG(231)
  #define TOP_OPEN    BG(220) FG(16)
  #define TOP_SHADOW  BG(54)  FG(140)
  #define BOT_HIDDEN  BG(31)  FG(231)
  #define BOT_OPEN    BG(51)  FG(16)
  #define BOT_SHADOW  BG(17)  FG(75)
#elif VISUAL_THEME == 2          // Theme 2: Sunset Arcade (orange top, blue bottom)
  #define TOP_HIDDEN  BG(166) FG(231)
  #define TOP_OPEN    BG(229) FG(16)
  #define TOP_SHADOW  BG(94)  FG(180)
  #define BOT_HIDDEN  BG(25)  FG(231)
  #define BOT_OPEN    BG(117) FG(16)
  #define BOT_SHADOW  BG(17)  FG(75)
#else                            // Theme 3: Forest Crate (green top, wood bottom)
  #define TOP_HIDDEN  BG(28)  FG(231)
  #define TOP_OPEN    BG(190) FG(16)
  #define TOP_SHADOW  BG(22)  FG(114)
  #define BOT_HIDDEN  BG(94)  FG(231)
  #define BOT_OPEN    BG(223) FG(16)
  #define BOT_SHADOW  BG(58)  FG(180)
#endif

// 2D Flat board card colours (used in Easy and Expert difficulties)
#define FLAT_HIDDEN BG(25)  FG(117)
#define FLAT_OPEN   BG(41)  FG(16)

// ============================================================================
// SHARED PROJECT CONSTANTS
// ============================================================================
#define FRAME_W       54                     // Inner width of all menu box frames
#define LB_MAX        100                    // Max player records stored in pairit_lb.dat
#define POOL_SIZE     25                     // Number of base words per genre
#define NUM_GENRES    5                      // Number of built-in thematic genres
#define TOTAL_WORDS   (NUM_GENRES * POOL_SIZE) // 125 total unique words across all genres
#define NUM_TAGS      8                      // Suffix variants ("", "+", "*", etc.) for >25 pairs
#define GENRE_MIXED   5                      // Special deck index: shuffles all 125 words
#define GENRE_RANDOM  6                      // Special deck index: randomly rolls a genre/mix
#define NUM_COUNTRIES 10                     // Preset countries in the nationality menu
#define NUM_AVATARS   5                      // Number of built-in pixel-art avatars
#define AV_W          12                     // Pixel-art avatar width (in pixels)
#define AV_H          12                     // Pixel-art avatar height (in pixels)

// ============================================================================
// ENUMS (Typed event & status codes)
// ============================================================================

// Sound effect identifiers passed to playSound() in Component 2
typedef enum {
    SFX_MENU,     // Short click when navigating menus
    SFX_FLIP,     // Card flip sound
    SFX_TICK,     // Countdown tick during Flash Peek
    SFX_OK,       // Ascending two-tone chime on a match or profile save
    SFX_ERR,      // Low descending buzz on mismatch, warning, or abort
    SFX_MAGIC,    // Shimmer chime for Flash Peek, X-Ray, Eliminator, Random Roll
    SFX_RADAR,    // Double sonar ping for Pair Radar
    SFX_QUAKE,    // Low rumble for Grid Quake & 3D deadlock reshuffle
    SFX_START,    // 3-note fanfare when a match begins
    SFX_WIN,      // 4-note victory fanfare
    SFX_LOSE,     // 3-note descending defeat tone
    SFX_ACHIEVE   // 4-note high chime when unlocking a badge
} SoundEffect;

// Return status from handlePowerUpCode() in Component 11
typedef enum {
    POWERUP_NONE = 0,     // Input was NOT a power-up code (treat as normal card coord)
    POWERUP_HANDLED = 1,  // Input WAS a power-up (executed or warned); restart turn prompt
    POWERUP_ABORT = 2     // Player typed [0 0] inside a power-up sub-prompt to abort match
} PowerUpResult;

// ============================================================================
// CORE DATA STRUCTURES
// ============================================================================

// Holds all gameplay, grid, AI, and XP scaling settings for one difficulty tier
typedef struct {
    const char* name;        // Display name ("Easy", "Moderate", "Difficult", "Expert")
    const char* aiName;      // AI opponent label shown on the HUD
    int  totalCards;         // Total cards on the board (18, 36, 72, or 144)
    int  cols;               // Number of columns in the grid
    int  rows;               // Number of rows in the grid
    bool is3D;               // true = 2 stacked layers (Mahjong 3D), false = 2D flat
    int  reqStreak;          // Consecutive matches needed to trigger Eliminator
    int  aiForgetPct;        // % chance per turn that AI forgets each remembered card
    bool aiSmart;            // true = AI prefers flipping cards it has never seen
    int  matchXP;            // XP awarded to Player 1 per standard match
    int  elimXP;             // XP awarded when Eliminator auto-clears a pair
    int  soloBonusXP;        // Bonus XP for clearing the board in Play Alone mode
    int  winBonusXP;         // Bonus XP for winning in VS AI or 1 vs 1 mode
} DifficultyConfig;

// Persistent player profile saved to disk inside SaveEnvelope (Component 6)
typedef struct {
    char name[50];           // Player's validated display name
    int  age;                // Positive integer age
    char gender[20];         // "M", "F", or "Unspecified"
    char title[30];          // Auto-assigned title based on age bracket
    int  totalXP;            // Lifetime accumulated XP (Level = totalXP / 100 + 1)
    bool isSaved;            // true once the player has completed profile creation
    bool achievements[5];    // Unlock flags for the 5 milestone badges
    char nationality[50];    // Selected preset country or custom typed country
    int  avatar;             // Chosen pixel-art avatar index (0..4)
} PlayerProfile;

// Single high-score record stored in pairit_lb.dat
typedef struct {
    char name[50];           // Player name
    int  xp;                 // Best recorded lifetime XP
} LeaderboardEntry;

// Tracks remaining power-up charges and streak progress during an active match
typedef struct {
    int flashPeeks;          // Remaining [99 99] charges (0 in VS AI)
    int pairRadars;          // Remaining [88 88] charges
    int xraySpecs;           // Remaining [77 77] charges
    int gridQuakes;          // Remaining [66 66] charges
    int matchStreak;         // Current consecutive match count
    int eliminatorCount;     // Number of times Eliminator has fired this match (max 2)
    int reqStreak;           // Streak needed to trigger Eliminator for this difficulty
} PowerUpState;

// Represents a single card slot in the dynamically allocated 1D grid array
typedef struct {
    int  id;                 // Pair identifier (0 .. totalPairs-1); two cards share each id
    char label[10];          // Visible word printed when flipped (up to 7 chars + suffix)
    bool isFlipped;          // true if currently face-up
    bool isMatched;          // true if permanently cleared from the board
} Card;

// External read-only lookup tables (defined in 05_content_deck.c)
extern const char* GENRE_NAMES[6];
extern const char* CONTENT_POOL[NUM_GENRES][POOL_SIZE];
extern const char* ACH_NAMES[5];
extern const DifficultyConfig DIFF_CONFIG[4];

// ============================================================================
// FUNCTION PROTOTYPES (Grouped strictly by owning component)
// ============================================================================

// --- Component 2: Terminal & Audio Engine (02_terminal_audio.c) ---
void initTerminal(void);
void clearConsole(void);
void sleepMs(int ms);
void playSound(SoundEffect sfx);

// --- Component 3: Safe Input & Skippable Timers (03_safe_input.c) ---
void getLine(void);
void takeLine(char* dst, size_t n);
bool readInt(int* a);
bool readPair(int* a, int* b);
void waitEnter(void);
bool sleepOrSkip(int ms);
void waitTimer(int seconds);
void warn(const char* msg);
void prompt(const char* msg);

// --- Component 4: Telemetry Logger (04_telemetry.c) ---
void logEvent(const char* format, ...);

// --- Component 5: Content Pool & Deck Builder (05_content_deck.c) ---
void shuffleInts(int* arr, int n);
void makeLabel(char* out, int genre, int id);
bool verifyLabels(int maxPairs);
void buildDeckLabels(char (*deckLabels)[10], int totalPairs, int genreIndex);

// --- Component 6: Binary File I/O (06_file_io.c) ---
void saveProfile(const PlayerProfile* p);
bool loadProfile(PlayerProfile* p);
int  readLeaderboardFile(LeaderboardEntry* entries, int maxCount);
void writeLeaderboardFile(const LeaderboardEntry* entries, int count);

// --- Component 7: Leaderboard Logic & Hall of Fame (07_leaderboard.c) ---
bool isLeaderboardNameTaken(const char* name, const char* ownName);
void updateLeaderboard(const char* name, int xp);
void renameLeaderboardEntry(const char* oldName, const char* newName);
void viewLeaderboard(void);

// --- Component 8: Framed UI Engine & Menus (08_ui_engine.c) ---
void repeatStr(const char* s, int n);
void frameTop(void);
void frameMid(void);
void frameBot(void);
void frameLine(const char* color, const char* text);
void frameText(const char* color, const char* text);
void frameItem(const char* key, const char* text);
void rowBegin(int vis);
void rowEnd(int vis);
void printHeader(const char* subtitle);
void showHowToPlay(void);
int  runMenu(const char* title, const PlayerProfile* card, const char** items, int n,
             const char* zeroText, const char* ask);

// --- Component 9: Profile, Nationality, Pixel-Art Avatars (09_profile_system.c) ---
void setupProfile(PlayerProfile* p);
void manageProfile(PlayerProfile* p);
void showProfileCard(const PlayerProfile* pl);

// --- Component 10: Grid Engine, 3D Deadlock, AI & Renderer (10_grid_ai.c) ---
bool isValidCoord(int r, int c, int rows, int cols);
int  resolveCardIndex(const Card* grid, int r, int c, int rows, int cols, bool is3D, int posCount);
int  getAccessibleIndices(const Card* grid, bool is3D, int posCount, int* available);
bool findAccessiblePair(const Card* grid, const int* acc, int n, int* outA, int* outB);
void shuffleUnmatched(Card* grid, int total, int* aiMemory, int* tmp);
void renderBoard(const Card* grid, int totalCards, int cols, int rows, bool is3D,
                 int p1Score, int p2Score, const PowerUpState* pu, int gameMode,
                 const char* p1Name, const char* p2Name, bool isP1Turn,
                 const char* deckName, const char* diffName);
bool checkAndFix3DDeadlock(Card* grid, int totalCards, int cols, int rows, int posCount,
                           int* accessible, int* aiMemory, PowerUpState* pu, int gameMode,
                           const char* p1Name, const char* p2Name, bool isP1Turn,
                           int* p1Score, int* p2Score, const char* deckName, const char* diffName);
void executeAITurn(Card* grid, int totalCards, int cols, int rows, bool is3D, int posCount,
                   int* accessible, int* aiMemory, const DifficultyConfig* cfg,
                   const PowerUpState* pu, int gameMode, const char* p1Name, const char* p2Name,
                   bool isP1Turn, int p1Score, int p2Score, const char* deckName,
                   int* outIdx1, int* outIdx2);

// --- Component 11: Dedicated Power-Up System (11_powerups.c) ---
PowerUpResult handlePowerUpCode(int r1, int c1, PowerUpState* pu, int gameMode,
                                Card* grid, int totalCards, int cols, int rows, bool is3D, int posCount,
                                int* accessible, int* aiMemory, int p1Score, int p2Score,
                                const char* p1Name, const char* p2Name, bool isP1Turn,
                                const char* deckName, const char* diffName, PlayerProfile* player);
void executeEliminator(PowerUpState* pu, Card* grid, bool is3D, int posCount, int* accessible,
                       bool isP1Turn, int* p1Score, int* p2Score, PlayerProfile* player, int elimXP);

#endif // PAIRIT_H


================================================================================
FILE 02: 02_terminal_audio.c
================================================================================

// ============================================================================
// COMPONENT 2: Terminal & Audio Engine
//
// Strict Domain:
//   Owns ALL OS-level terminal setup, screen clearing, millisecond sleeping,
//   and sound effect playback. No other component calls Beep(), Sleep(), or
//   nanosleep() directly.
// ============================================================================
#include "01_pairit.h"

// Include platform-specific OS headers ONLY inside this module
#ifdef _WIN32
  #include <windows.h>  // SetConsoleOutputCP, GetConsoleMode, SetConsoleMode, Sleep, Beep
  #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
  #endif
#else
  #include <unistd.h>   // POSIX definitions
#endif

// ----------------------------------------------------------------------------
// initTerminal
//   Configures the console at program startup so UTF-8 box-drawing characters
//   and 256-colour ANSI escape sequences render properly on Windows.
//   (Linux and macOS terminals support UTF-8 and ANSI natively.)
// ----------------------------------------------------------------------------
void initTerminal(void) {
#ifdef _WIN32
    // Switch Windows console output code page to UTF-8 (65001)
    SetConsoleOutputCP(CP_UTF8);

    // Enable ANSI escape sequence processing on stdout
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

// ----------------------------------------------------------------------------
// clearConsole
//   Uses ANSI escape codes to clear the visible screen (\033[2J), clear the
//   scrollback buffer (\033[3J), and move the cursor to row 1, col 1 (\033[H).
// ----------------------------------------------------------------------------
void clearConsole(void) {
    printf("\033[2J\033[3J\033[H");
}

// ----------------------------------------------------------------------------
// sleepMs
//   Pauses program execution for `ms` milliseconds in a cross-platform way.
// ----------------------------------------------------------------------------
void sleepMs(int ms) {
    if (ms <= 0) return;
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    // Convert milliseconds into seconds + nanoseconds for POSIX nanosleep()
    struct timespec ts;
    ts.tv_sec  = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

// ----------------------------------------------------------------------------
// playSound
//   Plays a distinct audio cue for the given SoundEffect enum value.
//   - Windows: uses Beep(frequency_Hz, duration_ms) for melodic cues.
//   - POSIX:   emits the standard terminal bell (\a) for key gameplay events.
// ----------------------------------------------------------------------------
void playSound(SoundEffect sfx) {
#ifdef _WIN32
    switch (sfx) {
        case SFX_MENU:    Beep(600, 40); break;
        case SFX_FLIP:    Beep(520, 75); break;
        case SFX_TICK:    Beep(440, 45); break;
        case SFX_OK:      Beep(660, 90);  Beep(880, 140); break;
        case SFX_ERR:     Beep(300, 110); Beep(200, 180); break;
        case SFX_MAGIC:   Beep(880, 80);  Beep(1175, 120); break;
        case SFX_RADAR:   Beep(1050, 70); Sleep(60); Beep(1050, 110); break;
        case SFX_QUAKE:   Beep(180, 60);  Beep(240, 60);  Beep(160, 80); break;
        case SFX_START:   Beep(523, 80);  Beep(659, 80);  Beep(784, 130); break;
        case SFX_WIN:     Beep(523, 90);  Beep(659, 90);  Beep(784, 90);  Beep(1047, 220); break;
        case SFX_LOSE:    Beep(440, 140); Beep(370, 140); Beep(311, 260); break;
        case SFX_ACHIEVE: Beep(784, 75);  Beep(988, 75);  Beep(1175, 75); Beep(1568, 180); break;
    }
#else
    // Skip silent/frequent ticks on POSIX terminals to avoid bell spam
    if (sfx == SFX_MENU || sfx == SFX_TICK) return;
    printf("\a");
    fflush(stdout);
#endif
}


================================================================================
FILE 03: 03_safe_input.c
================================================================================

// ============================================================================
// COMPONENT 3: Safe Input & Skippable Timer System
//
// Strict Domain:
//   Owns ALL stdin reading, line buffering, integer/coordinate parsing,
//   non-blocking Enter-to-skip polling, user prompts, and error warnings.
//   Uses fgets() + sscanf() instead of raw scanf() to prevent infinite loops
//   when the user types letters where numbers are expected.
// ============================================================================
#include "01_pairit.h"

#ifdef _WIN32
  #include <conio.h>       // _kbhit() and _getch() for non-blocking key checks
#else
  #include <unistd.h>      // STDIN_FILENO
  #include <sys/select.h>  // select() for non-blocking stdin timeout polling
#endif

// Module-private line buffer shared by getLine() and takeLine()
static char g_line[256];

// ----------------------------------------------------------------------------
// getLine
//   Reads one full line from stdin into g_line.
//   If the user typed more than 255 characters, flushes the leftover characters
//   up to '\n' so they do not pollute the next prompt.
// ----------------------------------------------------------------------------
void getLine(void) {
    if (!fgets(g_line, sizeof g_line, stdin)) {
        // EOF reached (e.g., Ctrl+D / Ctrl+Z): reset terminal colours and exit cleanly
        printf(C_RESET "\n");
        exit(0);
    }
    if (!strchr(g_line, '\n')) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

// ----------------------------------------------------------------------------
// takeLine
//   Copies the last line read by getLine() into `dst`, stripping trailing
//   '\r' and '\n' characters and guaranteeing null-termination.
// ----------------------------------------------------------------------------
void takeLine(char* dst, size_t n) {
    size_t len = strcspn(g_line, "\r\n");
    if (len >= n) len = n - 1;
    memcpy(dst, g_line, len);
    dst[len] = '\0';
}

// Reads a single integer from stdin; returns true on valid integer input
bool readInt(int* a) {
    getLine();
    return sscanf(g_line, "%d", a) == 1;
}

// Reads two space-separated integers (e.g. "1 2"); returns true if both parsed
bool readPair(int* a, int* b) {
    getLine();
    return sscanf(g_line, "%d %d", a, b) == 2;
}

// Pauses until the user presses Enter (used on How To Play & Hall of Fame)
void waitEnter(void) {
    printf(C_DIM "  Press Enter to go back..." C_RESET);
    fflush(stdout);
    getLine();
}

// ----------------------------------------------------------------------------
// sleepOrSkip
//   Sleeps for up to `ms` milliseconds, returning true early if Enter is pressed.
//   - Windows: polls _kbhit() every 50 ms so Enter is detected immediately.
//   - POSIX:   blocks in select() on STDIN_FILENO with a timeout, then consumes
//              the line with getLine() if Enter arrived.
// ----------------------------------------------------------------------------
bool sleepOrSkip(int ms) {
#ifdef _WIN32
    int elapsed = 0;
    while (elapsed < ms) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == '\r' || ch == '\n') return true;
        }
        int step = (ms - elapsed < 50) ? (ms - elapsed) : 50;
        sleepMs(step);
        elapsed += step;
    }
    return false;
#else
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    struct timeval tv;
    tv.tv_sec  = ms / 1000;
    tv.tv_usec = (ms % 1000) * 1000;
    int ret = select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
    if (ret > 0 && FD_ISSET(STDIN_FILENO, &fds)) {
        getLine(); // Consume the Enter press so it does not leak to the next menu
        return true;
    }
    return false;
#endif
}

// ----------------------------------------------------------------------------
// waitTimer
//   Displays an in-place countdown ("Continuing in X... (Enter to skip)")
//   using carriage return (\r), then erases the line when done or skipped.
// ----------------------------------------------------------------------------
void waitTimer(int seconds) {
    for (int s = seconds; s > 0; s--) {
        printf("\r" C_DIM "  Continuing in %d... (Enter to skip) " C_RESET, s);
        fflush(stdout);
        if (sleepOrSkip(1000)) break;
    }
    printf("\r                                        \r");
    fflush(stdout);
}

// Prints a red warning banner, plays the error sound, and pauses 1 second
void warn(const char* msg) {
    playSound(SFX_ERR);
    printf(C_RED "\n  [!] %s" C_RESET "\n", msg);
    waitTimer(1);
}

// Prints a stylized yellow arrow prompt and flushes stdout immediately
void prompt(const char* msg) {
    printf("  " C_YELLOW "\xE2\x96\xB6 " C_RESET "%s", msg);
    fflush(stdout);
}


================================================================================
FILE 04: 04_telemetry.c
================================================================================

// ============================================================================
// COMPONENT 4: Telemetry Logger (Append-Only Text File)
//
// Strict Domain:
//   Owns ALL event logging to 'pairit_telemetry.txt'. Every entry is stamped
//   with the current wall-clock date/time and appended so past logs are never
//   overwritten.
// ============================================================================
#include "01_pairit.h"

#define TELEMETRY_FILE "pairit_telemetry.txt"

// ----------------------------------------------------------------------------
// logEvent
//   Variadic printf-style logger. Example:
//     logEvent("MATCH: %s scored with '%s'!", name, label);
// ----------------------------------------------------------------------------
void logEvent(const char* format, ...) {
    // Open in append mode ("a"): creates file if missing, preserves old entries
    FILE* f = fopen(TELEMETRY_FILE, "a");
    if (!f) return;

    // Step 1: Fetch current timestamp and strip trailing '\n' added by ctime()
    time_t now = time(NULL);
    char* dt = ctime(&now);
    dt[strlen(dt) - 1] = '\0';
    fprintf(f, "[%s] ", dt);

    // Step 2: Format and write the caller's message using stdarg.h
    va_list args;
    va_start(args, format);
    vfprintf(f, format, args);
    va_end(args);

    // Step 3: Terminate line and close handle to flush data to disk
    fprintf(f, "\n");
    fclose(f);
}


================================================================================
FILE 05: 05_content_deck.c
================================================================================

// ============================================================================
// COMPONENT 5: Content Pool, Difficulty Table & Dynamic Deck Builder
//
// Strict Domain:
//   Owns ALL static game content (5x25 word pool, genre names, achievement
//   names, DIFF_CONFIG table), integer shuffling, label collision checking,
//   and dynamic deck label generation.
// ============================================================================
#include "01_pairit.h"

// Human-readable deck names (indices 0..4 = standard genres, 5 = Mixed Shuffle)
const char* GENRE_NAMES[6] = {
    "Sports", "Cartoons", "Festivals", "Brands & Tech", "Food & Dining", "Mixed Shuffle"
};

// 5 genres x 25 words = 125 unique base words (each <= 7 chars to fit card cells)
const char* CONTENT_POOL[NUM_GENRES][POOL_SIZE] = {
    {"Bat", "Ball", "Football", "Basketb", "Kohli", "Dhoni", "Gill", "Ronaldo", "Messi", "DeVillr", "Gloves", "Hockey", "Basebal", "Carrom", "Striker", "Tennis", "Golf", "Rugby", "Snooker", "Chess", "Boxing", "Judo", "Karate", "Swim", "Track"},
    {"Tom", "Jerry", "Doraemo", "Shincha", "Bheem", "Motu", "Patlu", "Oggy", "MrBean", "Pokemon", "Ben10", "Hattori", "Perman", "SpongeB", "Mickey", "Donald", "Goofy", "Popeye", "Scooby", "Simba", "Mulan", "Shrek", "Woody", "Buzz", "Elsa"},
    {"Diwali", "Holi", "Eid", "Xmas", "Navratr", "Ganesh", "Rakhi", "Durga", "Onam", "Pongal", "Hallowe", "NewYear", "Baisakh", "Lohri", "Easter", "Makar", "Ramzan", "Janmash", "Bihu", "Gudi", "Ugadi", "Dussehr", "Vasant", "Chhath", "Shivrat"},
    {"Amul", "Maggi", "Britani", "ParleG", "Colgate", "Dettol", "Tata", "Google", "Apple", "Samsung", "Amazon", "Nestle", "Cadbury", "McD", "Dominos", "KFC", "Pepsi", "Coke", "Sony", "Nike", "Adidas", "Puma", "Zara", "Gucci", "Rolex"},
    {"Pizza", "Burger", "Samosa", "Biryani", "Dosa", "Idli", "Momos", "Fries", "Pasta", "IceCrem", "Jalebi", "Tacos", "Sushi", "Kebab", "Curry", "Naan", "Paneer", "Waffle", "Donut", "Cake", "Cookie", "Salad", "Soup", "Chips", "Bread"}
};

// Descriptions of the 5 unlockable badges displayed in Player Headquarters
const char* ACH_NAMES[5] = {
    "First Blood (Win a match)",
    "Earthshaker (Use Grid Quake)",
    "The Oracle (Beat Quantum AI)",
    "X-Ray Vision (Use X-Ray)",
    "Chaos Master (Play Mixed/Random Deck)"
};

// Master configuration table driving board size, 3D mode, AI intelligence, and XP
const DifficultyConfig DIFF_CONFIG[4] = {
    /* 1: Easy      */ { "Easy",      "Clunky Bot (Easy)",      18,  6,  3, false, 3, 35, false, 10, 15,  30,  50 },
    /* 2: Moderate  */ { "Moderate",  "Cyborg (Moderate)",      36,  6,  3, true,  3, 18, true,  15, 25,  60,  90 },
    /* 3: Difficult */ { "Difficult", "Neural Net (Difficult)", 72,  9,  4, true,  4,  7, true,  25, 40, 120, 160 },
    /* 4: Expert    */ { "Expert",    "Quantum AI (Expert)",   144, 12, 12, false, 5,  0, true,  40, 60, 250, 350 }
};

// ----------------------------------------------------------------------------
// shuffleInts
//   In-place Fisher-Yates shuffle. Produces a uniform random permutation of
//   `arr[0 .. n-1]` in O(n) time.
// ----------------------------------------------------------------------------
void shuffleInts(int* arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

// ----------------------------------------------------------------------------
// makeLabel
//   Maps a pair `id` in a given `genre` to a unique display string.
//   When a board needs more than 25 pairs (e.g., 36 or 72 pairs), appends a
//   distinct variant symbol (+, *, #, !, ~, ^, &) so labels never collide.
// ----------------------------------------------------------------------------
void makeLabel(char* out, int genre, int id) {
    static const char* tag[NUM_TAGS] = { "", "+", "*", "#", "!", "~", "^", "&" };
    const char* base = CONTENT_POOL[genre][id % POOL_SIZE];
    int variant = (id / POOL_SIZE) % NUM_TAGS;
    if (variant == 0) snprintf(out, 10, "%.7s", base);
    else              snprintf(out, 10, "%.6s%s", base, tag[variant]);
}

// ----------------------------------------------------------------------------
// verifyLabels
//   Startup integrity check called by main(). Verifies that all `maxPairs`
//   labels in every genre are 100% unique before the game starts.
// ----------------------------------------------------------------------------
bool verifyLabels(int maxPairs) {
    char a[10], b[10];
    for (int g = 0; g < NUM_GENRES; g++) {
        for (int i = 0; i < maxPairs; i++) {
            makeLabel(a, g, i);
            for (int j = i + 1; j < maxPairs; j++) {
                makeLabel(b, g, j);
                if (strcmp(a, b) == 0) {
                    fprintf(stderr, "Label collision in genre %d: ids %d and %d -> '%s'\n", g, i, j, a);
                    return false;
                }
            }
        }
    }
    return true;
}

// ----------------------------------------------------------------------------
// buildDeckLabels
//   Populates `deckLabels[0 .. totalPairs-1]` with freshly shuffled words for
//   the active match (either from all 125 words in Mixed mode, or from a
//   shuffled ordering of the selected genre).
// ----------------------------------------------------------------------------
void buildDeckLabels(char (*deckLabels)[10], int totalPairs, int genreIndex) {
    if (genreIndex == GENRE_MIXED) {
        // Build index list 0..124, shuffle it, and take the first `totalPairs` words
        int allIdx[TOTAL_WORDS];
        for (int i = 0; i < TOTAL_WORDS; i++) allIdx[i] = i;
        shuffleInts(allIdx, TOTAL_WORDS);
        for (int p = 0; p < totalPairs; p++) {
            int w = allIdx[p];
            snprintf(deckLabels[p], 10, "%.7s", CONTENT_POOL[w / POOL_SIZE][w % POOL_SIZE]);
        }
    } else {
        // Shuffle the 25 words of the chosen genre so smaller boards get varied words
        static const char* tag[NUM_TAGS] = { "", "+", "*", "#", "!", "~", "^", "&" };
        int order[POOL_SIZE];
        for (int i = 0; i < POOL_SIZE; i++) order[i] = i;
        shuffleInts(order, POOL_SIZE);
        for (int p = 0; p < totalPairs; p++) {
            const char* base = CONTENT_POOL[genreIndex][order[p % POOL_SIZE]];
            int variant = (p / POOL_SIZE) % NUM_TAGS;
            if (variant == 0) snprintf(deckLabels[p], 10, "%.7s", base);
            else              snprintf(deckLabels[p], 10, "%.6s%s", base, tag[variant]);
        }
    }
}


================================================================================
FILE 06: 06_file_io.c
================================================================================

// ============================================================================
// COMPONENT 6: Binary File I/O (Profile & Leaderboard Persistence)
//
// Strict Domain:
//   Owns ALL binary disk reads and writes ('pairit_save.dat' wrapped in a
//   magic-tagged, checksummed SaveEnvelope, and 'pairit_lb.dat').
//   No other component opens .dat files directly.
// ============================================================================
#include "01_pairit.h"

#define PROFILE_SAVE_FILE "pairit_save.dat"
#define LEADERBOARD_FILE  "pairit_lb.dat"
#define SAVE_MAGIC        0x50415231u   // ASCII "PAR1" magic tag to validate save files

// Binary envelope written to disk so PlayerProfile itself stays clean
typedef struct {
    unsigned int  magic;      // Must equal SAVE_MAGIC on load
    unsigned int  checksum;   // 32-bit byte sum of `profile` bytes
    PlayerProfile profile;    // Actual player profile payload
} SaveEnvelope;

// ----------------------------------------------------------------------------
// computeByteSum
//   Computes a 32-bit unsigned sum of every byte in `data[0 .. len-1]`.
//   Used to detect truncated, corrupted, or manually tampered save files.
// ----------------------------------------------------------------------------
static unsigned int computeByteSum(const void* data, size_t len) {
    const unsigned char* bytes = (const unsigned char*)data;
    unsigned int sum = 0u;
    for (size_t i = 0; i < len; i++) {
        sum += (unsigned int)bytes[i];
    }
    return sum;
}

// ----------------------------------------------------------------------------
// saveProfile
//   Wraps `*p` inside a SaveEnvelope with SAVE_MAGIC and its byte-sum checksum,
//   then writes the envelope to 'pairit_save.dat' in binary mode ("wb").
// ----------------------------------------------------------------------------
void saveProfile(const PlayerProfile* p) {
    if (!p) return;
    FILE* f = fopen(PROFILE_SAVE_FILE, "wb");
    if (!f) return;

    SaveEnvelope env;
    env.magic    = SAVE_MAGIC;
    env.profile  = *p;
    env.checksum = computeByteSum(&env.profile, sizeof(PlayerProfile));

    fwrite(&env, sizeof(SaveEnvelope), 1, f);
    fclose(f);
}

// ----------------------------------------------------------------------------
// loadProfile
//   Reads 'pairit_save.dat', verifies SAVE_MAGIC, recomputes the checksum,
//   checks numeric sanity (isSaved, totalXP >= 0, age >= 0), and enforces
//   null-termination on all strings before copying into `*p`.
//   Returns true if a valid profile was loaded, false otherwise.
// ----------------------------------------------------------------------------
bool loadProfile(PlayerProfile* p) {
    if (!p) return false;
    FILE* f = fopen(PROFILE_SAVE_FILE, "rb");
    if (!f) return false;

    SaveEnvelope env;
    size_t r = fread(&env, sizeof(SaveEnvelope), 1, f);
    fclose(f);

    // Reject incomplete reads, wrong magic tag, or checksum mismatch
    if (r != 1 || env.magic != SAVE_MAGIC) return false;
    if (env.checksum != computeByteSum(&env.profile, sizeof(PlayerProfile))) return false;
    if (!env.profile.isSaved || env.profile.totalXP < 0 || env.profile.age < 0) return false;

    // Guarantee every fixed-size string buffer is safely null-terminated
    env.profile.name[sizeof(env.profile.name) - 1]               = '\0';
    env.profile.gender[sizeof(env.profile.gender) - 1]           = '\0';
    env.profile.title[sizeof(env.profile.title) - 1]             = '\0';
    env.profile.nationality[sizeof(env.profile.nationality) - 1] = '\0';

    *p = env.profile;
    return true;
}

// ----------------------------------------------------------------------------
// readLeaderboardFile / writeLeaderboardFile
//   Low-level binary I/O helpers for 'pairit_lb.dat' used by Component 7.
// ----------------------------------------------------------------------------
int readLeaderboardFile(LeaderboardEntry* entries, int maxCount) {
    if (!entries || maxCount <= 0) return 0;
    FILE* f = fopen(LEADERBOARD_FILE, "rb");
    if (!f) return 0;
    int count = (int)fread(entries, sizeof(LeaderboardEntry), (size_t)maxCount, f);
    fclose(f);
    return count;
}

void writeLeaderboardFile(const LeaderboardEntry* entries, int count) {
    if (!entries || count < 0) return;
    FILE* f = fopen(LEADERBOARD_FILE, "wb");
    if (!f) return;
    fwrite(entries, sizeof(LeaderboardEntry), (size_t)count, f);
    fclose(f);
}


================================================================================
FILE 07: 07_leaderboard.c
================================================================================

// ============================================================================
// COMPONENT 7: Leaderboard & Sorting Engine (Hall of Fame)
//
// Strict Domain:
//   Owns leaderboard ranking logic, descending XP sorting, duplicate-name
//   queries, profile-rename merging, and the Hall of Fame display screen.
//   Delegates all binary disk I/O to Component 6.
// ============================================================================
#include "01_pairit.h"

// Case-insensitive string comparison ("Kush" == "kush")
static bool lbEqualsIgnoreCase(const char* a, const char* b) {
    for (; *a && *b; a++, b++) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return false;
    }
    return *a == *b;
}

// Sorts leaderboard entries in descending order by XP (highest XP first)
static void sortLeaderboard(LeaderboardEntry* entries, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (entries[j].xp > entries[i].xp) {
                LeaderboardEntry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

// ----------------------------------------------------------------------------
// isLeaderboardNameTaken
//   Returns true if `name` already belongs to a DIFFERENT player in the Hall
//   of Fame. `ownName` is the caller's current name (allowed when editing).
// ----------------------------------------------------------------------------
bool isLeaderboardNameTaken(const char* name, const char* ownName) {
    LeaderboardEntry entries[LB_MAX];
    int count = readLeaderboardFile(entries, LB_MAX);
    for (int i = 0; i < count; i++) {
        if (lbEqualsIgnoreCase(entries[i].name, name) &&
            !lbEqualsIgnoreCase(entries[i].name, ownName)) {
            return true;
        }
    }
    return false;
}

// ----------------------------------------------------------------------------
// updateLeaderboard
//   Inserts a new player or updates an existing player's XP (only if higher),
//   re-sorts the board descending, and saves via Component 6.
// ----------------------------------------------------------------------------
void updateLeaderboard(const char* name, int xp) {
    LeaderboardEntry entries[LB_MAX];
    int count = readLeaderboardFile(entries, LB_MAX);

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            if (xp > entries[i].xp) entries[i].xp = xp;
            found = true;
            break;
        }
    }

    if (!found && count < LB_MAX) {
        snprintf(entries[count].name, sizeof entries[count].name, "%s", name);
        entries[count].xp = xp;
        count++;
    }

    sortLeaderboard(entries, count);
    writeLeaderboardFile(entries, count);
}

// ----------------------------------------------------------------------------
// renameLeaderboardEntry
//   Syncs the Hall of Fame when a player edits their profile name.
//   If `newName` already exists, merges both records and keeps the higher XP.
// ----------------------------------------------------------------------------
void renameLeaderboardEntry(const char* oldName, const char* newName) {
    LeaderboardEntry entries[LB_MAX];
    int count = readLeaderboardFile(entries, LB_MAX);
    if (count == 0) return;

    int oi = -1, ni = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].name, oldName) == 0) oi = i;
        if (strcmp(entries[i].name, newName) == 0) ni = i;
    }
    if (oi < 0) return;  // Old name was never ranked; nothing to update

    if (ni >= 0 && ni != oi) {
        // Merge duplicate into newName, keeping the higher XP
        if (entries[oi].xp > entries[ni].xp) entries[ni].xp = entries[oi].xp;
        entries[oi] = entries[count - 1];
        count--;
    } else {
        snprintf(entries[oi].name, sizeof entries[oi].name, "%s", newName);
    }

    sortLeaderboard(entries, count);
    writeLeaderboardFile(entries, count);
}

// ----------------------------------------------------------------------------
// viewLeaderboard
//   Displays the Top 5 ranked players with Gold, Silver, Bronze, and Cyan hues.
// ----------------------------------------------------------------------------
void viewLeaderboard(void) {
    printHeader("HALL OF FAME");
    LeaderboardEntry entries[5];
    int count = readLeaderboardFile(entries, 5);

    frameTop();
    if (count == 0) {
        frameLine(C_DIM, "No Legends Have Risen Yet.");
    } else {
        char buf[80];
        for (int i = 0; i < count; i++) {
            snprintf(buf, sizeof buf, "#%d | %-20.20s | XP: %d", i + 1, entries[i].name, entries[i].xp);
            if (i == 0)      frameLine(C_YELLOW, buf);   // 1st place (Gold)
            else if (i == 1) frameLine(C_WHITE, buf);    // 2nd place (Silver)
            else if (i == 2) frameLine(C_MAGENTA, buf);  // 3rd place (Bronze)
            else             frameLine(C_CYAN, buf);     // 4th & 5th place
        }
    }
    frameBot();
    printf("\n");
    waitEnter();
}


================================================================================
FILE 08: 08_ui_engine.c
================================================================================

// ============================================================================
// COMPONENT 8: Framed UI Engine (UTF-8 Borders, Logo, Menus & How To Play)
//
// Strict Domain:
//   Owns ALL box-drawing primitives, the gradient ASCII logo, reusable menu
//   rendering (runMenu), and the static How To Play rules screen.
// ============================================================================
#include "01_pairit.h"

// 5-row ASCII art banner for the PAIRIT title header
static const char* LOGO[5] = {
    " ____  "  "    _    "  " ___ "  " ____  "  " ___ "  " _____ ",
    "|  _ \\ " "   / \\   " "|_ _|"  "|  _ \\ " "|_ _|"  "|_   _|",
    "| |_) |"  "  / _ \\  " " | | "  "| |_) |"  " | | "  "  | |  ",
    "|  __/ "  " / ___ \\ " " | | "  "|  _ < "  " | | "  "  | |  ",
    "|_|    "  "/_/   \\_\\" "|___|"  "|_| \\_\\" "|___|"  "  |_|  "
};

// Prints string `s` repeated `n` times (used for horizontal border lines)
void repeatStr(const char* s, int n) {
    for (int i = 0; i < n; i++) fputs(s, stdout);
}

// Double-line UTF-8 box borders: top (╔═╗), middle divider (╠═╣), bottom (╚═╝)
void frameTop(void) {
    printf(C_CYAN "  \xE2\x95\x94");
    repeatStr("\xE2\x95\x90", FRAME_W);
    printf("\xE2\x95\x97\n" C_RESET);
}

void frameMid(void) {
    printf(C_CYAN "  \xE2\x95\xA0");
    repeatStr("\xE2\x95\x90", FRAME_W);
    printf("\xE2\x95\xA3\n" C_RESET);
}

void frameBot(void) {
    printf(C_CYAN "  \xE2\x95\x9A");
    repeatStr("\xE2\x95\x90", FRAME_W);
    printf("\xE2\x95\x9D\n" C_RESET);
}

// Prints `text` horizontally centered inside the ║ ... ║ frame
void frameLine(const char* color, const char* text) {
    int len = (int)strlen(text);
    if (len > FRAME_W) len = FRAME_W;
    int left = (FRAME_W - len) / 2;
    int right = FRAME_W - len - left;
    printf(C_CYAN "  \xE2\x95\x91" C_RESET "%*s%s%.*s" C_RESET "%*s" C_CYAN "\xE2\x95\x91\n" C_RESET,
           left, "", color, len, text, right, "");
}

// Prints `text` left-aligned with 2 spaces of left padding inside the frame
void frameText(const char* color, const char* text) {
    int len = (int)strlen(text);
    if (len > FRAME_W - 2) len = FRAME_W - 2;
    printf(C_CYAN "  \xE2\x95\x91" C_RESET "  %s%.*s" C_RESET "%*s" C_CYAN "\xE2\x95\x91\n" C_RESET,
           color, len, text, FRAME_W - 2 - len, "");
}

// Prints a numbered menu row such as: ║   [1] Play vs AI   ║
void frameItem(const char* key, const char* text) {
    int w = FRAME_W - 6 - (int)strlen(key);
    printf(C_CYAN "  \xE2\x95\x91" C_RESET "   " C_YELLOW "[%s]" C_RESET " %-*.*s" C_CYAN "\xE2\x95\x91\n" C_RESET,
           key, w, w, text);
}

// Opens / closes a centered custom-content row (used by Component 9 for pixel-art avatars)
void rowBegin(int vis) {
    printf(C_CYAN "  \xE2\x95\x91" C_RESET "%*s", (FRAME_W - vis) / 2, "");
}

void rowEnd(int vis) {
    printf(C_RESET "%*s" C_CYAN "\xE2\x95\x91\n" C_RESET, FRAME_W - vis - (FRAME_W - vis) / 2, "");
}

// Clears the terminal and prints the gradient PAIRIT logo + screen subtitle
void printHeader(const char* subtitle) {
    static const char* logoCols[5] = { FG(51), FG(45), FG(39), FG(33), FG(27) };
    clearConsole();
    printf("\n");
    frameTop();
    for (int i = 0; i < 5; i++) frameLine(logoCols[i], LOGO[i]);
    frameLine(C_WHITE, "~ The Ultimate Memory Game ~");
    frameMid();
    char buf[80];
    snprintf(buf, sizeof buf, ">>> %s <<<", subtitle);
    frameLine(C_YELLOW, buf);
    frameBot();
}

// Displays the complete game manual (basics, XP tiers, 3D mode, power-ups, Eliminator)
void showHowToPlay(void) {
    printHeader("HOW TO PLAY");
    frameTop();
    frameText(C_YELLOW,  ">>> THE BASICS <<<");
    frameText(C_WHITE,   "Match pairs of cards. Type coordinates (e.g. '1 2')");
    frameText(C_WHITE,   "to flip a card. Press Enter anytime to skip timers.");
    frameMid();
    frameText(C_YELLOW,  ">>> DIFFICULTY & XP REWARDS <<<");
    frameText(C_WHITE,   "Easy: +10/match (+50 win) | Moderate: +15 (+90)");
    frameText(C_WHITE,   "Difficult: +25 (+160)     | Expert: +40 (+350)");
    frameMid();
    frameText(C_YELLOW,  ">>> 3D MAHJONG MODE <<<");
    frameText(C_WHITE,   "Cards are stacked! Clear the TOP layer to unlock");
    frameText(C_WHITE,   "the BOTTOM layer hidden underneath.");
    frameMid();
    frameText(C_YELLOW,  ">>> POWER-UPS (Type the code instead of row/col) <<<");
    frameText(C_MAGENTA, "[99 99] Flash Peek: View all unlocked cards for 5s");
    frameText(C_CYAN,    "[88 88] Pair Radar: Hints at match location");
    frameText(C_GREEN,   "[77 77] X-Ray: See what's buried underneath");
    frameText(C_RED,     "[66 66] Grid Quake: Shuffles the board");
    frameMid();
    frameText(C_YELLOW,  ">>> ELIMINATOR (PASSIVE STREAK ABILITY) <<<");
    frameText(C_WHITE,   "Match pairs in a row to fill the streak meter:");
    frameText(C_WHITE,   "Easy/Mod: 3 | Difficult: 4 | Expert: 5 in a row.");
    frameText(C_GREEN,   "Auto-clears 1 unlocked pair + bonus XP (2x/game)!");
    frameBot();
    printf("\n");
    waitEnter();
}

// ----------------------------------------------------------------------------
// runMenu
//   Reusable menu loop: draws the header, optional profile card, numbered
//   options 1..n, and universal [0] Go Back/Exit option. Loops until a valid
//   choice in [0..n] is entered, plays SFX_MENU, and returns the choice.
// ----------------------------------------------------------------------------
int runMenu(const char* title, const PlayerProfile* card, const char** items, int n,
            const char* zeroText, const char* ask) {
    int choice;
    for (;;) {
        printHeader(title);
        if (card) showProfileCard(card);
        frameTop();
        for (int i = 0; i < n; i++) {
            char key[12];
            snprintf(key, sizeof key, "%d", i + 1);
            frameItem(key, items[i]);
        }
        frameItem("0", zeroText);
        frameBot();
        prompt(ask);
        if (!readInt(&choice)) continue;
        if (choice >= 0 && choice <= n) {
            playSound(SFX_MENU);
            return choice;
        }
    }
}


================================================================================
FILE 09: 09_profile_system.c
================================================================================

// ============================================================================
// COMPONENT 9: Profile Creation, Nationality, Pixel-Art Avatars & Badges
//
// Strict Domain:
//   Owns player profile UX, name/age/gender/country validation, the 10-country
//   + custom nationality picker, 5 built-in 12x12 UTF-8 half-block pixel-art
//   avatars, Player Headquarters dossier, and the dashboard profile card.
//   Delegates disk persistence to Component 6 and LB checks to Component 7.
// ============================================================================
#include "01_pairit.h"

// Preset countries shown in the nationality menu (option 11 = custom "Other")
static const char* COUNTRY_NAMES[NUM_COUNTRIES] = {
    "India", "United States", "United Kingdom", "Canada", "Australia",
    "Germany", "France", "Japan", "Brazil", "South Africa"
};

static const char* AVATAR_NAMES[NUM_AVATARS] = { "Knight", "Robot", "Cat", "Ninja", "Astro" };

// 12x12 pixel-art sprite maps. '.' = transparent; letters map to 256-colour codes.
static const char* const AVATAR_PIX[NUM_AVATARS][AV_H] = {
    { ".....RR.....","....RRRR....","...LLLLLL...","..LWWLLLLE..","..LEEEEEEL..","..LSKEEKSL..",
      "..LSSEESSL..","..LSSssSSL..","...LLSSLL...","..EEEEEEEE..",".LLLLLLLLLL.",".LLLLRRLLLL." },
    { ".....RR.....","......E.....","..LLLLLLLL..",".LEEEEEEEEL.",".LECCEECCEL.",".LECCEECCEL.",
      ".LEEEEEEEEL.",".LEKKKKKKEL.",".LEKWKWKWEL.","..LLLLLLLL..","....eeee....","..BBBBBBBB.." },
    { ".O........O.",".OO......OO.",".OMO....OMO.",".OONOOOONOO.","OOOOOOOOOOOO","OOGGOOOOGGOO",
      "OOGKOOOOGKOO","OOOOOMMOOOOO","WWOOOKKOOOWW",".OOOOOOOOOO.","..OOOOOOOO..","...RRRRRR..." },
    { "...KKKKKK...","..KKeeKKKK..",".KKKKKKKKKK.",".RRRRRRRRRR.",".KKKKKKKKKK.",".KSSSSSSSSK.",
      ".KSWKSSKWSK.",".KSSSSSSSSK.",".KKKKKKKKKK.",".KKKKKKKKKK.","..KKKKKKKK..","..eeeeeeee.." },
    { "...LLLLLL...","..LWWWWWWL..",".LWBBBBBBWL.",".LWBCCBBBWL.",".LWBCBBBBWL.",".LWBBBBBBWL.",
      ".LWWBBBBWWL.","..LWWWWWWL..","..OOOOOOOO..",".OOOOOOOOOO.",".OOORYYROOO.",".OOOOOOOOOO." }
};

// Maps a sprite character to its ANSI 256-colour index (-1 = transparent)
static int avatarColour(char c) {
    static const char keys[] = "KWSRBCPpYOGEeLNMs";
    static const int  vals[] = { 16,231,223,196,33,51,99,55,226,208,46,245,238,253,130,213,180 };
    for (int i = 0; keys[i]; i++) if (keys[i] == c) return vals[i];
    return -1;
}

// Renders ONE terminal row (= 2 vertical pixel rows) using UTF-8 half-block glyphs
static void avatarRow(int id, int row, int scale) {
    if (id < 0 || id >= NUM_AVATARS) id = 0;
    for (int x = 0; x < AV_W * scale; x++) {
        int t = avatarColour(AVATAR_PIX[id][(row * 2) / scale][x / scale]);
        int b = avatarColour(AVATAR_PIX[id][(row * 2 + 1) / scale][x / scale]);
        if (t < 0 && b < 0) printf(" ");                                                   // Both transparent
        else if (t == b)    printf("\033[38;5;%dm\xE2\x96\x88" C_RESET, t);                // Full block █
        else if (b < 0)     printf("\033[38;5;%dm\xE2\x96\x80" C_RESET, t);                // Upper half ▀
        else if (t < 0)     printf("\033[38;5;%dm\xE2\x96\x84" C_RESET, b);                // Lower half ▄
        else                printf("\033[38;5;%dm\033[48;5;%dm\xE2\x96\x80" C_RESET, t, b);// Dual-colour ▀
    }
}

// Draws a complete avatar centered inside the UI frame (scale 1 = 12x6, scale 2 = 24x12)
static void frameAvatar(int id, int scale) {
    int vis = AV_W * scale;
    for (int r = 0; r < AV_H * scale / 2; r++) {
        rowBegin(vis);
        avatarRow(id, r, scale);
        rowEnd(vis);
    }
}

// Prints "[n] Name" centered underneath a 12-column avatar in the selection gallery
static void avatarLabel(int idx) {
    char lab[24];
    snprintf(lab, sizeof lab, "[%d] %s", idx + 1, AVATAR_NAMES[idx]);
    int len = (int)strlen(lab), l = (AV_W - len) / 2;
    printf("%*s" C_YELLOW "%s" C_RESET "%*s", l, "", lab, AV_W - len - l, "");
}

// Removes leading and trailing whitespace in-place
static void trimStr(char* s) {
    size_t len = strlen(s), start = 0;
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start) memmove(s, s + start, strlen(s + start) + 1);
}

// Name rule: 2-20 chars, starts with a letter; letters, digits, space, - _ ' only
static bool isValidName(const char* s) {
    size_t len = strlen(s);
    if (len < 2 || len > 20 || !isalpha((unsigned char)s[0])) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!isalnum(c) && !strchr(" -_'", c)) return false;
    }
    return true;
}

// Country rule: 2-30 chars, at least 2 letters; letters, space, - ' . only
static bool isValidCountry(const char* s) {
    size_t len = strlen(s);
    int letters = 0;
    if (len < 2 || len > 30) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (isalpha(c)) letters++;
        else if (!strchr(" -'.", c)) return false;
    }
    return letters >= 2;
}

// Title-cases each word ("new zealand" -> "New Zealand")
static void capitaliseWords(char* s) {
    for (size_t i = 0; s[i]; i++)
        if (i == 0 || s[i - 1] == ' ' || s[i - 1] == '-')
            s[i] = (char)toupper((unsigned char)s[i]);
}

// Mandatory nationality selector: 10 preset countries + validated custom "Other"
static void chooseNationality(char* out, size_t n) {
    int pick = 0;
    for (;;) {
        printHeader("SELECT NATIONALITY");
        frameTop();
        for (int i = 0; i < NUM_COUNTRIES; i++) {
            char key[12];
            snprintf(key, sizeof key, "%d", i + 1);
            frameItem(key, COUNTRY_NAMES[i]);
        }
        frameItem("11", "Other (you will type your country)");
        frameBot();
        prompt("Select nationality (1-11): ");
        if (readInt(&pick) && pick >= 1 && pick <= NUM_COUNTRIES + 1) break;
        warn("Invalid choice. Nationality is required - pick 1 to 11.");
    }
    if (pick <= NUM_COUNTRIES) {
        snprintf(out, n, "%s", COUNTRY_NAMES[pick - 1]);
        return;
    }

    char line[100];
    for (;;) {
        printf("\n  Enter your country name (required): ");
        fflush(stdout);
        getLine();
        takeLine(line, sizeof line);
        trimStr(line);
        if (isValidCountry(line)) {
            capitaliseWords(line);
            snprintf(out, n, "%s", line);
            return;
        }
        playSound(SFX_ERR);
        printf(C_RED "  [!] Country name is compulsory: 2-30 letters (spaces, - ' . allowed).\n" C_RESET);
    }
}

// Displays all 5 avatars in a 3+2 gallery and returns chosen index (0..4)
static int chooseAvatar(void) {
    for (;;) {
        printHeader("CHOOSE YOUR AVATAR");
        frameTop();
        for (int grp = 0; grp < 2; grp++) {
            int first = grp * 3, n = (grp == 0) ? 3 : NUM_AVATARS - 3;
            int vis = n * AV_W + (n - 1) * 4;
            frameText(C_RESET, "");
            for (int r = 0; r < AV_H / 2; r++) {
                rowBegin(vis);
                for (int k = 0; k < n; k++) {
                    if (k) printf("    ");
                    avatarRow(first + k, r, 1);
                }
                rowEnd(vis);
            }
            rowBegin(vis);
            for (int k = 0; k < n; k++) {
                if (k) printf("    ");
                avatarLabel(first + k);
            }
            rowEnd(vis);
        }
        frameText(C_RESET, "");
        frameBot();
        prompt("Enter avatar number (1-5): ");
        int c;
        if (readInt(&c) && c >= 1 && c <= NUM_AVATARS) return c - 1;
        warn("Invalid avatar. You must pick a number from 1 to 5.");
    }
}

// ----------------------------------------------------------------------------
// setupProfile
//   Creates a new profile or edits an existing one while preserving lifetime
//   XP and unlocked achievements. Syncs leaderboard renames automatically.
// ----------------------------------------------------------------------------
void setupProfile(PlayerProfile* p) {
    printHeader("PROFILE CREATION");
    printf("\n");

    // Preserve existing progress if the player is editing their profile
    bool wasSaved = p->isSaved;
    char oldName[50];
    snprintf(oldName, sizeof oldName, "%s", p->name);
    int preservedXP = wasSaved ? p->totalXP : 0;
    bool tempAch[5];
    for (int i = 0; i < 5; i++) tempAch[i] = wasSaved ? p->achievements[i] : false;

    // Step 1: Validated unique player name
    char nameInput[100];
    for (;;) {
        printf("  Enter Name (2-20 chars, start with a letter): ");
        fflush(stdout);
        getLine();
        takeLine(nameInput, sizeof nameInput);
        trimStr(nameInput);
        if (isValidName(nameInput)) {
            if (isLeaderboardNameTaken(nameInput, wasSaved ? oldName : "")) {
                playSound(SFX_ERR);
                printf(C_RED "  [!] That name is already taken by another player. Choose a different one.\n" C_RESET);
                continue;
            }
            snprintf(p->name, sizeof p->name, "%.49s", nameInput);
            break;
        }
        playSound(SFX_ERR);
        printf(C_RED "  [!] Invalid name. Use 2-20 characters, start with a letter;\n"
                     "      only letters, digits, spaces, - _ ' are allowed.\n" C_RESET);
    }

    // Step 2: Validated positive integer age (1..3 digits)
    char ageInput[50];
    for (;;) {
        printf("  Enter Age: ");
        fflush(stdout);
        getLine();
        takeLine(ageInput, sizeof ageInput);
        size_t len = strlen(ageInput);
        bool ok = (len > 0 && len <= 3);
        for (size_t i = 0; ok && i < len; i++)
            if (!isdigit((unsigned char)ageInput[i])) ok = false;
        if (ok && (p->age = atoi(ageInput)) > 0) break;
        playSound(SFX_ERR);
        printf(C_RED "  [!] Invalid input. Age must be a positive whole number.\n" C_RESET);
    }

    // Step 3: Validated gender (M / F / U)
    for (;;) {
        printf("  Enter Gender (M / F / U): ");
        fflush(stdout);
        getLine();
        takeLine(p->gender, sizeof p->gender);
        if (!strcmp(p->gender, "M") || !strcmp(p->gender, "m")) { strcpy(p->gender, "M"); break; }
        if (!strcmp(p->gender, "F") || !strcmp(p->gender, "f")) { strcpy(p->gender, "F"); break; }
        if (!strcmp(p->gender, "U") || !strcmp(p->gender, "u") ||
            !strcmp(p->gender, "Unspecified") || !strcmp(p->gender, "unspecified")) {
            strcpy(p->gender, "Unspecified");
            break;
        }
        playSound(SFX_ERR);
        printf(C_RED "  [!] Invalid input. Please enter M, F, or U.\n" C_RESET);
    }

    // Step 4: Mandatory nationality and pixel-art avatar selection
    chooseNationality(p->nationality, sizeof p->nationality);
    p->avatar = chooseAvatar();

    // Step 5: Assign dynamic title based on age bracket
    if (p->age < 18)       strcpy(p->title, "The Prodigy");
    else if (p->age <= 25) strcpy(p->title, "The Challenger");
    else                   strcpy(p->title, "The Mastermind");

    p->totalXP = preservedXP;
    p->isSaved = true;
    for (int i = 0; i < 5; i++) p->achievements[i] = tempAch[i];

    // Save to disk and update leaderboard if the player renamed themselves
    saveProfile(p);
    if (wasSaved && strcmp(oldName, p->name) != 0) {
        renameLeaderboardEntry(oldName, p->name);
    }

    // Display magnified 2x avatar confirmation card
    playSound(SFX_OK);
    printHeader("PROFILE CREATED");
    frameTop();
    frameText(C_RESET, "");
    frameAvatar(p->avatar, 2);
    frameText(C_RESET, "");
    frameLine(C_WHITE, p->name);
    frameLine(C_YELLOW, p->nationality);
    frameLine(C_CYAN, p->title);
    frameBot();
    printf(C_GREEN "\n  Profile saved! Welcome, %s!\n\n" C_RESET, p->title);
    waitTimer(3);
}

// ----------------------------------------------------------------------------
// manageProfile
//   Player Headquarters screen: displays dossier, 1x avatar, unlocked badges,
//   and options to edit profile details or go back.
// ----------------------------------------------------------------------------
void manageProfile(PlayerProfile* p) {
    if (!p->isSaved || p->nationality[0] == '\0') {
        setupProfile(p);
        return;
    }
    for (;;) {
        printHeader("PLAYER HEADQUARTERS");
        frameTop();
        frameText(C_YELLOW, ">>> CURRENT DOSSIER <<<");
        char buf[100];
        snprintf(buf, sizeof buf, "Name: %s", p->name);                  frameText(C_WHITE, buf);
        snprintf(buf, sizeof buf, "Age/Gender: %d / %s", p->age, p->gender); frameText(C_WHITE, buf);
        snprintf(buf, sizeof buf, "Title: %s", p->title);                frameText(C_CYAN, buf);
        snprintf(buf, sizeof buf, "Lifetime XP: %d", p->totalXP);        frameText(C_GREEN, buf);
        snprintf(buf, sizeof buf, "Nationality: %.30s", p->nationality); frameText(C_WHITE, buf);

        frameMid();
        snprintf(buf, sizeof buf, ">>> AVATAR: %s <<<",
                 AVATAR_NAMES[(p->avatar >= 0 && p->avatar < NUM_AVATARS) ? p->avatar : 0]);
        frameText(C_YELLOW, buf);
        frameAvatar(p->avatar, 1);

        frameMid();
        frameText(C_YELLOW, ">>> UNLOCKED BADGES <<<");
        bool hasAny = false;
        for (int i = 0; i < 5; i++) {
            if (p->achievements[i]) {
                snprintf(buf, sizeof buf, "[X] %s", ACH_NAMES[i]);
                frameText(C_MAGENTA, buf);
                hasAny = true;
            }
        }
        if (!hasAny) frameText(C_DIM, "No badges earned yet. Keep playing!");

        frameMid();
        frameItem("1", "Edit Profile Details");
        frameItem("0", "Go Back");
        frameBot();
        prompt("Select an option: ");

        int choice;
        if (!readInt(&choice)) continue;
        if (choice == 0) { playSound(SFX_MENU); break; }
        if (choice == 1) { playSound(SFX_MENU); setupProfile(p); }
    }
}

// ----------------------------------------------------------------------------
// showProfileCard
//   Renders the compact player summary + 10-segment XP progress bar on the
//   Main Dashboard.
// ----------------------------------------------------------------------------
void showProfileCard(const PlayerProfile* pl) {
    char l1[96], l2[96], l3[96], bar[11];
    int fill = (pl->totalXP % 100) / 10; // 1 '#' per 10 XP toward next level
    for (int i = 0; i < 10; i++) bar[i] = (i < fill) ? '#' : '-';
    bar[10] = '\0';

    frameTop();
    if (pl->isSaved) {
        snprintf(l1, sizeof l1, "Player : %.20s  (Age %d, %c)", pl->name, pl->age, pl->gender[0]);
        snprintf(l2, sizeof l2, "Title  : %.24s", pl->title);
        snprintf(l3, sizeof l3, "Lv %d [%s] %d/100 XP  (Total %d)",
                 pl->totalXP / 100 + 1, bar, pl->totalXP % 100, pl->totalXP);
        frameText(C_WHITE, l1);
        frameText(C_WHITE, l2);
        frameText(C_YELLOW, l3);
    } else {
        frameLine(C_RED, "NO PROFILE DETECTED - PRESS [1] TO CREATE ONE");
    }
    frameBot();
}


================================================================================
FILE 10: 10_grid_ai.c
================================================================================

// ============================================================================
// COMPONENT 10: 2D/3D Grid Engine, Deadlock Recovery, AI Brain & Renderer
//
// Strict Domain:
//   Owns ALL board geometry, coordinate resolution, 3D Mahjong stacking rules,
//   automatic 3D deadlock detection/recovery, AI turn decision-making, and
//   HUD/grid rendering.
// ============================================================================
#include "01_pairit.h"

#define CELL_W  9    // Visual width of one card cell in characters
#define PANEL_W 76   // Width of the top HUD divider bar

// Centers string `s` inside a fixed width `w` padded with spaces
static void centerText(char* out, const char* s, int w) {
    int len = (int)strlen(s);
    if (len > w) len = w;
    int left = (w - len) / 2;
    memset(out, ' ', (size_t)w);
    memcpy(out + left, s, (size_t)len);
    out[w] = '\0';
}

// Formats line 0 (card face/label) or line 1 (3D shadow/layer indicator) of a cell
static void buildCell(char* out, size_t n, const Card* grid, int pos, bool is3D, int posCount, int line) {
    char nm[CELL_W + 1];
    if (is3D) {
        // In 3D mode, top layer sits at [pos + posCount] and bottom layer at [pos]
        int top = pos + posCount, bot = pos;
        if (!grid[top].isMatched) {
            if (line == 0) {
                if (grid[top].isFlipped) {
                    centerText(nm, grid[top].label, CELL_W);
                    snprintf(out, n, TOP_OPEN C_BOLD "%s" C_RESET, nm);
                } else {
                    snprintf(out, n, TOP_HIDDEN C_BOLD " \xE2\x96\xB2  ?  \xE2\x96\xB2 " C_RESET);
                }
            } else {
                snprintf(out, n, TOP_SHADOW " \xE2\x96\x92\xE2\x96\x92\xE2\x96\x92\xE2\x96\x92\xE2\x96\x92\xE2\x96\x92\xE2\x96\x92 " C_RESET);
            }
        } else if (!grid[bot].isMatched) {
            if (line == 0) {
                if (grid[bot].isFlipped) {
                    centerText(nm, grid[bot].label, CELL_W);
                    snprintf(out, n, BOT_OPEN C_BOLD "%s" C_RESET, nm);
                } else {
                    snprintf(out, n, BOT_HIDDEN C_BOLD " \xE2\x96\xA0  ?  \xE2\x96\xA0 " C_RESET);
                }
            } else {
                snprintf(out, n, BOT_SHADOW "  layer 1" C_RESET);
            }
        } else {
            snprintf(out, n, "         "); // Both layers cleared
        }
        return;
    }

    // 2D flat mode rendering
    if (grid[pos].isMatched) {
        snprintf(out, n, "         ");
    } else if (grid[pos].isFlipped) {
        if (line == 0) {
            centerText(nm, grid[pos].label, CELL_W);
            snprintf(out, n, FLAT_OPEN C_BOLD "%s" C_RESET, nm);
        } else {
            snprintf(out, n, FLAT_OPEN "         " C_RESET);
        }
    } else {
        if (line == 0) snprintf(out, n, FLAT_HIDDEN C_BOLD " \xE2\x97\x86  ?  \xE2\x97\x86 " C_RESET);
        else           snprintf(out, n, FLAT_HIDDEN "         " C_RESET);
    }
}

// Checks whether 1-based (r, c) lies within [1..rows] x [1..cols]
bool isValidCoord(int r, int c, int rows, int cols) {
    return (r >= 1 && r <= rows && c >= 1 && c <= cols);
}

// ----------------------------------------------------------------------------
// resolveCardIndex
//   Converts 1-based (r, c) into the active 1D grid index.
//   Returns: >= 0 for valid card, -1 for out-of-bounds, -2 for empty slot.
// ----------------------------------------------------------------------------
int resolveCardIndex(const Card* grid, int r, int c, int rows, int cols, bool is3D, int posCount) {
    if (!isValidCoord(r, c, rows, cols)) return -1;
    int pos = (r - 1) * cols + (c - 1);
    if (is3D) {
        if (!grid[pos + posCount].isMatched) return pos + posCount;
        return !grid[pos].isMatched ? pos : -2;
    }
    return !grid[pos].isMatched ? pos : -2;
}

// Collects all currently playable (unmatched and uncovered) card indices
int getAccessibleIndices(const Card* grid, bool is3D, int posCount, int* available) {
    int count = 0;
    for (int p = 0; p < posCount; p++) {
        if (is3D) {
            int top = p + posCount, bot = p;
            if (!grid[top].isMatched)      available[count++] = top;
            else if (!grid[bot].isMatched) available[count++] = bot;
        } else if (!grid[p].isMatched) {
            available[count++] = p;
        }
    }
    return count;
}

// Searches `acc[0 .. n-1]` for any two accessible cards sharing the same pair id
bool findAccessiblePair(const Card* grid, const int* acc, int n, int* outA, int* outB) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (grid[acc[i]].id == grid[acc[j]].id) {
                if (outA) *outA = acc[i];
                if (outB) *outB = acc[j];
                return true;
            }
        }
    }
    return false;
}

// Shuffles all unmatched cards in-place and wipes AI memory (Grid Quake & deadlock fix)
void shuffleUnmatched(Card* grid, int total, int* aiMemory, int* tmp) {
    int um = 0;
    for (int i = 0; i < total; i++) {
        if (!grid[i].isMatched) tmp[um++] = i;
    }
    for (int i = um - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int a = tmp[i], b = tmp[j];
        int tid = grid[a].id;
        grid[a].id = grid[b].id;
        grid[b].id = tid;
        char tl[10];
        memcpy(tl, grid[a].label, 10);
        memcpy(grid[a].label, grid[b].label, 10);
        memcpy(grid[b].label, tl, 10);
    }
    for (int i = 0; i < total; i++) aiMemory[i] = -1;
}

// AI helper: picks a random accessible card, optionally preferring unseen cards
static int aiPickRandom(const int* acc, int n, const int* memory, int exclude, bool preferUnseen) {
    int cand[256], cn = 0;
    if (preferUnseen) {
        for (int i = 0; i < n; i++)
            if (acc[i] != exclude && memory[acc[i]] == -1) cand[cn++] = acc[i];
    }
    if (cn == 0) {
        for (int i = 0; i < n; i++)
            if (acc[i] != exclude) cand[cn++] = acc[i];
    }
    return cand[rand() % cn];
}

// Draws the full match HUD (scores, power-ups, streak bar) and 2D/3D card grid
void renderBoard(const Card* grid, int totalCards, int cols, int rows, bool is3D,
                 int p1Score, int p2Score, const PowerUpState* pu, int gameMode,
                 const char* p1Name, const char* p2Name, bool isP1Turn,
                 const char* deckName, const char* diffName) {
    int totalPairs = totalCards / 2;
    int posCount = is3D ? totalCards / 2 : totalCards;
    const char* modeStr = (gameMode == 1) ? "VS AI" : (gameMode == 3) ? "1 VS 1" : "ALONE";

    clearConsole();
    printf(C_CYAN); repeatStr("\xE2\x94\x81", PANEL_W); printf(C_RESET "\n");
    printf("  " C_MAGENTA "PAIRIT" C_RESET " \xE2\x94\x82 " C_YELLOW "%s" C_RESET " \xE2\x94\x82 " C_CYAN "%s" C_RESET
           " \xE2\x94\x82 Deck: " C_WHITE "%s" C_RESET " \xE2\x94\x82 " C_WHITE "%d/%d" C_RESET "\n",
           modeStr, diffName, deckName, p1Score + p2Score, totalPairs);

    if (gameMode == 1 || gameMode == 3) {
        printf("  %s %s%-.16s%s : " C_WHITE "%d" C_RESET "        %s %s%-.22s%s : " C_WHITE "%d" C_RESET "\n",
               isP1Turn ? C_GREEN "\xE2\x96\xBA" C_RESET : " ", isP1Turn ? C_GREEN : C_DIM, p1Name, C_RESET, p1Score,
               !isP1Turn ? C_RED "\xE2\x96\xBA" C_RESET : " ", !isP1Turn ? C_RED : C_DIM, p2Name, C_RESET, p2Score);
    } else {
        printf("  " C_GREEN "\xE2\x96\xBA %s" C_RESET "   Matches: " C_WHITE "%d" C_RESET "\n", p1Name, p1Score);
    }

    printf("  " C_MAGENTA "POWER-UPS" C_RESET "  ");
    if (gameMode == 1) printf(C_DIM "[99 99] Flash n/a" C_RESET "  ");
    else               printf("[99 99] Flash " C_YELLOW "x%d" C_RESET "  ", pu->flashPeeks);
    printf("[88 88] Radar " C_YELLOW "x%d" C_RESET "  [77 77] X-Ray " C_YELLOW "x%d" C_RESET "  [66 66] Quake " C_YELLOW "x%d" C_RESET "\n",
           pu->pairRadars, pu->xraySpecs, pu->gridQuakes);

    printf("  " C_WHITE "STREAK" C_RESET "     ");
    for (int i = 0; i < pu->reqStreak; i++)
        printf(i < pu->matchStreak ? C_YELLOW "\xE2\x96\xA0 " C_RESET : C_DIM "\xE2\x96\xA1 " C_RESET);
    printf(" \xE2\x86\x92 Eliminator (" C_YELLOW "%d" C_RESET " left)     " C_RED "[0 0]" C_RESET " Abort match\n",
           2 - pu->eliminatorCount);

    printf(C_CYAN); repeatStr("\xE2\x94\x81", PANEL_W); printf(C_RESET "\n\n   ");
    for (int c = 1; c <= cols; c++) printf(C_WHITE "    %2d    " C_RESET, c);
    printf("\n   " C_BLUE); repeatStr("\xE2\x94\x80", cols * (CELL_W + 1)); printf(C_RESET "\n");

    // Compact 1-line cells on 12x12 Expert grid so all 12 rows fit comfortably
    int lines = is3D ? 2 : (rows <= 6 ? 2 : 1);
    char cell[200];
    for (int r = 0; r < rows; r++) {
        for (int ln = 0; ln < lines; ln++) {
            if (ln == 0) printf(C_WHITE "%2d " C_RESET, r + 1); else printf("   ");
            for (int c = 0; c < cols; c++) {
                buildCell(cell, sizeof cell, grid, r * cols + c, is3D, posCount, ln);
                printf("%s ", cell);
            }
            printf("\n");
        }
        if (lines == 2) printf("\n");
    }

    if (is3D) {
        printf("  " TOP_HIDDEN " \xE2\x96\xB2 TOP " C_RESET " play these first  "
               BOT_HIDDEN " \xE2\x96\xA0 BOTTOM " C_RESET " revealed once the top is cleared  "
               TOP_SHADOW " \xE2\x96\x92 " C_RESET " card stacked below\n");
        printf("  " TOP_OPEN " flipped " C_RESET " top card   " BOT_OPEN " flipped " C_RESET " bottom card\n\n");
    } else {
        printf("  " FLAT_HIDDEN " \xE2\x97\x86 hidden " C_RESET "   " FLAT_OPEN " flipped " C_RESET "\n\n");
    }
}

// ----------------------------------------------------------------------------
// checkAndFix3DDeadlock
//   Verifies at least one matching pair is exposed on top of a 3D board.
//   If deadlocked, tries up to 50 reshuffles; if only one vertical stack of
//   2 matching cards remains, auto-clears it so the game never soft-locks.
//   Returns true if a deadlock occurred and was resolved.
// ----------------------------------------------------------------------------
bool checkAndFix3DDeadlock(Card* grid, int totalCards, int cols, int rows, int posCount,
                           int* accessible, int* aiMemory, PowerUpState* pu, int gameMode,
                           const char* p1Name, const char* p2Name, bool isP1Turn,
                           int* p1Score, int* p2Score, const char* deckName, const char* diffName) {
    int accCount = getAccessibleIndices(grid, true, posCount, accessible);
    if (accCount <= 0 || findAccessiblePair(grid, accessible, accCount, NULL, NULL)) {
        return false; // Board is healthy
    }

    bool fixed = false;
    for (int t = 0; t < 50 && !fixed; t++) {
        shuffleUnmatched(grid, totalCards, aiMemory, accessible);
        accCount = getAccessibleIndices(grid, true, posCount, accessible);
        fixed = findAccessiblePair(grid, accessible, accCount, NULL, NULL);
    }

    renderBoard(grid, totalCards, cols, rows, true, *p1Score, *p2Score, pu, gameMode,
                p1Name, p2Name, isP1Turn, deckName, diffName);

    if (fixed) {
        playSound(SFX_QUAKE);
        printf(C_MAGENTA "  >>> DEAD BOARD! No playable pair was exposed - the stacks were reshuffled. <<<\n" C_RESET);
    } else {
        playSound(SFX_MAGIC);
        bool cleared = false;
        for (int i = 0; i < totalCards && !cleared; i++) {
            if (grid[i].isMatched) continue;
            for (int j = i + 1; j < totalCards; j++) {
                if (!grid[j].isMatched && grid[j].id == grid[i].id) {
                    grid[i].isMatched = grid[j].isMatched = true;
                    if (isP1Turn) (*p1Score)++; else (*p2Score)++;
                    cleared = true;
                    break;
                }
            }
        }
        printf(C_MAGENTA "  >>> STUCK PAIR! The game auto-cleared a locked pair for the current player. <<<\n" C_RESET);
    }
    waitTimer(1);
    return true;
}

// ----------------------------------------------------------------------------
// executeAITurn
//   Runs the full AI turn pipeline:
//     1. Apply difficulty-based memory decay (aiForgetPct).
//     2. Check aiMemory for a known accessible pair.
//     3. Otherwise flip a random/unseen card, check memory for its partner,
//        or guess a second card.
//   Outputs the two chosen indices in `*outIdx1` and `*outIdx2`.
// ----------------------------------------------------------------------------
void executeAITurn(Card* grid, int totalCards, int cols, int rows, bool is3D, int posCount,
                   int* accessible, int* aiMemory, const DifficultyConfig* cfg,
                   const PowerUpState* pu, int gameMode, const char* p1Name, const char* p2Name,
                   bool isP1Turn, int p1Score, int p2Score, const char* deckName,
                   int* outIdx1, int* outIdx2) {
    int idx1 = -1, idx2 = -1;
    printf("  " C_CYAN "[%s IS THINKING...]" C_RESET "\n", p2Name);
    sleepMs(600);

    // Step 1: Memory decay
    if (cfg->aiForgetPct > 0) {
        for (int i = 0; i < totalCards; i++) {
            if (aiMemory[i] != -1 && (rand() % 100) < cfg->aiForgetPct) {
                aiMemory[i] = -1;
            }
        }
    }

    // Step 2: Search memory for any known accessible pair
    int accCount = getAccessibleIndices(grid, is3D, posCount, accessible);
    for (int i = 0; i < accCount && idx1 == -1; i++) {
        for (int j = i + 1; j < accCount; j++) {
            int ca = accessible[i], cb = accessible[j];
            if (aiMemory[ca] != -1 && aiMemory[ca] == aiMemory[cb]) {
                idx1 = ca;
                idx2 = cb;
                break;
            }
        }
    }

    // Step 3: Guess first card, then look up or guess second card
    if (idx1 == -1) {
        idx1 = aiPickRandom(accessible, accCount, aiMemory, -1, cfg->aiSmart);
        grid[idx1].isFlipped = true;
        aiMemory[idx1] = grid[idx1].id;
        playSound(SFX_FLIP);

        renderBoard(grid, totalCards, cols, rows, is3D, p1Score, p2Score, pu, gameMode,
                    p1Name, p2Name, isP1Turn, deckName, cfg->name);
        int cp = (idx1 >= posCount && is3D) ? idx1 - posCount : idx1;
        printf("  " C_CYAN "[%s] chose Row %d, Col %d..." C_RESET "\n", p2Name, (cp / cols) + 1, (cp % cols) + 1);
        sleepMs(600);

        for (int i = 0; i < accCount; i++) {
            int cb = accessible[i];
            if (cb != idx1 && aiMemory[cb] == grid[idx1].id) {
                idx2 = cb;
                break;
            }
        }
        if (idx2 == -1) {
            idx2 = aiPickRandom(accessible, accCount, aiMemory, idx1, cfg->aiSmart);
        }
    }

    grid[idx1].isFlipped = true;
    grid[idx2].isFlipped = true;
    aiMemory[idx1] = grid[idx1].id;
    aiMemory[idx2] = grid[idx2].id;
    playSound(SFX_FLIP);

    *outIdx1 = idx1;
    *outIdx2 = idx2;
}


================================================================================
FILE 11: 11_powerups.c
================================================================================

// ============================================================================
// COMPONENT 11: Dedicated Power-Up System (Flash, Radar, X-Ray, Quake, Elim)
//
// Strict Domain:
//   Owns ALL power-up command codes ([99 99], [88 88], [77 77], [66 66]),
//   their sub-prompts, charge consumption, board/memory effects, achievement
//   unlocks, and the passive streak-triggered Eliminator.
// ============================================================================
#include "01_pairit.h"

// [99 99] Flash Peek: reveals all accessible cards for 5 seconds (skippable)
static void runFlashPeek(PowerUpState* pu, int gameMode, Card* grid, int totalCards, int cols, int rows,
                         bool is3D, int posCount, int* accessible, int* aiMemory, int p1Score, int p2Score,
                         const char* p1Name, const char* p2Name, bool isP1Turn, const char* deckName, const char* diffName) {
    if (gameMode == 1) { warn("Flash Peek disabled in VS AI!"); return; }
    if (pu->flashPeeks <= 0) { warn("Out of Flash Peeks!"); return; }

    pu->flashPeeks--;
    playSound(SFX_MAGIC);
    logEvent("P-UP USED: Flash Peek");

    int accCount = getAccessibleIndices(grid, is3D, posCount, accessible);
    for (int i = 0; i < accCount; i++) grid[accessible[i]].isFlipped = true;

    renderBoard(grid, totalCards, cols, rows, is3D, p1Score, p2Score, pu, gameMode,
                p1Name, p2Name, isP1Turn, deckName, diffName);

    for (int s = 5; s > 0; s--) {
        playSound(SFX_TICK);
        printf("\r" C_MAGENTA "  >>> FLASH PEEK! Hiding in %d... (Enter to skip) <<<" C_RESET "  ", s);
        fflush(stdout);
        if (sleepOrSkip(1000)) break;
    }

    // Flip revealed unmatched cards back face-down and record them in aiMemory
    for (int i = 0; i < totalCards; i++) {
        if (!grid[i].isMatched && grid[i].isFlipped) {
            grid[i].isFlipped = false;
            aiMemory[i] = grid[i].id;
        }
    }
}

// [88 88] Pair Radar: pings up to 3 candidate coordinates containing the match
static PowerUpResult runRadar(PowerUpState* pu, int rows, int cols, Card* grid, bool is3D, int posCount, int* accessible) {
    if (pu->pairRadars <= 0) { warn("Out of Radars!"); return POWERUP_HANDLED; }

    int hr, hc;
    printf("\n" C_MAGENTA "  [RADAR]" C_RESET " ");
    prompt("Row and column of card to scan: ");
    if (!readPair(&hr, &hc)) return POWERUP_HANDLED;
    if (hr == 0 && hc == 0)  return POWERUP_ABORT;

    int h_idx = resolveCardIndex(grid, hr, hc, rows, cols, is3D, posCount);
    if (h_idx == -1) { warn("Invalid coordinate."); return POWERUP_HANDLED; }
    if (h_idx == -2) { warn("Empty space."); return POWERUP_HANDLED; }

    // Search accessible cards for the partner of `h_idx`
    int targetId = grid[h_idx].id;
    int match_idx = -1;
    int accCount = getAccessibleIndices(grid, is3D, posCount, accessible);
    for (int i = 0; i < accCount; i++) {
        if (accessible[i] != h_idx && grid[accessible[i]].id == targetId) {
            match_idx = accessible[i];
            break;
        }
    }

    // If partner is buried under a 3D top card, refund the charge
    if (match_idx == -1) {
        playSound(SFX_ERR);
        printf(C_RED "\n  >>> RADAR: TARGET BLOCKED! It is buried. (No charge used) <<<\n" C_RESET);
        waitTimer(1);
        return POWERUP_HANDLED;
    }

    pu->pairRadars--;
    playSound(SFX_RADAR);
    logEvent("P-UP USED: Radar");

    // Pick up to 2 distinct decoy coordinates and shuffle the 3 candidates
    int fake1 = match_idx, fake2 = match_idx;
    if (accCount >= 4) {
        do { fake1 = accessible[rand() % accCount]; } while (fake1 == h_idx || fake1 == match_idx);
        do { fake2 = accessible[rand() % accCount]; } while (fake2 == h_idx || fake2 == match_idx || fake2 == fake1);
    }

    int opts[3] = { match_idx, fake1, fake2 };
    shuffleInts(opts, 3);

    // Print unique candidate coordinates (mapping 3D top indices back to base row/col)
    printf(C_YELLOW "\n  >>> RADAR PING! Match is at one of these: <<<\n" C_RESET);
    for (int i = 0; i < 3; i++) {
        bool alreadyPrinted = false;
        for (int prev = 0; prev < i; prev++) {
            if (opts[prev] == opts[i]) { alreadyPrinted = true; break; }
        }
        if (alreadyPrinted) continue;

        int op = (is3D && opts[i] >= posCount) ? opts[i] - posCount : opts[i];
        printf(C_GREEN "      -> (%d, %d)\n" C_RESET, (op / cols) + 1, (op % cols) + 1);
    }

    waitTimer(1);
    return POWERUP_HANDLED;
}

// [77 77] X-Ray Specs: peeks at a buried 3D bottom card or hidden 2D card
static PowerUpResult runXRay(PowerUpState* pu, int rows, int cols, Card* grid, bool is3D, int posCount, PlayerProfile* player) {
    if (pu->xraySpecs <= 0) { warn("Out of X-Ray Specs!"); return POWERUP_HANDLED; }

    int xr, xc;
    printf("\n" C_MAGENTA "  [X-RAY]" C_RESET " ");
    prompt("Row and col to peer into: ");
    if (!readPair(&xr, &xc)) return POWERUP_HANDLED;
    if (xr == 0 && xc == 0)  return POWERUP_ABORT;

    if (!isValidCoord(xr, xc, rows, cols)) { warn("Invalid coord."); return POWERUP_HANDLED; }
    int target = (xr - 1) * cols + (xc - 1);
    if (is3D) {
        if (grid[target + posCount].isMatched || grid[target].isMatched) {
            warn("Nothing buried.");
            return POWERUP_HANDLED;
        }
    } else if (grid[target].isMatched || grid[target].isFlipped) {
        warn("Nothing hidden!");
        return POWERUP_HANDLED;
    }

    pu->xraySpecs--;
    playSound(SFX_MAGIC);
    logEvent("P-UP USED: X-Ray");
    printf(C_YELLOW "\n  >>> X-RAY: %scard at (%d, %d) is '%s' <<<\n" C_RESET,
           is3D ? "buried " : "", xr, xc, grid[target].label);

    if (!player->achievements[3]) {
        player->achievements[3] = true;
        playSound(SFX_ACHIEVE);
        printf(C_MAGENTA "  >>> ACHIEVEMENT UNLOCKED: X-Ray Vision! <<<\n" C_RESET);
    }
    waitTimer(1);
    return POWERUP_HANDLED;
}

// [66 66] Grid Quake: 4-frame shuffle animation of unmatched cards + wipes AI memory
static void runGridQuake(PowerUpState* pu, Card* grid, int totalCards, int* aiMemory, int* accessible,
                         int cols, int rows, bool is3D, int p1Score, int p2Score, int gameMode,
                         const char* p1Name, const char* p2Name, bool isP1Turn, const char* deckName,
                         const char* diffName, PlayerProfile* player) {
    if (pu->gridQuakes <= 0) { warn("Out of Quakes!"); return; }

    pu->gridQuakes--;
    playSound(SFX_QUAKE);
    logEvent("P-UP USED: Grid Quake");

    for (int q = 0; q < 4; q++) {
        shuffleUnmatched(grid, totalCards, aiMemory, accessible);
        renderBoard(grid, totalCards, cols, rows, is3D, p1Score, p2Score, pu, gameMode,
                    p1Name, p2Name, isP1Turn, deckName, diffName);
        printf(C_MAGENTA "\n  >>> GRID QUAKE! Shuffling the board... <<<\n" C_RESET);
        sleepMs(200);
    }

    if (!player->achievements[1]) {
        player->achievements[1] = true;
        playSound(SFX_ACHIEVE);
        printf(C_MAGENTA "  >>> ACHIEVEMENT UNLOCKED: Earthshaker! <<<\n" C_RESET);
    }
    waitTimer(1);
}

// ----------------------------------------------------------------------------
// handlePowerUpCode
//   Single entry point called by Component 12 to check if (r1, c1) is a
//   reserved power-up code. Returns POWERUP_NONE for normal card coordinates.
// ----------------------------------------------------------------------------
PowerUpResult handlePowerUpCode(int r1, int c1, PowerUpState* pu, int gameMode,
                                Card* grid, int totalCards, int cols, int rows, bool is3D, int posCount,
                                int* accessible, int* aiMemory, int p1Score, int p2Score,
                                const char* p1Name, const char* p2Name, bool isP1Turn,
                                const char* deckName, const char* diffName, PlayerProfile* player) {
    if (r1 == 99 && c1 == 99) {
        runFlashPeek(pu, gameMode, grid, totalCards, cols, rows, is3D, posCount, accessible, aiMemory,
                     p1Score, p2Score, p1Name, p2Name, isP1Turn, deckName, diffName);
        return POWERUP_HANDLED;
    }
    if (r1 == 88 && c1 == 88) {
        return runRadar(pu, rows, cols, grid, is3D, posCount, accessible);
    }
    if (r1 == 77 && c1 == 77) {
        return runXRay(pu, rows, cols, grid, is3D, posCount, player);
    }
    if (r1 == 66 && c1 == 66) {
        runGridQuake(pu, grid, totalCards, aiMemory, accessible, cols, rows, is3D, p1Score, p2Score,
                     gameMode, p1Name, p2Name, isP1Turn, deckName, diffName, player);
        return POWERUP_HANDLED;
    }
    return POWERUP_NONE;
}

// ----------------------------------------------------------------------------
// executeEliminator
//   Passive streak ability: auto-clears one unlocked matching pair and awards
//   bonus `elimXP` to Player 1 (up to 2 activations per match).
// ----------------------------------------------------------------------------
void executeEliminator(PowerUpState* pu, Card* grid, bool is3D, int posCount, int* accessible,
                       bool isP1Turn, int* p1Score, int* p2Score, PlayerProfile* player, int elimXP) {
    playSound(SFX_MAGIC);
    logEvent("P-UP USED: Eliminator Auto-Cleared Pair");
    printf(C_YELLOW "\n  >>> ELIMINATOR ACTIVATED! (Streak %d reached) <<<\n" C_RESET, pu->reqStreak);

    pu->eliminatorCount++;
    pu->matchStreak = 0;

    int e1 = -1, e2 = -1;
    int accCount = getAccessibleIndices(grid, is3D, posCount, accessible);
    if (findAccessiblePair(grid, accessible, accCount, &e1, &e2)) {
        printf(C_GREEN "  The Eliminator cleared the '%s' pair for you! (+%d XP)\n" C_RESET, grid[e1].label, elimXP);
        grid[e1].isMatched = true;
        grid[e2].isMatched = true;
        if (isP1Turn) {
            (*p1Score)++;
            player->totalXP += elimXP;
        } else {
            (*p2Score)++;
        }
    } else {
        printf("  The Eliminator scanned the board, but no pair is unlocked right now!\n");
    }
}


================================================================================
FILE 12: 12_main_game.c
================================================================================

// ============================================================================
// COMPONENT 12: Main Execution & Core Game Loop (Unity Build Entry Point)
//
// Strict Domain:
//   High-level match orchestration (playGame) and application lifecycle (main).
//   Delegates audio, sleeping, input, disk I/O, menus, AI, 3D deadlocks, and
//   power-ups to their dedicated components.
//
// Build Command:
//   gcc 12_main_game.c -o pairit
// ============================================================================
#include "01_pairit.h"
#include "02_terminal_audio.c"
#include "03_safe_input.c"
#include "04_telemetry.c"
#include "05_content_deck.c"
#include "06_file_io.c"
#include "07_leaderboard.c"
#include "08_ui_engine.c"
#include "09_profile_system.c"
#include "10_grid_ai.c"
#include "11_powerups.c"

// ----------------------------------------------------------------------------
// playGame
//   Orchestrates a single match from deck setup and heap allocation through
//   the turn loop, Game Over summary, profile/leaderboard persistence, and
//   memory cleanup.
// ----------------------------------------------------------------------------
static void playGame(PlayerProfile* player, int difficulty, int gameMode, const char* p2Name, int genreChoiceIdx) {
    // 1. Load difficulty settings from DIFF_CONFIG (clamped safely to 0..3)
    const DifficultyConfig* cfg = &DIFF_CONFIG[(difficulty >= 1 && difficulty <= 4) ? difficulty - 1 : 0];
    int  totalCards = cfg->totalCards;
    int  cols       = cfg->cols;
    int  rows       = cfg->rows;
    bool is3D       = cfg->is3D;
    int  posCount   = is3D ? totalCards / 2 : totalCards; // 3D stacks 2 cards per slot
    int  totalPairs = totalCards / 2;

    // 2. Resolve Random Deck roll if selected
    bool isChaosDeck = (genreChoiceIdx == GENRE_MIXED || genreChoiceIdx == GENRE_RANDOM);
    int  activeGenre = genreChoiceIdx;
    if (genreChoiceIdx == GENRE_RANDOM) {
        activeGenre = rand() % 6; // Rolls 0..4 (genre) or 5 (Mixed Shuffle)
        printHeader("RANDOM DECK ROLL");
        frameTop();
        char rollBuf[80];
        snprintf(rollBuf, sizeof rollBuf, "Rolled Deck: %s!", GENRE_NAMES[activeGenre]);
        frameLine(C_MAGENTA, rollBuf);
        frameBot();
        playSound(SFX_MAGIC);
        printf("\n");
        waitTimer(1);
    }

    const char* deckName     = GENRE_NAMES[activeGenre];
    const char* actualP2Name = (gameMode == 1) ? cfg->aiName : p2Name;

    logEvent("--- NEW MATCH STARTED ---");
    logEvent("Player: %s | Mode: %d | Diff: %s | Deck: %s", player->name, gameMode, cfg->name, deckName);

    // 3. Initialize power-ups (Flash Peek disabled in VS AI for fairness)
    PowerUpState pu = { (gameMode == 1) ? 0 : 3, 3, 3, 1, 0, 0, cfg->reqStreak };

    // 4. Dynamically allocate board, shuffle buffer, AI memory, and accessible list
    Card* grid       = malloc((size_t)totalCards * sizeof(Card));
    int*  pairIDs    = malloc((size_t)totalCards * sizeof(int));
    int*  aiMemory   = malloc((size_t)totalCards * sizeof(int));
    int*  accessible = malloc((size_t)totalCards * sizeof(int));
    char (*deckLabels)[10] = malloc((size_t)totalPairs * sizeof(*deckLabels));
    if (!grid || !pairIDs || !aiMemory || !accessible || !deckLabels) {
        printf(C_RED "Out of memory!\n" C_RESET);
        free(grid); free(pairIDs); free(aiMemory); free(accessible); free(deckLabels);
        return;
    }

    // 5. Build deck labels, create duplicate pair IDs, shuffle, and populate grid
    buildDeckLabels(deckLabels, totalPairs, activeGenre);
    for (int i = 0; i < totalCards; i++) aiMemory[i] = -1;
    for (int i = 0; i < totalPairs; i++) { pairIDs[i * 2] = i; pairIDs[i * 2 + 1] = i; }
    shuffleInts(pairIDs, totalCards);
    for (int i = 0; i < totalCards; i++) {
        grid[i].id = pairIDs[i];
        memcpy(grid[i].label, deckLabels[pairIDs[i]], 10);
        grid[i].isFlipped = false;
        grid[i].isMatched = false;
    }
    free(pairIDs);
    free(deckLabels);

    playSound(SFX_START);

    int startXP = player->totalXP, p1Score = 0, p2Score = 0;
    bool isP1Turn = true, aborted = false;
    const char* hypeText[] = {"GOOD FIND!", "AWESOME!", "COMBO!", "ON FIRE!!", "UNSTOPPABLE!!!"};

#define RENDER() renderBoard(grid, totalCards, cols, rows, is3D, p1Score, p2Score, &pu, gameMode, player->name, actualP2Name, isP1Turn, deckName, cfg->name)

    // ======================== CORE MATCH LOOP ========================
    while ((p1Score + p2Score) < totalPairs) {
        // Check for and auto-recover 3D deadlocks before each turn
        if (is3D && checkAndFix3DDeadlock(grid, totalCards, cols, rows, posCount, accessible, aiMemory,
                                          &pu, gameMode, player->name, actualP2Name, isP1Turn,
                                          &p1Score, &p2Score, deckName, cfg->name)) {
            continue;
        }

        RENDER();
        int idx1 = -1, idx2 = -1;
        bool isHumanTurn = (isP1Turn || gameMode == 3 || gameMode == 2);
        const char* activeName = isP1Turn ? player->name : (gameMode == 3 ? p2Name : actualP2Name);

        if (isHumanTurn) {
            // --- HUMAN TURN ---
            int r1 = -1, c1 = -1, r2 = -1, c2 = -1;
            printf("  " C_CYAN "[%s's TURN]" C_RESET "\n", activeName);
            prompt("Row and column of FIRST card: ");
            if (!readPair(&r1, &c1)) continue;

            // [0 0] Abort match
            if (r1 == 0 && c1 == 0) {
                playSound(SFX_ERR);
                printf(C_RED "\n  >>> MATCH ABORTED! Retreating to menu... <<<\n" C_RESET);
                aborted = true;
                break;
            }

            // Delegate power-up codes ([99 99], [88 88], [77 77], [66 66]) to Component 11
            PowerUpResult pRes = handlePowerUpCode(r1, c1, &pu, gameMode, grid, totalCards, cols, rows,
                                                   is3D, posCount, accessible, aiMemory, p1Score, p2Score,
                                                   player->name, actualP2Name, isP1Turn, deckName, cfg->name, player);
            if (pRes == POWERUP_ABORT)   { aborted = true; break; }
            if (pRes == POWERUP_HANDLED) continue;

            // Resolve and flip FIRST card
            idx1 = resolveCardIndex(grid, r1, c1, rows, cols, is3D, posCount);
            if (idx1 == -1) { warn("Invalid coord."); continue; }
            if (idx1 == -2) { warn("Empty coord."); continue; }
            if (grid[idx1].isFlipped) { warn("Card already flipped!"); continue; }

            grid[idx1].isFlipped = true;
            aiMemory[idx1] = grid[idx1].id;
            playSound(SFX_FLIP);
            RENDER();
            logEvent("FLIP 1: %s flipped %s at (%d, %d)", activeName, grid[idx1].label, r1, c1);

            // Resolve and flip SECOND card
            printf("  " C_CYAN "[%s's TURN]" C_RESET "\n", activeName);
            prompt("Row and column of SECOND card: ");
            if (!readPair(&r2, &c2)) { grid[idx1].isFlipped = false; continue; }
            if (r2 == 0 && c2 == 0) { aborted = true; break; }

            idx2 = resolveCardIndex(grid, r2, c2, rows, cols, is3D, posCount);
            if (idx2 < 0 || idx1 == idx2 || grid[idx2].isFlipped) {
                grid[idx1].isFlipped = false;
                warn(idx2 == -1 ? "Invalid coord." : idx2 == -2 ? "Empty coord." : "Invalid or flipped!");
                continue;
            }

            grid[idx2].isFlipped = true;
            aiMemory[idx2] = grid[idx2].id;
            playSound(SFX_FLIP);
            logEvent("FLIP 2: %s flipped %s at (%d, %d)", activeName, grid[idx2].label, r2, c2);
        } else {
            // --- AI TURN (delegated to Component 10) ---
            executeAITurn(grid, totalCards, cols, rows, is3D, posCount, accessible, aiMemory, cfg,
                          &pu, gameMode, player->name, actualP2Name, isP1Turn, p1Score, p2Score,
                          deckName, &idx1, &idx2);
        }

        // --- TURN RESOLUTION ---
        RENDER();
        if (grid[idx1].id == grid[idx2].id) {
            grid[idx1].isMatched = true;
            grid[idx2].isMatched = true;
            pu.matchStreak++;
            playSound(SFX_OK);
            logEvent("MATCH: %s scored with '%s'!", activeName, grid[idx1].label);

            if (isP1Turn) {
                p1Score++;
                player->totalXP += cfg->matchXP;
                int h = (pu.matchStreak - 1 < 5) ? pu.matchStreak - 1 : 4;
                printf(C_GREEN "  >>> %s FOUND A MATCH! %s (+%d XP) <<<\n" C_RESET, activeName, hypeText[h], cfg->matchXP);
            } else {
                p2Score++;
                printf(C_RED "  >>> %s FOUND A MATCH! <<<\n" C_RESET, activeName);
            }

            // Trigger passive Streak Eliminator if threshold reached (max 2 uses/match)
            if (pu.matchStreak >= pu.reqStreak && pu.eliminatorCount < 2) {
                executeEliminator(&pu, grid, is3D, posCount, accessible, isP1Turn,
                                  &p1Score, &p2Score, player, cfg->elimXP);
            }
        } else {
            playSound(SFX_ERR);
            printf(C_RED "  >>> No match. <<<\n" C_RESET);
            logEvent("MISS: '%s' vs '%s'", grid[idx1].label, grid[idx2].label);
            grid[idx1].isFlipped = false;
            grid[idx2].isFlipped = false;
            pu.matchStreak = 0;
            if (gameMode == 1 || gameMode == 3) isP1Turn = !isP1Turn;
        }
        waitTimer(1); // 1-second skippable pause between turns
    }

    // ======================== GAME OVER SUMMARY ========================
    if (aborted) {
        printHeader("MATCH ABORTED");
        frameTop();
        frameLine(C_YELLOW, "You retreated from the grid.");
        logEvent("GAME END: Aborted");
    } else {
        printHeader("GAME OVER");
        frameTop();
        char buf[120];
        bool unlockedNew = false;

        if (!player->achievements[0]) {
            player->achievements[0] = true;
            unlockedNew = true;
            frameLine(C_MAGENTA, "ACHIEVEMENT UNLOCKED: First Blood!");
        }
        if (isChaosDeck && !player->achievements[4]) {
            player->achievements[4] = true;
            unlockedNew = true;
            frameLine(C_MAGENTA, "ACHIEVEMENT UNLOCKED: Chaos Master!");
        }

        if (gameMode == 1 || gameMode == 3) {
            if (p1Score > p2Score) {
                snprintf(buf, sizeof buf, "VICTORY! %.20s won %d to %d (+%d XP)",
                         player->name, p1Score, p2Score, cfg->winBonusXP);
                frameLine(C_GREEN, buf);
                player->totalXP += cfg->winBonusXP;
                playSound(SFX_WIN);
                logEvent("GAME END: Player won %d to %d", p1Score, p2Score);
                if (gameMode == 1 && difficulty == 4 && !player->achievements[2]) {
                    player->achievements[2] = true;
                    unlockedNew = true;
                    frameLine(C_MAGENTA, "ACHIEVEMENT UNLOCKED: The Oracle!");
                }
            } else if (p2Score > p1Score) {
                snprintf(buf, sizeof buf, "DEFEAT! %.22s won %d to %d", actualP2Name, p2Score, p1Score);
                frameLine(C_RED, buf);
                playSound(SFX_LOSE);
                logEvent("GAME END: AI won %d to %d", p2Score, p1Score);
            } else {
                snprintf(buf, sizeof buf, "DRAW! Tied at %d matches", p1Score);
                frameLine(C_YELLOW, buf);
                playSound(SFX_OK);
                logEvent("GAME END: Draw");
            }
        } else {
            snprintf(buf, sizeof buf, "BOARD CLEARED, %.20s! (+%d XP)", player->name, cfg->soloBonusXP);
            frameLine(C_GREEN, buf);
            player->totalXP += cfg->soloBonusXP;
            playSound(SFX_WIN);
            logEvent("GAME END: Board Cleared");
        }
        if (unlockedNew) playSound(SFX_ACHIEVE);
    }

    // Persist updated XP/badges to disk and update Hall of Fame
    saveProfile(player);
    updateLeaderboard(player->name, player->totalXP);
    {
        char buf[120];
        snprintf(buf, sizeof buf, "Difficulty: %s | XP earned: +%d", cfg->name, player->totalXP - startXP);
        frameLine(C_YELLOW, buf);
        snprintf(buf, sizeof buf, "Lifetime XP: %d   (Level %d)", player->totalXP, player->totalXP / 100 + 1);
        frameLine(C_WHITE, buf);
        frameBot();
    }
    printf("\n");
    waitTimer(5); // 5-second skippable Game Over pause

    // Free dynamically allocated match arrays
    free(grid);
    free(aiMemory);
    free(accessible);
#undef RENDER
}

// ----------------------------------------------------------------------------
// main
//   Bootstraps terminal, RNG, label verification, and profile loading, then
//   runs the nested menu loop using runMenu() from Component 8.
// ----------------------------------------------------------------------------
int main(void) {
    initTerminal();
    srand((unsigned)time(NULL));
    if (!verifyLabels(72)) return 1;

    static const char* mainOpts[]  = { "Player Headquarters (Profile & Badges)", "Enter Game Grid",
                                       "How to Play & Rules", "Hall of Fame (Leaderboard)" };
    static const char* modeOpts[]  = { "Play vs AI", "Play Alone", "1 vs 1 (Local)" };
    static const char* genreOpts[] = { "Sports", "Cartoons", "Festivals", "Brands & Tech",
                                       "Food & Dining", "Mixed Deck (All Genres Shuffled)",
                                       "Random Deck (Surprise Roll)" };
    static const char* diffOpts[]  = { "Easy       18 cards [2D]   +10 XP/pair",
                                       "Moderate   36 cards [3D]   +15 XP/pair",
                                       "Difficult  72 cards [3D]   +25 XP/pair",
                                       "Expert    144 cards [2D]   +40 XP/pair" };

    PlayerProfile player = { "", 0, "", "", 0, false, {false, false, false, false, false}, "", 0 };
    char p2Name[50] = "Player 2";
    loadProfile(&player);

    for (;;) {
        int root = runMenu("MAIN DASHBOARD", &player, mainOpts, 4, "Exit Pairit", "Select an option: ");
        if (root == 0) break;
        if (root == 1) { manageProfile(&player); continue; }
        if (root == 3) { showHowToPlay(); continue; }
        if (root == 4) { viewLeaderboard(); continue; }
        if (!player.isSaved) { warn("Access denied. Set up your profile in Headquarters first."); continue; }

        int mode;
        while ((mode = runMenu("SELECT COMBATANT", NULL, modeOpts, 3, "Go Back", "Select an option: ")) != 0) {
            if (mode == 3) {
                printf("  Enter Player 2's Name: ");
                fflush(stdout);
                getLine();
                takeLine(p2Name, sizeof p2Name);
                if (p2Name[0] == '\0') snprintf(p2Name, sizeof p2Name, "Player 2");
            }
            int genre;
            while ((genre = runMenu("SELECT GENRE", NULL, genreOpts, 7, "Go Back", "Select genre: ")) != 0) {
                int diff;
                while ((diff = runMenu("SELECT DIFFICULTY", NULL, diffOpts, 4, "Go Back", "Select difficulty: ")) != 0) {
                    playGame(&player, diff, mode, p2Name, genre - 1);
                }
            }
        }
    }

    printf(C_CYAN "\n  Thanks for playing PAIRIT! See you next time.\n\n" C_RESET);
    return 0;
}


