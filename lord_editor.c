/*
 * lord_editor.c — Pure C standalone Win32 GUI editor for Legend of the Red Dragon (4.07/4.08).
 *
 * Includes everything from LORDCFG.EXE plus modern data-file editing:
 *   1. Game Options    (lord.dat, lordext.dat, NOANSI.DAT, NOCHAT.DAT, WINGAME.DAT, GAMEOVER.DAT)
 *   2. Nodes           (node0.dat .. nodeN.dat)
 *   3. Players         (player.dat)
 *   4. Monsters        (LENEMY.DAT)
 *   5. IGMs & Security (3RDPARTY.DAT, IGMSEC.INI, LOCKOUT.DAT)
 *   6. Text & Time     (time.dat, BADWORDS.DAT, GOODSAY.DAT, BADSAY.DAT, NORMSAY.DAT)
 */

#include "lord_data.h"
#include "lord_theme.h"
#include <commctrl.h>
#include <shellapi.h>
#include <shlobj.h>

#define LORD_TOOLBAR_H 74
#define LORD_NAV_W     216
#define LORD_INDEX_W   238
#define ID_NAV_BASE    1090

enum {
    ID_BTN_OPEN = 1001,
    ID_BTN_RELOAD,
    ID_BTN_SAVE_CUR,
    ID_BTN_SAVE_ALL,
    ID_BTN_BACKUP,
    ID_BTN_COLOR_EDIT,
    ID_BTN_PATCH_DOS,
    ID_BTN_THEME,
    ID_STATUS,

    /* Tab 0: Game Options */
    ID_G_APPLY = 2001, ID_G_REVERT = 2002,
    ID_G_GRACE, ID_G_FOREST, ID_G_HUMAN, ID_G_MAX_XFER, ID_G_XFER_DAY, ID_G_RES_LIMIT,
    ID_G_DRAGON_WIN, ID_G_MULTINODE, ID_G_CLEAN, ID_G_BANK_XFER,
    ID_G_INTRO_ANSI, ID_G_NPC_CHAT, ID_G_DEL_1XP, ID_G_KICK_SAME, ID_G_GAMEOVER,
    ID_G_SCORE_ANS, ID_G_SCORE_ASC, ID_G_GSZ_PATH, ID_G_WINNER,
    ID_G_REG_NAME, ID_G_REG1, ID_G_REG2, ID_G_REG3, ID_G_REG4, ID_G_REG5,
    ID_G_BTN_ONNOW_OFF, ID_G_BTN_FIX_MARRIAGE, ID_G_BTN_RESET_GAME,

    /* Tab 1: Nodes */
    ID_N_LIST = 3001, ID_N_ADD, ID_N_DEL, ID_N_APPLY = 3005, ID_N_REVERT = 3006,
    ID_N_NUM, ID_N_BBSNAME, ID_N_BBSTYPE, ID_N_BBSDROP, ID_N_FOSSIL,
    ID_N_LOCKBAUD, ID_N_COMMODE, ID_N_COMNUM, ID_N_NONSTD,
    ID_N_OPEN, ID_N_RESET, ID_N_ANSI, ID_N_DIRECT, ID_N_STATUS,
    ID_N_STATFORE, ID_N_STATBACK, ID_N_TASKER, ID_N_XTRATASK,

    /* Tab 2: Players */
    ID_P_LIST = 4001, ID_P_SEARCH, ID_P_ADD, ID_P_DEL, ID_P_APPLY = 4005, ID_P_REVERT = 4006,
    ID_P_NEWDAY, ID_P_NEWDAY_ALL, ID_P_ONNOW_ALL_OFF,
    ID_PSUB_BTN0 = 4300, ID_PSUB_BTN1 = 4301,
    ID_P_NAME = 4100, ID_P_REALNAME, ID_P_LEVEL, ID_P_CLASS, ID_P_SEX_M, ID_P_SEX_F,
    ID_P_HP, ID_P_HPMAX, ID_P_EXP, ID_P_STR, ID_P_DEF, ID_P_CHARM,
    ID_P_WEPNUM, ID_P_WEP, ID_P_ARMNUM, ID_P_ARM, ID_P_PREVIEW,
    ID_P_GOLD, ID_P_BANK, ID_P_GEM, ID_P_FIGHTS, ID_P_HUMAN,
    ID_P_KILLS, ID_P_KING, ID_P_LAYS, ID_P_KIDS, ID_P_MARRIED,
    ID_P_HORSE, ID_P_DEAD, ID_P_INN, ID_P_ON_NOW, ID_P_HIGH_SPIRITS, ID_P_SPECIAL,
    ID_P_SEEN_MASTER, ID_P_SEEN_DRAGON, ID_P_SEEN_VIOLET, ID_P_SEEN_BARD, ID_P_FLIRTED,
    ID_P_SKILLW, ID_P_SKILLM, ID_P_SKILLT, ID_P_LEVELW, ID_P_LEVELM, ID_P_LEVELT,
    ID_P_TIME_DAY, ID_P_TIME_ON, ID_P_LAST_ALIVE,

    /* Tab 3: Monsters */
    ID_M_LIST = 5001, ID_M_SEARCH, ID_M_APPLY = 5005, ID_M_REVERT = 5006,
    ID_M_NAME, ID_M_WEP, ID_M_DEATH, ID_M_STR, ID_M_HP, ID_M_GOLD, ID_M_EXP, ID_M_PREVIEW,

    /* Tab 4: IGMs & Security */
    ID_I_LIST = 6001, ID_I_ADD, ID_I_DEL, ID_I_UP, ID_I_APPLY = 6005,
    ID_I_CMD, ID_I_NAME, ID_I_PREVIEW,
    ID_I_SEC_LEVEL, ID_I_SAVE_SEC = 6010, ID_I_SEC_MSG, ID_I_LOCKOUT,

    /* Tab 5: Text & Time */
    ID_T_DAY = 7001, ID_T_SAVE_DAY = 7002,
    ID_T_FILE_COMBO = 7003, ID_T_TEXT_EDIT = 7004, ID_T_SAVE_TEXT = 7005,

    /* Color Picker Modal */
    ID_CD_EDIT = 8001, ID_CD_COUNTER, ID_CD_PREVIEW, ID_CD_STRIP,
    ID_CD_OK = 8005, ID_CD_CANCEL = 8006,
    ID_CD_FG_BASE = 8100, ID_CD_SYM_BASE = 8300
};

static const wchar_t *CP437_SYMS[] = {
    L"\x00AB", L"\x00BB", L"\x2261", L"\x25A0", L"\x2580", L"\x2584", L"\x2588", L"\x2500",
    L"\x2502", L"\x250C", L"\x2510", L"\x2514", L"\x2518", L"\x2665", L"\x2666", L"\x2663", L"\x2660"
};
#define CP437_SYM_COUNT 17

typedef struct {
    HWND hwnd;
    HFONT font_ui, font_mono, font_bold, font_caption, font_subtitle, font_display;
    int suppress_notify;
    int cur_tab;

    wchar_t data_dir[MAX_PATH];
    wchar_t lord_path[MAX_PATH], player_path[MAX_PATH], monster_path[MAX_PATH];
    wchar_t lordext_path[MAX_PATH], time_path[MAX_PATH], igm_path[MAX_PATH];
    wchar_t igmsec_path[MAX_PATH], lockout_path[MAX_PATH];

    int has_lord, has_player, has_monster, has_lordext, has_time, has_igm;

    LordRec lord;           int lord_dirty;
    LordExtRec lordext;     int lordext_dirty;
    int intro_ansi, npc_chat, gameover_flag;
    int32_t dragon_wins;

    NodeConfig *nodes;      int node_count, node_cap, sel_node;
    PlayerRec *players;     int player_count, player_cap, sel_player, player_dirty;
    int *player_filt;       int player_filt_count;
    int player_subtab;

    MonsterRec *monsters;   int monster_count, sel_monster, monster_dirty;
    int *monster_filt;      int monster_filt_count;

    IgmEntry *igms;         int igm_count, sel_igm, igm_dirty;
    int32_t game_day;       int time_dirty;

    /* Chrome */
    HWND hToolbar, hNav, hNavBtn[6], hAppTitle, hAppSubtitle, hDirLabel, hStatus;
    HWND hPanes[6];

    /* Tab 0: Game Options */
    HWND hGGrace, hGForest, hGHuman, hGMaxXfer, hGXferDay, hGResLimit, hGDragonWin;
    HWND hGMultinode, hGClean, hGBankXfer, hGIntroAnsi, hGNpcChat, hGDel1XP, hGKickSame, hGGameOver;
    HWND hGScoreAns, hGScoreAsc, hGGszPath, hGWinner;
    HWND hGRegName, hGReg[5];
    HWND hGApply, hGRevert;

    /* Tab 1: Nodes */
    HWND hNList, hNNum, hNBbsName, hNBbsType, hNBbsDrop, hNFossil, hNLockBaud;
    HWND hNComMode, hNComNum, hNNonStd, hNOpen, hNReset, hNAnsi, hNDirect, hNStatus;
    HWND hNStatFore, hNStatBack, hNTasker, hNXtraTask;

    /* Tab 2: Players */
    HWND hPList, hPSearch, hPSubBtn[2], hPSubProf, hPSubFlags;
    HWND hPName, hPRealName, hPLevel, hPClass, hPSexM, hPSexF;
    HWND hPHP, hPHPMax, hPExp, hPStr, hPDef, hPCharm, hPWepNum, hPWep, hPArmNum, hPArm, hPPreview;
    HWND hPGold, hPBank, hPGem, hPFights, hPHuman, hPKills, hPKing, hPLays, hPKids, hPMarried;
    HWND hPHorse, hPDead, hPInn, hPOnNow, hPHighSpirits, hPSpecial;
    HWND hPSeenMaster, hPSeenDragon, hPSeenViolet, hPSeenBard, hPFlirted;
    HWND hPSkillW, hPSkillM, hPSkillT, hPLevelW, hPLevelM, hPLevelT;
    HWND hPTimeDay, hPTimeOn, hPLastAlive;

    /* Tab 3: Monsters */
    HWND hMList, hMSearch, hMName, hMWep, hMDeath, hMStr, hMHP, hMGold, hMExp, hMPreview;

    /* Tab 4: IGMs & Security */
    HWND hIList, hICmd, hIName, hIPreview, hISecLevel, hISecMsg, hILockout;

    /* Tab 5: Text & Time */
    HWND hTDay, hTFileCombo, hTTextEdit;

    /* Active edit for Color Picker */
    HWND hLastEdit;
    int  last_edit_max;
} AppState;

static AppState g;

static void lord_theme_register_listviews(void) {
    HWND lvs[] = { g.hNList, g.hPList, g.hMList, g.hIList };
    for (int i = 0; i < 4; i++) {
        if (lvs[i]) lord_style_listview(lvs[i]);
    }
}

/* ------------------------------------------------------------------------- */
/* Utility Helpers                                                           */
/* ------------------------------------------------------------------------- */

static void set_status(const wchar_t *msg) {
    if (g.hStatus) SendMessageW(g.hStatus, SB_SETTEXTW, 0, (LPARAM)msg);
}

static void get_text_w(HWND h, wchar_t *buf, int cap) {
    if (!h) { buf[0] = 0; return; }
    GetWindowTextW(h, buf, cap);
}

static int32_t get_i32_w(HWND h, int32_t def) {
    wchar_t buf[64];
    get_text_w(h, buf, 64);
    if (!buf[0]) return def;
    return (int32_t)_wtoi(buf);
}

static void set_i32_w(HWND h, int32_t val) {
    wchar_t buf[32];
    swprintf(buf, 32, L"%d", (int)val);
    SetWindowTextW(h, buf);
}

static int file_exists_w(const wchar_t *path) {
    DWORD a = GetFileAttributesW(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static void update_nav_labels(void) {
    const wchar_t *base[6] = {
        L"Game Options", L"Nodes", L"Players", L"Monsters", L"IGMs & Security", L"Text & Time"
    };
    int dirty[6] = {
        g.lord_dirty || g.lordext_dirty,
        0,
        g.player_dirty,
        g.monster_dirty,
        g.igm_dirty,
        g.time_dirty
    };
    for (int i = 0; i < g.node_count; i++) {
        if (g.nodes[i].dirty) { dirty[1] = 1; break; }
    }
    for (int i = 0; i < 6; i++) {
        wchar_t buf[64];
        swprintf(buf, 64, L"%ls%ls", base[i], dirty[i] ? L" *" : L"");
        if (g.hNavBtn[i]) {
            SetWindowTextW(g.hNavBtn[i], buf);
            InvalidateRect(g.hNavBtn[i], NULL, FALSE);
        }
    }
}

/* ------------------------------------------------------------------------- */
/* LORD Color Code Renderer (`1..`0, `!..`%)                                 */
/* ------------------------------------------------------------------------- */

static void draw_lord_preview(HDC hdc, const RECT *rc, const wchar_t *text, HFONT font) {
    HBRUSH bg = CreateSolidBrush(DOS_VGA[0]);
    FillRect(hdc, rc, bg);
    DeleteObject(bg);

    HPEN pen = CreatePen(PS_SOLID, 1, g_th.c.border);
    HPEN op = (HPEN)SelectObject(hdc, pen);
    HBRUSH ob = (HBRUSH)SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
    Rectangle(hdc, rc->left, rc->top, rc->right, rc->bottom);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(pen);

    SetBkMode(hdc, TRANSPARENT);
    HFONT of = font ? (HFONT)SelectObject(hdc, font) : NULL;

    int x = rc->left + 8;
    int y = rc->top + 6;
    TEXTMETRICW tm;
    GetTextMetricsW(hdc, &tm);
    int line_h = tm.tmHeight + 2;
    int fg = 7; /* default light gray */

    for (size_t i = 0; text && text[i]; i++) {
        if (text[i] == L'\r') continue;
        if (text[i] == L'\n') {
            x = rc->left + 8;
            y += line_h;
            if (y + line_h > rc->bottom) break;
            continue;
        }
        if (text[i] == L'`' && text[i + 1]) {
            wchar_t code = text[i + 1];
            i++;
            if (code == L'n' || code == L'N') {
                x = rc->left + 8; y += line_h;
                if (y + line_h > rc->bottom) break;
                continue;
            }
            int idx = lord_code_to_dos_idx(code);
            if (idx >= 0) fg = idx;
            continue;
        }
        wchar_t ch = text[i];
        SIZE sz = {0};
        GetTextExtentPoint32W(hdc, &ch, 1, &sz);
        if (x + sz.cx > rc->right - 6) {
            x = rc->left + 8;
            y += line_h;
            if (y + line_h > rc->bottom) break;
        }
        SetTextColor(hdc, DOS_VGA[fg]);
        TextOutW(hdc, x, y, &ch, 1);
        x += sz.cx;
    }

    if (of) SelectObject(hdc, of);
}

/* ------------------------------------------------------------------------- */
/* Load All Data From Directory                                              */
/* ------------------------------------------------------------------------- */

static void populate_game_ui(void);
static void populate_node_list(void);
static void populate_player_list(void);
static void populate_monster_list(void);
static void populate_igm_ui(void);
static void populate_text_time_ui(void);

static void load_directory(const wchar_t *dir) {
    wchar_t err[256], p[MAX_PATH];
    wcsncpy(g.data_dir, dir, MAX_PATH - 1);
    g.data_dir[MAX_PATH - 1] = 0;

    swprintf(g.lord_path, MAX_PATH, L"%ls\\lord.dat", dir);
    swprintf(g.player_path, MAX_PATH, L"%ls\\player.dat", dir);
    swprintf(g.monster_path, MAX_PATH, L"%ls\\LENEMY.DAT", dir);
    swprintf(g.lordext_path, MAX_PATH, L"%ls\\LORDEXT.DAT", dir);
    swprintf(g.time_path, MAX_PATH, L"%ls\\time.dat", dir);
    swprintf(g.igm_path, MAX_PATH, L"%ls\\3RDPARTY.DAT", dir);
    swprintf(g.igmsec_path, MAX_PATH, L"%ls\\IGMSEC.INI", dir);
    swprintf(g.lockout_path, MAX_PATH, L"%ls\\LOCKOUT.DAT", dir);

    g.has_lord = load_lord_dat(g.lord_path, &g.lord, err, 256);
    g.lord_dirty = 0;

    g.has_lordext = load_lordext(g.lordext_path, &g.lordext, err, 256);
    g.lordext_dirty = 0;

    swprintf(p, MAX_PATH, L"%ls\\NOANSI.DAT", dir);
    g.intro_ansi = !file_exists_w(p);
    swprintf(p, MAX_PATH, L"%ls\\NOCHAT.DAT", dir);
    g.npc_chat = !file_exists_w(p);
    swprintf(p, MAX_PATH, L"%ls\\GAMEOVER.DAT", dir);
    g.gameover_flag = file_exists_w(p);
    swprintf(p, MAX_PATH, L"%ls\\WINGAME.DAT", dir);
    g.dragon_wins = 0;
    if (file_exists_w(p)) {
        uint8_t *wb = NULL; size_t wl = 0;
        if (read_entire_file(p, &wb, &wl, err, 256)) {
            char tmp[32]; size_t c = wl < 31 ? wl : 31;
            memcpy(tmp, wb, c); tmp[c] = 0;
            g.dragon_wins = (int32_t)strtol(tmp, NULL, 10);
            free(wb);
        }
    }

    /* Nodes: scan node*.dat */
    free(g.nodes); g.nodes = NULL; g.node_count = 0; g.node_cap = 0; g.sel_node = -1;
    WIN32_FIND_DATAW fd;
    swprintf(p, MAX_PATH, L"%ls\\node*.dat", dir);
    HANDLE hf = FindFirstFileW(p, &fd);
    if (hf != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            int num = _wtoi(fd.cFileName + 4);
            NodeConfig nc;
            wchar_t np[MAX_PATH];
            swprintf(np, MAX_PATH, L"%ls\\%ls", dir, fd.cFileName);
            if (load_node_dat(np, num, &nc, err, 256)) {
                if (g.node_count == g.node_cap) {
                    g.node_cap = g.node_cap ? g.node_cap * 2 : 16;
                    g.nodes = (NodeConfig *)realloc(g.nodes, (size_t)g.node_cap * sizeof(NodeConfig));
                }
                g.nodes[g.node_count++] = nc;
            }
        } while (FindNextFileW(hf, &fd));
        FindClose(hf);
    }
    /* Sort nodes by node_num */
    for (int i = 0; i < g.node_count; i++) {
        for (int j = i + 1; j < g.node_count; j++) {
            if (g.nodes[j].node_num < g.nodes[i].node_num) {
                NodeConfig tmp = g.nodes[i]; g.nodes[i] = g.nodes[j]; g.nodes[j] = tmp;
            }
        }
    }
    if (g.node_count > 0) g.sel_node = 0;

    /* Players */
    free(g.players); g.players = NULL; g.player_count = 0; g.sel_player = -1;
    g.has_player = load_players(g.player_path, &g.players, &g.player_count, err, 256);
    g.player_cap = g.player_count;
    g.player_dirty = 0;
    if (g.player_count > 0) g.sel_player = 0;

    /* Monsters */
    free(g.monsters); g.monsters = NULL; g.monster_count = 0; g.sel_monster = -1;
    g.has_monster = load_monsters(g.monster_path, &g.monsters, &g.monster_count, err, 256);
    g.monster_dirty = 0;
    if (g.monster_count > 0) g.sel_monster = 0;

    /* IGMs */
    free(g.igms); g.igms = NULL; g.igm_count = 0; g.sel_igm = -1;
    g.has_igm = load_3rdparty(g.igm_path, &g.igms, &g.igm_count, err, 256);
    g.igm_dirty = 0;
    if (g.igm_count > 0) g.sel_igm = 0;

    /* Time */
    g.has_time = load_time_dat(g.time_path, &g.game_day, err, 256);
    g.time_dirty = 0;

    if (g.hDirLabel) SetWindowTextW(g.hDirLabel, g.data_dir);

    populate_game_ui();
    populate_node_list();
    populate_player_list();
    populate_monster_list();
    populate_igm_ui();
    populate_text_time_ui();
    update_nav_labels();

    wchar_t st[256];
    swprintf(st, 256, L"Loaded %ls — %d node(s), %d player(s), %d monster(s), %d IGM(s).",
             g.data_dir, g.node_count, g.player_count, g.monster_count, g.igm_count);
    set_status(st);
}

/* ------------------------------------------------------------------------- */
/* Tab 0: Game Options (lord.dat + flags + LORDCFG maintenance)              */
/* ------------------------------------------------------------------------- */

static void populate_game_ui(void) {
    g.suppress_notify = 1;
    if (g.has_lord) {
        set_i32_w(g.hGGrace, read_i32(g.lord.raw, LORD_OFF_GRACE));
        set_i32_w(g.hGForest, read_i32(g.lord.raw, LORD_OFF_FOREST_DAY));
        set_i32_w(g.hGHuman, read_i32(g.lord.raw, LORD_OFF_HUMAN_DAY));
        set_i32_w(g.hGMaxXfer, read_i32(g.lord.raw, LORD_OFF_MAX_XFER));
        set_i32_w(g.hGXferDay, g.lord.raw[LORD_OFF_XFER_DAY]);
        set_i32_w(g.hGResLimit, g.lord.raw[LORD_OFF_RES_LIMIT]);

        SendMessageW(g.hGMultinode, BM_SETCHECK, g.lord.raw[LORD_OFF_MULTINODE] ? BST_CHECKED : BST_UNCHECKED, 0);
        SendMessageW(g.hGClean, BM_SETCHECK, g.lord.raw[LORD_OFF_CLEAN] ? BST_CHECKED : BST_UNCHECKED, 0);
        SendMessageW(g.hGBankXfer, BM_SETCHECK, g.lord.raw[LORD_OFF_BANK_XFER] ? BST_CHECKED : BST_UNCHECKED, 0);

        wchar_t buf[260];
        read_pstr_w(g.lord.raw, LORD_OFF_SCORE_ANS, LORD_PATH_MAX, buf, 260); SetWindowTextW(g.hGScoreAns, buf);
        read_pstr_w(g.lord.raw, LORD_OFF_SCORE_ASC, LORD_PATH_MAX, buf, 260); SetWindowTextW(g.hGScoreAsc, buf);
        read_pstr_w(g.lord.raw, LORD_OFF_GSZ_PATH, LORD_PATH_MAX, buf, 260);  SetWindowTextW(g.hGGszPath, buf);
        read_pstr_w(g.lord.raw, LORD_OFF_WINNER, LORD_WINNER_MAX, buf, 260);   SetWindowTextW(g.hGWinner, buf);
        read_pstr_w(g.lord.raw, LORD_OFF_REG_NAME, LORD_REG_NAME_MAX, buf, 260); SetWindowTextW(g.hGRegName, buf);

        set_i32_w(g.hGReg[0], read_i32(g.lord.raw, LORD_OFF_REG1));
        set_i32_w(g.hGReg[1], read_i32(g.lord.raw, LORD_OFF_REG2));
        set_i32_w(g.hGReg[2], read_i32(g.lord.raw, LORD_OFF_REG3));
        set_i32_w(g.hGReg[3], read_i32(g.lord.raw, LORD_OFF_REG4));
        set_i32_w(g.hGReg[4], read_i32(g.lord.raw, LORD_OFF_REG5));
    }
    set_i32_w(g.hGDragonWin, g.dragon_wins);
    SendMessageW(g.hGIntroAnsi, BM_SETCHECK, g.intro_ansi ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hGNpcChat, BM_SETCHECK, g.npc_chat ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hGGameOver, BM_SETCHECK, g.gameover_flag ? BST_CHECKED : BST_UNCHECKED, 0);
    if (g.has_lordext) {
        SendMessageW(g.hGDel1XP, BM_SETCHECK, g.lordext.raw[LEXT_OFF_DEL_1XP] == 'Y' ? BST_CHECKED : BST_UNCHECKED, 0);
        SendMessageW(g.hGKickSame, BM_SETCHECK, g.lordext.raw[LEXT_OFF_KICK_SAME] == 'Y' ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    g.suppress_notify = 0;
}

static int apply_game_ui(void) {
    if (!g.has_lord) return 1;
    wchar_t err[256], buf[260];

    write_i32(g.lord.raw, LORD_OFF_GRACE, get_i32_w(g.hGGrace, 15));
    write_i32(g.lord.raw, LORD_OFF_FOREST_DAY, get_i32_w(g.hGForest, 15));
    write_i32(g.lord.raw, LORD_OFF_HUMAN_DAY, get_i32_w(g.hGHuman, 3));
    write_i32(g.lord.raw, LORD_OFF_MAX_XFER, get_i32_w(g.hGMaxXfer, 100000));
    int32_t xd = get_i32_w(g.hGXferDay, 3);
    if (xd < 0) xd = 0;
    if (xd > 255) xd = 255;
    g.lord.raw[LORD_OFF_XFER_DAY] = (uint8_t)xd;
    int32_t rl = get_i32_w(g.hGResLimit, 0);
    if (rl < 0) rl = 0;
    if (rl > 255) rl = 255;
    g.lord.raw[LORD_OFF_RES_LIMIT] = (uint8_t)rl;

    g.lord.raw[LORD_OFF_MULTINODE] = (SendMessageW(g.hGMultinode, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g.lord.raw[LORD_OFF_CLEAN]     = (SendMessageW(g.hGClean, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0;
    g.lord.raw[LORD_OFF_BANK_XFER] = (SendMessageW(g.hGBankXfer, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;

    get_text_w(g.hGScoreAns, buf, 260);
    if (!write_pstr_w(g.lord.raw, LORD_OFF_SCORE_ANS, LORD_PATH_MAX, buf, L"ANSI Score Path", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hGScoreAsc, buf, 260);
    if (!write_pstr_w(g.lord.raw, LORD_OFF_SCORE_ASC, LORD_PATH_MAX, buf, L"ASCII Score Path", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hGGszPath, buf, 260);
    if (!write_pstr_w(g.lord.raw, LORD_OFF_GSZ_PATH, LORD_PATH_MAX, buf, L"GSZ Path", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hGWinner, buf, 260);
    if (!write_pstr_w(g.lord.raw, LORD_OFF_WINNER, LORD_WINNER_MAX, buf, L"Last Winner", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hGRegName, buf, 260);
    if (!write_pstr_w(g.lord.raw, LORD_OFF_REG_NAME, LORD_REG_NAME_MAX, buf, L"Registered To", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }

    write_i32(g.lord.raw, LORD_OFF_REG1, get_i32_w(g.hGReg[0], 0));
    write_i32(g.lord.raw, LORD_OFF_REG2, get_i32_w(g.hGReg[1], 0));
    write_i32(g.lord.raw, LORD_OFF_REG3, get_i32_w(g.hGReg[2], 0));
    write_i32(g.lord.raw, LORD_OFF_REG4, get_i32_w(g.hGReg[3], 0));
    write_i32(g.lord.raw, LORD_OFF_REG5, get_i32_w(g.hGReg[4], 0));

    g.lord_dirty = 1;

    if (g.has_lordext) {
        g.lordext.raw[LEXT_OFF_DEL_1XP]   = (SendMessageW(g.hGDel1XP, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 'Y' : 'N';
        g.lordext.raw[LEXT_OFF_KICK_SAME] = (SendMessageW(g.hGKickSame, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 'Y' : 'N';
        g.lordext_dirty = 1;
    }

    /* Flag files applied immediately or on save — store state and apply on save */
    g.intro_ansi   = (SendMessageW(g.hGIntroAnsi, BM_GETCHECK, 0, 0) == BST_CHECKED);
    g.npc_chat     = (SendMessageW(g.hGNpcChat, BM_GETCHECK, 0, 0) == BST_CHECKED);
    g.gameover_flag = (SendMessageW(g.hGGameOver, BM_GETCHECK, 0, 0) == BST_CHECKED);
    g.dragon_wins  = get_i32_w(g.hGDragonWin, 0);

    update_nav_labels();
    set_status(L"Applied Game Options in memory. Click Save Tab or Save All to write to disk.");
    return 1;
}

static int save_game_tab(void) {
    if (!apply_game_ui()) return 0;
    wchar_t err[256], p[MAX_PATH];
    if (g.has_lord && !save_lord_dat(g.lord_path, &g.lord, err, 256)) {
        MessageBoxW(g.hwnd, err, L"Save Error", MB_ICONERROR); return 0;
    }
    if (g.has_lordext && g.lordext_dirty && !save_lordext(g.lordext_path, &g.lordext, err, 256)) {
        MessageBoxW(g.hwnd, err, L"Save Error", MB_ICONERROR); return 0;
    }

    /* NOANSI.DAT */
    swprintf(p, MAX_PATH, L"%ls\\NOANSI.DAT", g.data_dir);
    if (g.intro_ansi) DeleteFileW(p);
    else save_atomic(p, "NOANSI\r\n", 8, err, 256);

    /* NOCHAT.DAT */
    swprintf(p, MAX_PATH, L"%ls\\NOCHAT.DAT", g.data_dir);
    if (g.npc_chat) DeleteFileW(p);
    else save_atomic(p, "NOCHAT\r\n", 8, err, 256);

    /* GAMEOVER.DAT */
    swprintf(p, MAX_PATH, L"%ls\\GAMEOVER.DAT", g.data_dir);
    if (!g.gameover_flag) DeleteFileW(p);
    else if (!file_exists_w(p)) save_atomic(p, "GAMEOVER\r\n", 10, err, 256);

    /* WINGAME.DAT */
    swprintf(p, MAX_PATH, L"%ls\\WINGAME.DAT", g.data_dir);
    if (g.dragon_wins <= 0) DeleteFileW(p);
    else {
        char wb[32]; int wn = sprintf(wb, "%d\r\n", (int)g.dragon_wins);
        save_atomic(p, wb, (size_t)wn, err, 256);
    }

    g.lord_dirty = 0;
    g.lordext_dirty = 0;
    update_nav_labels();
    set_status(L"Saved lord.dat, lordext.dat, and game flags.");
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Tab 1: Nodes (node*.dat)                                                  */
/* ------------------------------------------------------------------------- */

static void populate_node_fields(void) {
    if (g.sel_node < 0 || g.sel_node >= g.node_count) return;
    const NodeConfig *nc = &g.nodes[g.sel_node];
    g.suppress_notify = 1;
    set_i32_w(g.hNNum, nc->node_num);
    SetWindowTextW(g.hNBbsName, nc->bbs_name);
    SetWindowTextW(g.hNBbsType, nc->bbs_type);
    SetWindowTextW(g.hNBbsDrop, nc->bbs_drop);
    SendMessageW(g.hNFossil, CB_SETCURSEL, nc->fossil_mode, 0);

    wchar_t bstr[32];
    if (nc->lock_baud == 0) wcscpy(bstr, L"0");
    else swprintf(bstr, 32, L"%d", (int)nc->lock_baud);
    SetWindowTextW(g.hNLockBaud, bstr);

    SendMessageW(g.hNComMode, CB_SETCURSEL, nc->comport_mode, 0);
    set_i32_w(g.hNComNum, nc->comport_num);
    SetWindowTextW(g.hNNonStd, nc->nonstd_addr);

    SendMessageW(g.hNOpen, BM_SETCHECK, nc->open_com ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hNReset, BM_SETCHECK, nc->reset_com ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hNAnsi, BM_SETCHECK, nc->special_ansi ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hNDirect, BM_SETCHECK, nc->direct_write ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hNStatus, BM_SETCHECK, nc->status_on ? BST_CHECKED : BST_UNCHECKED, 0);

    set_i32_w(g.hNStatFore, nc->stat_fore);
    set_i32_w(g.hNStatBack, nc->stat_back);
    set_i32_w(g.hNTasker, nc->tasker);
    set_i32_w(g.hNXtraTask, nc->xtratask);
    g.suppress_notify = 0;
}

static void populate_node_list(void) {
    if (!g.hNList) return;
    g.suppress_notify = 1;
    ListView_DeleteAllItems(g.hNList);
    for (int i = 0; i < g.node_count; i++) {
        const NodeConfig *nc = &g.nodes[i];
        wchar_t col0[32];
        swprintf(col0, 32, L"Node %d%ls", nc->node_num, nc->dirty ? L" *" : L"");
        LVITEMW it = {0};
        it.mask = LVIF_TEXT;
        it.iItem = i;
        it.pszText = col0;
        ListView_InsertItem(g.hNList, &it);
        ListView_SetItemText(g.hNList, i, 1, (LPWSTR)nc->bbs_type);
    }
    if (g.sel_node >= 0 && g.sel_node < g.node_count) {
        ListView_SetItemState(g.hNList, g.sel_node, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    g.suppress_notify = 0;
    populate_node_fields();
}

static void apply_node_fields(void) {
    if (g.sel_node < 0 || g.sel_node >= g.node_count) return;
    NodeConfig *nc = &g.nodes[g.sel_node];
    nc->node_num = get_i32_w(g.hNNum, nc->node_num);
    swprintf(nc->filename, 64, L"node%d.dat", nc->node_num);
    get_text_w(g.hNBbsName, nc->bbs_name, 128);
    get_text_w(g.hNBbsType, nc->bbs_type, 64);
    get_text_w(g.hNBbsDrop, nc->bbs_drop, MAX_PATH);
    nc->fossil_mode = (int)SendMessageW(g.hNFossil, CB_GETCURSEL, 0, 0);
    if (nc->fossil_mode < 0) nc->fossil_mode = 0;
    nc->lock_baud = get_i32_w(g.hNLockBaud, 0);
    nc->comport_mode = (int)SendMessageW(g.hNComMode, CB_GETCURSEL, 0, 0);
    if (nc->comport_mode < 0) nc->comport_mode = 0;
    nc->comport_num = get_i32_w(g.hNComNum, 0);
    get_text_w(g.hNNonStd, nc->nonstd_addr, 64);

    nc->open_com     = (SendMessageW(g.hNOpen, BM_GETCHECK, 0, 0) == BST_CHECKED);
    nc->reset_com    = (SendMessageW(g.hNReset, BM_GETCHECK, 0, 0) == BST_CHECKED);
    nc->special_ansi = (SendMessageW(g.hNAnsi, BM_GETCHECK, 0, 0) == BST_CHECKED);
    nc->direct_write = (SendMessageW(g.hNDirect, BM_GETCHECK, 0, 0) == BST_CHECKED);
    nc->status_on    = (SendMessageW(g.hNStatus, BM_GETCHECK, 0, 0) == BST_CHECKED);

    nc->stat_fore = get_i32_w(g.hNStatFore, 15);
    nc->stat_back = get_i32_w(g.hNStatBack, 1);
    nc->tasker    = get_i32_w(g.hNTasker, 4);
    nc->xtratask  = get_i32_w(g.hNXtraTask, 0);
    nc->dirty = 1;
    populate_node_list();
    update_nav_labels();
    set_status(L"Applied Node settings in memory.");
}

static int save_nodes_tab(void) {
    apply_node_fields();
    wchar_t err[256], p[MAX_PATH];
    int saved = 0;
    for (int i = 0; i < g.node_count; i++) {
        swprintf(p, MAX_PATH, L"%ls\\%ls", g.data_dir, g.nodes[i].filename);
        if (!save_node_dat(p, &g.nodes[i], err, 256)) {
            MessageBoxW(g.hwnd, err, L"Save Node Error", MB_ICONERROR);
            return 0;
        }
        g.nodes[i].dirty = 0;
        saved++;
    }
    populate_node_list();
    update_nav_labels();
    wchar_t st[128];
    swprintf(st, 128, L"Saved %d node*.dat file(s).", saved);
    set_status(st);
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Tab 2: Players (player.dat)                                               */
/* ------------------------------------------------------------------------- */

static void populate_player_fields(void) {
    if (g.sel_player < 0 || g.sel_player >= g.player_count) return;
    const uint8_t *r = g.players[g.sel_player].raw;
    g.suppress_notify = 1;

    wchar_t buf[64];
    read_pstr_w(r, PL_OFF_NAME, 20, buf, 64);     SetWindowTextW(g.hPName, buf);
    read_pstr_w(r, PL_OFF_REALNAME, 50, buf, 64); SetWindowTextW(g.hPRealName, buf);
    set_i32_w(g.hPLevel, read_i16(r, PL_OFF_LEVEL));

    int cls = (int)r[PL_OFF_CLASS];
    if (cls < 1 || cls > 3) cls = 1;
    SendMessageW(g.hPClass, CB_SETCURSEL, cls - 1, 0);

    int fem = ((int8_t)r[PL_OFF_SEX] == 5);
    SendMessageW(g.hPSexM, BM_SETCHECK, !fem ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPSexF, BM_SETCHECK, fem ? BST_CHECKED : BST_UNCHECKED, 0);

    set_i32_w(g.hPHP, read_i16(r, PL_OFF_HP));
    set_i32_w(g.hPHPMax, read_i16(r, PL_OFF_HPMAX));
    set_i32_w(g.hPExp, read_i32(r, PL_OFF_EXP));
    set_i32_w(g.hPStr, read_i16(r, PL_OFF_STR));
    set_i32_w(g.hPDef, read_i16(r, PL_OFF_DEF));
    set_i32_w(g.hPCharm, read_i16(r, PL_OFF_CHARM));

    int wn = read_i16(r, PL_OFF_WEPNUM);
    if (wn < 0 || wn > 15) wn = 0;
    SendMessageW(g.hPWepNum, CB_SETCURSEL, wn, 0);
    read_pstr_w(r, PL_OFF_WEP, 20, buf, 64); SetWindowTextW(g.hPWep, buf);

    int an = read_i16(r, PL_OFF_ARMNUM);
    if (an < 0 || an > 15) an = 0;
    SendMessageW(g.hPArmNum, CB_SETCURSEL, an, 0);
    read_pstr_w(r, PL_OFF_ARM, 20, buf, 64); SetWindowTextW(g.hPArm, buf);

    set_i32_w(g.hPGold, read_i32(r, PL_OFF_GOLD));
    set_i32_w(g.hPBank, read_i32(r, PL_OFF_BANK));
    set_i32_w(g.hPGem, read_i16(r, PL_OFF_GEM));
    set_i32_w(g.hPFights, read_i16(r, PL_OFF_FIGHTS));
    set_i32_w(g.hPHuman, read_i16(r, PL_OFF_HUMAN));
    set_i32_w(g.hPKills, read_i16(r, PL_OFF_V2));
    set_i32_w(g.hPKing, read_i16(r, PL_OFF_KING));
    set_i32_w(g.hPLays, read_i16(r, PL_OFF_LAYS));
    set_i32_w(g.hPKids, read_i16(r, PL_OFF_KIDS));
    set_i32_w(g.hPMarried, read_i16(r, PL_OFF_MARRIED));

    SendMessageW(g.hPHorse, BM_SETCHECK, read_i16(r, PL_OFF_HORSE) == 1 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPDead, BM_SETCHECK, (int8_t)r[PL_OFF_DEAD] == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPInn, BM_SETCHECK, (int8_t)r[PL_OFF_INN] == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPOnNow, BM_SETCHECK, r[PL_OFF_ON_NOW] ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPHighSpirits, BM_SETCHECK, read_i16(r, PL_OFF_V3) == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPSpecial, BM_SETCHECK, r[PL_OFF_V4] ? BST_CHECKED : BST_UNCHECKED, 0);

    SendMessageW(g.hPSeenMaster, BM_SETCHECK, read_i16(r, PL_OFF_SEEN_MASTER) == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPSeenDragon, BM_SETCHECK, read_i16(r, PL_OFF_SEEN_DRAGON) == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPSeenViolet, BM_SETCHECK, read_i16(r, PL_OFF_SEEN_VIOLET) == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPSeenBard, BM_SETCHECK, (int8_t)r[PL_OFF_SEEN_BARD] == 5 ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g.hPFlirted, BM_SETCHECK, (int8_t)r[PL_OFF_V5] == 5 ? BST_CHECKED : BST_UNCHECKED, 0);

    set_i32_w(g.hPSkillW, (int8_t)r[PL_OFF_SKILLW]);
    set_i32_w(g.hPSkillM, (int8_t)r[PL_OFF_SKILLM]);
    set_i32_w(g.hPSkillT, (int8_t)r[PL_OFF_SKILLT]);
    set_i32_w(g.hPLevelW, (int8_t)r[PL_OFF_LEVELW]);
    set_i32_w(g.hPLevelM, (int8_t)r[PL_OFF_LEVELM]);
    set_i32_w(g.hPLevelT, (int8_t)r[PL_OFF_LEVELT]);

    set_i32_w(g.hPTimeDay, read_u16(r, PL_OFF_TIME));
    read_pstr_w(r, PL_OFF_TIME_ON, 5, buf, 64); SetWindowTextW(g.hPTimeOn, buf);
    set_i32_w(g.hPLastAlive, read_i16(r, PL_OFF_LAST_ALIVE));

    g.suppress_notify = 0;
    if (g.hPPreview) InvalidateRect(g.hPPreview, NULL, FALSE);
}

static void populate_player_list(void) {
    if (!g.hPList) return;
    wchar_t q[64];
    get_text_w(g.hPSearch, q, 64);

    free(g.player_filt);
    g.player_filt = (int *)malloc((g.player_count ? g.player_count : 1) * sizeof(int));
    g.player_filt_count = 0;

    g.suppress_notify = 1;
    ListView_DeleteAllItems(g.hPList);
    int sel_row = -1;
    for (int i = 0; i < g.player_count; i++) {
        wchar_t raw_name[32], disp[32], lvl[16];
        read_pstr_w(g.players[i].raw, PL_OFF_NAME, 20, raw_name, 32);
        strip_lord_codes(raw_name, disp, 32);
        if (q[0]) {
            wchar_t lo_n[32], lo_q[64];
            wcscpy(lo_n, disp); wcscpy(lo_q, q);
            _wcslwr(lo_n); _wcslwr(lo_q);
            if (!wcsstr(lo_n, lo_q)) continue;
        }
        int row = g.player_filt_count++;
        g.player_filt[row] = i;
        if (i == g.sel_player) sel_row = row;

        wchar_t label[48];
        swprintf(label, 48, L"#%d %ls", i, disp[0] ? disp : L"(Empty)");
        LVITEMW it = {0};
        it.mask = LVIF_TEXT; it.iItem = row; it.pszText = label;
        ListView_InsertItem(g.hPList, &it);
        swprintf(lvl, 16, L"L%d", (int)read_i16(g.players[i].raw, PL_OFF_LEVEL));
        ListView_SetItemText(g.hPList, row, 1, lvl);
    }
    if (sel_row >= 0) {
        ListView_SetItemState(g.hPList, sel_row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    } else if (g.player_filt_count > 0) {
        g.sel_player = g.player_filt[0];
        ListView_SetItemState(g.hPList, 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    g.suppress_notify = 0;
    populate_player_fields();
}

static int apply_player_fields(void) {
    if (g.sel_player < 0 || g.sel_player >= g.player_count) return 1;
    uint8_t *r = g.players[g.sel_player].raw;
    wchar_t err[256], buf[64];

    get_text_w(g.hPName, buf, 64);
    if (!write_pstr_w(r, PL_OFF_NAME, 20, buf, L"Player Name", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hPRealName, buf, 64);
    if (!write_pstr_w(r, PL_OFF_REALNAME, 50, buf, L"Real Name", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    write_i16(r, PL_OFF_LEVEL, (int16_t)get_i32_w(g.hPLevel, 1));
    int cls = (int)SendMessageW(g.hPClass, CB_GETCURSEL, 0, 0) + 1;
    if (cls < 1 || cls > 3) cls = 1;
    r[PL_OFF_CLASS] = (uint8_t)cls;
    r[PL_OFF_SEX] = (SendMessageW(g.hPSexF, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0;

    write_i16(r, PL_OFF_HP, (int16_t)get_i32_w(g.hPHP, 20));
    write_i16(r, PL_OFF_HPMAX, (int16_t)get_i32_w(g.hPHPMax, 20));
    write_i32(r, PL_OFF_EXP, get_i32_w(g.hPExp, 1));
    write_i16(r, PL_OFF_STR, (int16_t)get_i32_w(g.hPStr, 10));
    write_i16(r, PL_OFF_DEF, (int16_t)get_i32_w(g.hPDef, 1));
    write_i16(r, PL_OFF_CHARM, (int16_t)get_i32_w(g.hPCharm, 1));

    int wn = (int)SendMessageW(g.hPWepNum, CB_GETCURSEL, 0, 0);
    if (wn < 0) wn = 0;
    write_i16(r, PL_OFF_WEPNUM, (int16_t)wn);
    get_text_w(g.hPWep, buf, 64);
    if (!write_pstr_w(r, PL_OFF_WEP, 20, buf, L"Weapon", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }

    int an = (int)SendMessageW(g.hPArmNum, CB_GETCURSEL, 0, 0);
    if (an < 0) an = 0;
    write_i16(r, PL_OFF_ARMNUM, (int16_t)an);
    get_text_w(g.hPArm, buf, 64);
    if (!write_pstr_w(r, PL_OFF_ARM, 20, buf, L"Armour", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }

    write_i32(r, PL_OFF_GOLD, get_i32_w(g.hPGold, 0));
    write_i32(r, PL_OFF_BANK, get_i32_w(g.hPBank, 0));
    write_i16(r, PL_OFF_GEM, (int16_t)get_i32_w(g.hPGem, 0));
    write_i16(r, PL_OFF_FIGHTS, (int16_t)get_i32_w(g.hPFights, 15));
    write_i16(r, PL_OFF_HUMAN, (int16_t)get_i32_w(g.hPHuman, 3));
    write_i16(r, PL_OFF_V2, (int16_t)get_i32_w(g.hPKills, 0));
    write_i16(r, PL_OFF_KING, (int16_t)get_i32_w(g.hPKing, 0));
    write_i16(r, PL_OFF_LAYS, (int16_t)get_i32_w(g.hPLays, 0));
    write_i16(r, PL_OFF_KIDS, (int16_t)get_i32_w(g.hPKids, 0));
    int16_t mar = (int16_t)get_i32_w(g.hPMarried, -1);
    write_i16(r, PL_OFF_MARRIED, mar);
    write_i16(r, PL_OFF_MARRIED_TO, mar);

    write_i16(r, PL_OFF_HORSE, (SendMessageW(g.hPHorse, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0);
    r[PL_OFF_DEAD]   = (SendMessageW(g.hPDead, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0;
    r[PL_OFF_INN]    = (SendMessageW(g.hPInn, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0;
    r[PL_OFF_ON_NOW] = (SendMessageW(g.hPOnNow, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    write_i16(r, PL_OFF_V3, (SendMessageW(g.hPHighSpirits, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0);
    r[PL_OFF_V4]     = (SendMessageW(g.hPSpecial, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;

    write_i16(r, PL_OFF_SEEN_MASTER, (SendMessageW(g.hPSeenMaster, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0);
    write_i16(r, PL_OFF_SEEN_DRAGON, (SendMessageW(g.hPSeenDragon, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0);
    write_i16(r, PL_OFF_SEEN_VIOLET, (SendMessageW(g.hPSeenViolet, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0);
    r[PL_OFF_SEEN_BARD] = (SendMessageW(g.hPSeenBard, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0;
    r[PL_OFF_V5]        = (SendMessageW(g.hPFlirted, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 5 : 0;

    r[PL_OFF_SKILLW] = (uint8_t)get_i32_w(g.hPSkillW, 0);
    r[PL_OFF_SKILLM] = (uint8_t)get_i32_w(g.hPSkillM, 0);
    r[PL_OFF_SKILLT] = (uint8_t)get_i32_w(g.hPSkillT, 0);
    r[PL_OFF_LEVELW] = (uint8_t)get_i32_w(g.hPLevelW, 0);
    r[PL_OFF_LEVELM] = (uint8_t)get_i32_w(g.hPLevelM, 0);
    r[PL_OFF_LEVELT] = (uint8_t)get_i32_w(g.hPLevelT, 0);

    write_u16(r, PL_OFF_TIME, (uint16_t)get_i32_w(g.hPTimeDay, 1));
    get_text_w(g.hPTimeOn, buf, 64);
    write_pstr_w(r, PL_OFF_TIME_ON, 5, buf, L"Time On", err, 256);
    write_i16(r, PL_OFF_LAST_ALIVE, (int16_t)get_i32_w(g.hPLastAlive, 0));

    g.player_dirty = 1;
    populate_player_list();
    update_nav_labels();
    set_status(L"Applied Player changes in memory.");
    return 1;
}

static void player_new_day(int idx) {
    if (idx < 0 || idx >= g.player_count) return;
    uint8_t *r = g.players[idx].raw;
    int32_t ff = g.has_lord ? read_i32(g.lord.raw, LORD_OFF_FOREST_DAY) : 15;
    int32_t hf = g.has_lord ? read_i32(g.lord.raw, LORD_OFF_HUMAN_DAY) : 3;
    r[PL_OFF_DEAD] = 0;
    write_i16(r, PL_OFF_HP, read_i16(r, PL_OFF_HPMAX));
    write_i16(r, PL_OFF_FIGHTS, (int16_t)ff);
    write_i16(r, PL_OFF_HUMAN, (int16_t)hf);
    write_i16(r, PL_OFF_SEEN_MASTER, 0);
    write_i16(r, PL_OFF_SEEN_DRAGON, 0);
    write_i16(r, PL_OFF_SEEN_VIOLET, 0);
    r[PL_OFF_SEEN_BARD] = 0;
    r[PL_OFF_V4] = 0;
    r[PL_OFF_V5] = 0;
    int32_t bank = read_i32(r, PL_OFF_BANK);
    if (bank > 0) write_i32(r, PL_OFF_BANK, bank + bank / 10);
}

static int save_players_tab(void) {
    if (!apply_player_fields()) return 0;
    if (!g.has_player) return 1;
    wchar_t err[256];
    if (!save_players(g.player_path, g.players, g.player_count, err, 256)) {
        MessageBoxW(g.hwnd, err, L"Save Error", MB_ICONERROR); return 0;
    }
    g.player_dirty = 0;
    update_nav_labels();
    set_status(L"Saved player.dat.");
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Tab 3: Monsters (LENEMY.DAT)                                              */
/* ------------------------------------------------------------------------- */

static void populate_monster_fields(void) {
    if (g.sel_monster < 0 || g.sel_monster >= g.monster_count) return;
    const uint8_t *r = g.monsters[g.sel_monster].raw;
    g.suppress_notify = 1;
    wchar_t buf[128];
    read_pstr_w(r, MON_OFF_NAME, 60, buf, 128);  SetWindowTextW(g.hMName, buf);
    read_pstr_w(r, MON_OFF_WEP, 60, buf, 128);   SetWindowTextW(g.hMWep, buf);
    read_pstr_w(r, MON_OFF_DEATH, 100, buf, 128); SetWindowTextW(g.hMDeath, buf);
    set_i32_w(g.hMStr, read_i32(r, MON_OFF_STR));
    set_i32_w(g.hMHP, read_i32(r, MON_OFF_HP));
    set_i32_w(g.hMGold, read_i32(r, MON_OFF_GOLD));
    set_i32_w(g.hMExp, read_i32(r, MON_OFF_EXP));
    g.suppress_notify = 0;
    if (g.hMPreview) InvalidateRect(g.hMPreview, NULL, FALSE);
}

static void populate_monster_list(void) {
    if (!g.hMList) return;
    wchar_t q[64];
    get_text_w(g.hMSearch, q, 64);

    free(g.monster_filt);
    g.monster_filt = (int *)malloc((g.monster_count ? g.monster_count : 1) * sizeof(int));
    g.monster_filt_count = 0;

    g.suppress_notify = 1;
    ListView_DeleteAllItems(g.hMList);
    int sel_row = -1;
    for (int i = 0; i < g.monster_count; i++) {
        wchar_t raw_name[64], disp[64], lvl[16];
        read_pstr_w(g.monsters[i].raw, MON_OFF_NAME, 60, raw_name, 64);
        strip_lord_codes(raw_name, disp, 64);
        if (q[0]) {
            wchar_t lo_n[64], lo_q[64];
            wcscpy(lo_n, disp); wcscpy(lo_q, q);
            _wcslwr(lo_n); _wcslwr(lo_q);
            if (!wcsstr(lo_n, lo_q)) continue;
        }
        int row = g.monster_filt_count++;
        g.monster_filt[row] = i;
        if (i == g.sel_monster) sel_row = row;

        LVITEMW it = {0};
        it.mask = LVIF_TEXT; it.iItem = row; it.pszText = disp;
        ListView_InsertItem(g.hMList, &it);
        swprintf(lvl, 16, L"L%d", (i / 11) + 1);
        ListView_SetItemText(g.hMList, row, 1, lvl);
    }
    if (sel_row >= 0) {
        ListView_SetItemState(g.hMList, sel_row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    } else if (g.monster_filt_count > 0) {
        g.sel_monster = g.monster_filt[0];
        ListView_SetItemState(g.hMList, 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    g.suppress_notify = 0;
    populate_monster_fields();
}

static int apply_monster_fields(void) {
    if (g.sel_monster < 0 || g.sel_monster >= g.monster_count) return 1;
    uint8_t *r = g.monsters[g.sel_monster].raw;
    wchar_t err[256], buf[128];

    get_text_w(g.hMName, buf, 128);
    if (!write_pstr_w(r, MON_OFF_NAME, 60, buf, L"Monster Name", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hMWep, buf, 128);
    if (!write_pstr_w(r, MON_OFF_WEP, 60, buf, L"Monster Weapon", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    get_text_w(g.hMDeath, buf, 128);
    if (!write_pstr_w(r, MON_OFF_DEATH, 100, buf, L"Death Message", err, 256)) {
        MessageBoxW(g.hwnd, err, L"Validation Error", MB_ICONWARNING); return 0;
    }
    write_i32(r, MON_OFF_STR, get_i32_w(g.hMStr, 1));
    write_i32(r, MON_OFF_HP, get_i32_w(g.hMHP, 1));
    write_i32(r, MON_OFF_GOLD, get_i32_w(g.hMGold, 0));
    write_i32(r, MON_OFF_EXP, get_i32_w(g.hMExp, 1));

    g.monster_dirty = 1;
    populate_monster_list();
    update_nav_labels();
    set_status(L"Applied Monster changes in memory.");
    return 1;
}

static int save_monsters_tab(void) {
    if (!apply_monster_fields()) return 0;
    if (!g.has_monster) return 1;
    wchar_t err[256];
    if (!save_monsters(g.monster_path, g.monsters, g.monster_count, err, 256)) {
        MessageBoxW(g.hwnd, err, L"Save Error", MB_ICONERROR); return 0;
    }
    g.monster_dirty = 0;
    update_nav_labels();
    set_status(L"Saved LENEMY.DAT.");
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Tab 4: IGMs & Security (3RDPARTY.DAT, IGMSEC.INI, LOCKOUT.DAT)            */
/* ------------------------------------------------------------------------- */

static void populate_igm_fields(void) {
    g.suppress_notify = 1;
    if (g.sel_igm >= 0 && g.sel_igm < g.igm_count) {
        SetWindowTextW(g.hICmd, g.igms[g.sel_igm].cmd);
        SetWindowTextW(g.hIName, g.igms[g.sel_igm].name);
    } else {
        SetWindowTextW(g.hICmd, L"");
        SetWindowTextW(g.hIName, L"");
    }
    g.suppress_notify = 0;
    if (g.hIPreview) InvalidateRect(g.hIPreview, NULL, FALSE);
}

static void populate_igm_ui(void) {
    if (g.hIList) {
        g.suppress_notify = 1;
        ListView_DeleteAllItems(g.hIList);
        for (int i = 0; i < g.igm_count; i++) {
            wchar_t disp[260];
            strip_lord_codes(g.igms[i].name, disp, 260);
            LVITEMW it = {0};
            it.mask = LVIF_TEXT; it.iItem = i; it.pszText = disp;
            ListView_InsertItem(g.hIList, &it);
            ListView_SetItemText(g.hIList, i, 1, g.igms[i].cmd);
        }
        if (g.sel_igm >= 0 && g.sel_igm < g.igm_count) {
            ListView_SetItemState(g.hIList, g.sel_igm, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        }
        g.suppress_notify = 0;
        populate_igm_fields();
    }

    /* IGMSEC.INI */
    uint8_t *buf = NULL; size_t len = 0; wchar_t err[256];
    if (g.hISecLevel && read_entire_file(g.igmsec_path, &buf, &len, err, 256)) {
        wchar_t *wb = (wchar_t *)malloc((len + 2) * sizeof(wchar_t));
        cp437_to_utf16(buf, len, wb, len + 1);
        free(buf);
        set_i32_w(g.hISecLevel, _wtoi(wb));
        const wchar_t *sep = wcsstr(wb, L"---");
        if (sep) {
            const wchar_t *nl = wcschr(sep, L'\n');
            if (nl) SetWindowTextW(g.hISecMsg, nl + 1);
        } else {
            SetWindowTextW(g.hISecMsg, L"");
        }
        free(wb);
    }

    /* LOCKOUT.DAT */
    if (g.hILockout && read_entire_file(g.lockout_path, &buf, &len, err, 256)) {
        wchar_t *wb = (wchar_t *)malloc((len + 2) * sizeof(wchar_t));
        cp437_to_utf16(buf, len, wb, len + 1);
        free(buf);
        SetWindowTextW(g.hILockout, wb);
        free(wb);
    }
}

static int save_igm_tab(void) {
    wchar_t err[256];
    if (g.sel_igm >= 0 && g.sel_igm < g.igm_count) {
        get_text_w(g.hICmd, g.igms[g.sel_igm].cmd, 260);
        get_text_w(g.hIName, g.igms[g.sel_igm].name, 260);
    }
    if (!save_3rdparty(g.igm_path, g.igms, g.igm_count, err, 256)) {
        MessageBoxW(g.hwnd, err, L"Save Error", MB_ICONERROR); return 0;
    }
    g.igm_dirty = 0;

    /* Save IGMSEC.INI */
    int lvl = get_i32_w(g.hISecLevel, 0);
    wchar_t msg[2048];
    get_text_w(g.hISecMsg, msg, 2048);
    wchar_t sec_out[2300];
    swprintf(sec_out, 2300,
        L"%d <-- Set this to the security level required to use IGM's\r\n\r\n"
        L"----------THE BELOW IS THE MESSAGE GIVEN TO THEM----------- \r\n%ls",
        lvl, msg);
    uint8_t cp[2300]; size_t cplen = 0;
    if (utf16_to_cp437(sec_out, cp, sizeof(cp), &cplen)) {
        save_atomic(g.igmsec_path, cp, cplen, err, 256);
    }

    /* Save LOCKOUT.DAT */
    wchar_t lck[4096];
    get_text_w(g.hILockout, lck, 4096);
    uint8_t lcp[4096]; size_t lcplen = 0;
    if (utf16_to_cp437(lck, lcp, sizeof(lcp), &lcplen)) {
        save_atomic(g.lockout_path, lcp, lcplen, err, 256);
    }

    update_nav_labels();
    set_status(L"Saved 3RDPARTY.DAT, IGMSEC.INI, and LOCKOUT.DAT.");
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Tab 5: Text & Time                                                        */
/* ------------------------------------------------------------------------- */

static const wchar_t *TEXT_FILES[] = {
    L"BADWORDS.DAT", L"GOODSAY.DAT", L"BADSAY.DAT", L"NORMSAY.DAT"
};
#define TEXT_FILE_COUNT 4

static void load_selected_text_file(void) {
    if (!g.hTFileCombo || !g.hTTextEdit) return;
    int idx = (int)SendMessageW(g.hTFileCombo, CB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= TEXT_FILE_COUNT) idx = 0;
    wchar_t p[MAX_PATH], err[256];
    swprintf(p, MAX_PATH, L"%ls\\%ls", g.data_dir, TEXT_FILES[idx]);
    uint8_t *buf = NULL; size_t len = 0;
    if (read_entire_file(p, &buf, &len, err, 256)) {
        wchar_t *wb = (wchar_t *)malloc((len + 2) * sizeof(wchar_t));
        cp437_to_utf16(buf, len, wb, len + 1);
        free(buf);
        SetWindowTextW(g.hTTextEdit, wb);
        free(wb);
    } else {
        SetWindowTextW(g.hTTextEdit, L"");
    }
}

static void populate_text_time_ui(void) {
    if (g.hTDay) set_i32_w(g.hTDay, g.game_day);
    load_selected_text_file();
}

static int save_text_time_tab(void) {
    wchar_t err[256];
    g.game_day = get_i32_w(g.hTDay, 1);
    if (g.has_time && !save_time_dat(g.time_path, g.game_day, err, 256)) {
        MessageBoxW(g.hwnd, err, L"Save Error", MB_ICONERROR); return 0;
    }
    g.time_dirty = 0;

    int idx = (int)SendMessageW(g.hTFileCombo, CB_GETCURSEL, 0, 0);
    if (idx >= 0 && idx < TEXT_FILE_COUNT) {
        int len = GetWindowTextLengthW(g.hTTextEdit);
        wchar_t *wb = (wchar_t *)malloc((size_t)(len + 2) * sizeof(wchar_t));
        GetWindowTextW(g.hTTextEdit, wb, len + 1);
        size_t cp_cap = (size_t)len * 2 + 16;
        uint8_t *cp = (uint8_t *)malloc(cp_cap);
        size_t cplen = 0;
        if (!utf16_to_cp437(wb, cp, cp_cap, &cplen)) {
            free(wb); free(cp);
            MessageBoxW(g.hwnd, L"Text contains characters not supported by DOS CP437.", L"Error", MB_ICONWARNING);
            return 0;
        }
        wchar_t p[MAX_PATH];
        swprintf(p, MAX_PATH, L"%ls\\%ls", g.data_dir, TEXT_FILES[idx]);
        save_atomic(p, cp, cplen, err, 256);
        free(wb); free(cp);
    }
    update_nav_labels();
    set_status(L"Saved time.dat and text file.");
    return 1;
}

/* ------------------------------------------------------------------------- */
/* DOS Fix / Patch (TP7 Delay() + Read-Only Attributes)                      */
/* ------------------------------------------------------------------------- */

static void action_patch_dos_exes(void) {
    WIN32_FIND_DATAW fd;
    wchar_t pat[MAX_PATH];
    int delay_sites = 0, ro_files = 0;

    /* 1. Dry-run scan */
    swprintf(pat, MAX_PATH, L"%ls\\*.exe", g.data_dir);
    HANDLE hf = FindFirstFileW(pat, &fd);
    static const uint8_t TP7_PAT[7] = { 0xF7, 0xD2, 0xB9, 0x37, 0x00, 0xF7, 0xF1 };
    if (hf != INVALID_HANDLE_VALUE) {
        do {
            if (_wcsicmp(fd.cFileName, L"lord_config.exe") == 0) continue;
            wchar_t fp[MAX_PATH], err[256];
            swprintf(fp, MAX_PATH, L"%ls\\%ls", g.data_dir, fd.cFileName);
            uint8_t *buf = NULL; size_t len = 0;
            if (read_entire_file(fp, &buf, &len, err, 256)) {
                for (size_t i = 0; i + 7 <= len; i++) {
                    if (memcmp(buf + i, TP7_PAT, 7) == 0) delay_sites++;
                }
                free(buf);
            }
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) ro_files++;
        } while (FindNextFileW(hf, &fd));
        FindClose(hf);
    }

    const wchar_t *exts[] = { L"*.dat", L"*.ldy", L"*.cfg" };
    for (int e = 0; e < 3; e++) {
        swprintf(pat, MAX_PATH, L"%ls\\%ls", g.data_dir, exts[e]);
        hf = FindFirstFileW(pat, &fd);
        if (hf != INVALID_HANDLE_VALUE) {
            do {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) ro_files++;
            } while (FindNextFileW(hf, &fd));
            FindClose(hf);
        }
    }

    if (delay_sites == 0 && ro_files == 0) {
        MessageBoxW(g.hwnd,
            L"All DOS executables and data files in this folder are already clean:\n"
            L"• 0 unpatched Turbo Pascal Delay() CRT sites\n"
            L"• 0 read-only files",
            L"DOS Fix / Patch", MB_ICONINFORMATION);
        return;
    }

    wchar_t prompt[512];
    swprintf(prompt, 512,
        L"Scan found:\n"
        L"• %d unpatched Turbo Pascal Delay() fast-CPU crash site(s) in *.exe\n"
        L"• %d read-only file(s)\n\n"
        L"Apply fixes now? (Automatic backups will be saved in backups\\)",
        delay_sites, ro_files);
    if (MessageBoxW(g.hwnd, prompt, L"DOS Fix / Patch", MB_YESNO | MB_ICONQUESTION) != IDYES) return;

    int fixed_exes = 0, fixed_ro = 0;
    swprintf(pat, MAX_PATH, L"%ls\\*.exe", g.data_dir);
    hf = FindFirstFileW(pat, &fd);
    if (hf != INVALID_HANDLE_VALUE) {
        do {
            if (_wcsicmp(fd.cFileName, L"lord_config.exe") == 0) continue;
            wchar_t fp[MAX_PATH], err[256];
            swprintf(fp, MAX_PATH, L"%ls\\%ls", g.data_dir, fd.cFileName);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) {
                SetFileAttributesW(fp, fd.dwFileAttributes & ~FILE_ATTRIBUTE_READONLY);
                fixed_ro++;
            }
            uint8_t *buf = NULL; size_t len = 0;
            if (read_entire_file(fp, &buf, &len, err, 256)) {
                int hit = 0;
                for (size_t i = 0; i + 7 <= len; i++) {
                    if (memcmp(buf + i, TP7_PAT, 7) == 0) {
                        buf[i] = 0x33; /* XOR DX, DX instead of NOT DX */
                        hit = 1;
                    }
                }
                if (hit && save_atomic(fp, buf, len, err, 256)) fixed_exes++;
                free(buf);
            }
        } while (FindNextFileW(hf, &fd));
        FindClose(hf);
    }
    for (int e = 0; e < 3; e++) {
        swprintf(pat, MAX_PATH, L"%ls\\%ls", g.data_dir, exts[e]);
        hf = FindFirstFileW(pat, &fd);
        if (hf != INVALID_HANDLE_VALUE) {
            do {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) {
                    wchar_t fp[MAX_PATH];
                    swprintf(fp, MAX_PATH, L"%ls\\%ls", g.data_dir, fd.cFileName);
                    SetFileAttributesW(fp, fd.dwFileAttributes & ~FILE_ATTRIBUTE_READONLY);
                    fixed_ro++;
                }
            } while (FindNextFileW(hf, &fd));
            FindClose(hf);
        }
    }
    wchar_t done[256];
    swprintf(done, 256, L"Patched %d EXE file(s) and cleared read-only on %d file(s).", fixed_exes, fixed_ro);
    set_status(done);
    MessageBoxW(g.hwnd, done, L"DOS Fix / Patch Complete", MB_ICONINFORMATION);
}

/* ------------------------------------------------------------------------- */
/* LORD Color & Symbol Picker Modal Dialog                                   */
/* ------------------------------------------------------------------------- */

typedef struct {
    HWND target_edit;
    int max_bytes;
    HWND dlg, hEdit, hCounter, hPreview;
    int done, ok;
} ColorDlgState;

static ColorDlgState g_cd;

static void cd_insert_text(const wchar_t *ins) {
    SendMessageW(g_cd.hEdit, EM_REPLACESEL, TRUE, (LPARAM)ins);
    SetFocus(g_cd.hEdit);
}

static LRESULT CALLBACK color_dlg_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_ERASEBKGND:
        FillRect((HDC)wp, &(RECT){0, 0, 2000, 2000}, g_th.br_surface);
        return 1;
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
        return lord_handle_ctlcolor((HWND)lp, (HDC)wp, msg);
    case WM_DRAWITEM: {
        const DRAWITEMSTRUCT *dis = (const DRAWITEMSTRUCT *)lp;
        if (dis->CtlID >= ID_CD_FG_BASE && dis->CtlID < ID_CD_FG_BASE + 15) {
            int i = (int)(dis->CtlID - ID_CD_FG_BASE);
            wchar_t lbl[8];
            swprintf(lbl, 8, L"`%lc", LORD_COLORS[i].code);
            COLORREF tx = (LORD_COLORS[i].dos_idx == 7 || LORD_COLORS[i].dos_idx >= 10) ? RGB(0,0,0) : RGB(255,255,255);
            lord_paint_color_swatch(dis->hDC, &dis->rcItem, DOS_VGA[LORD_COLORS[i].dos_idx], tx, lbl, dis->itemState, g.font_mono);
            return TRUE;
        }
        if (dis->CtlID == ID_CD_PREVIEW) {
            wchar_t buf[512];
            GetWindowTextW(g_cd.hEdit, buf, 512);
            draw_lord_preview(dis->hDC, &dis->rcItem, buf, g.font_mono);
            return TRUE;
        }
        return lord_handle_draw_item(dis);
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        if (id == ID_CD_EDIT && HIWORD(wp) == EN_CHANGE) {
            wchar_t buf[512], cnt[64];
            GetWindowTextW(g_cd.hEdit, buf, 512);
            uint8_t cp[512]; size_t clen = 0;
            int ok = utf16_to_cp437(buf, cp, sizeof(cp), &clen);
            swprintf(cnt, 64, L"%u / %d bytes%ls", (unsigned)clen, g_cd.max_bytes, ok ? L"" : L" (invalid char!)");
            SetWindowTextW(g_cd.hCounter, cnt);
            InvalidateRect(g_cd.hPreview, NULL, FALSE);
            return 0;
        }
        if (id >= ID_CD_FG_BASE && id < ID_CD_FG_BASE + 15) {
            wchar_t ins[4];
            swprintf(ins, 4, L"`%lc", LORD_COLORS[id - ID_CD_FG_BASE].code);
            cd_insert_text(ins);
            return 0;
        }
        if (id >= ID_CD_SYM_BASE && id < ID_CD_SYM_BASE + CP437_SYM_COUNT) {
            cd_insert_text(CP437_SYMS[id - ID_CD_SYM_BASE]);
            return 0;
        }
        if (id == ID_CD_STRIP) {
            wchar_t buf[512], out[512];
            GetWindowTextW(g_cd.hEdit, buf, 512);
            strip_lord_codes(buf, out, 512);
            SetWindowTextW(g_cd.hEdit, out);
            return 0;
        }
        if (id == ID_CD_OK) { g_cd.ok = 1; g_cd.done = 1; return 0; }
        if (id == ID_CD_CANCEL || id == IDCANCEL) { g_cd.ok = 0; g_cd.done = 1; return 0; }
        break;
    }
    case WM_CLOSE:
        g_cd.ok = 0; g_cd.done = 1;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void open_color_picker(void) {
    HWND target = g.hLastEdit;
    int maxb = g.last_edit_max > 0 ? g.last_edit_max : 60;
    if (!target || !IsWindow(target)) {
        MessageBoxW(g.hwnd, L"Click inside any text field (Player Name, Monster Name, IGM Name, etc.) first, then open Color Picker.", L"Color Picker", MB_ICONINFORMATION);
        return;
    }

    static int reg = 0;
    if (!reg) {
        WNDCLASSW wc = {0};
        wc.lpfnWndProc = color_dlg_proc;
        wc.hInstance = GetModuleHandleW(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.lpszClassName = L"LordColorDlg";
        RegisterClassW(&wc);
        reg = 1;
    }

    memset(&g_cd, 0, sizeof(g_cd));
    g_cd.target_edit = target;
    g_cd.max_bytes = maxb;

    HWND dlg = CreateWindowExW(WS_EX_DLGMODALFRAME, L"LordColorDlg", L"LORD Color & CP437 Picker",
                               WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
                               180, 140, 620, 390, g.hwnd, NULL, GetModuleHandleW(NULL), NULL);
    g_cd.dlg = dlg;
    lord_dwm_set_dark(dlg, g_th.c.dark);

    HINSTANCE hi = GetModuleHandleW(NULL);
    g_cd.hEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                 16, 16, 440, 26, dlg, (HMENU)ID_CD_EDIT, hi, NULL);
    g_cd.hCounter = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE,
                                  466, 20, 134, 20, dlg, (HMENU)ID_CD_COUNTER, hi, NULL);

    for (int i = 0; i < 15; i++) {
        CreateWindowW(L"BUTTON", L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                      16 + i * 39, 54, 36, 30, dlg, (HMENU)(INT_PTR)(ID_CD_FG_BASE + i), hi, NULL);
    }

    for (int i = 0; i < CP437_SYM_COUNT; i++) {
        HWND b = CreateWindowW(L"BUTTON", CP437_SYMS[i], WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                               16 + i * 34, 94, 31, 28, dlg, (HMENU)(INT_PTR)(ID_CD_SYM_BASE + i), hi, NULL);
        lord_watch_button(b);
    }

    g_cd.hPreview = CreateWindowW(L"BUTTON", L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                    16, 134, 584, 150, dlg, (HMENU)ID_CD_PREVIEW, hi, NULL);

    HWND bStrip = CreateWindowW(L"BUTTON", L"Strip Codes", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                16, 302, 110, 32, dlg, (HMENU)ID_CD_STRIP, hi, NULL);
    HWND bOk = CreateWindowW(L"BUTTON", L"Apply", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                             396, 302, 96, 32, dlg, (HMENU)ID_CD_OK, hi, NULL);
    HWND bCancel = CreateWindowW(L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                 504, 302, 96, 32, dlg, (HMENU)ID_CD_CANCEL, hi, NULL);
    lord_watch_button(bStrip); lord_watch_button(bOk); lord_watch_button(bCancel);

    for (HWND c = GetWindow(dlg, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) {
        SendMessageW(c, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    }
    SendMessageW(g_cd.hEdit, WM_SETFONT, (WPARAM)g.font_mono, TRUE);

    wchar_t cur[512];
    GetWindowTextW(target, cur, 512);
    SetWindowTextW(g_cd.hEdit, cur);
    SendMessageW(dlg, WM_COMMAND, MAKEWPARAM(ID_CD_EDIT, EN_CHANGE), (LPARAM)g_cd.hEdit);

    EnableWindow(g.hwnd, FALSE);
    MSG m;
    while (!g_cd.done && GetMessageW(&m, NULL, 0, 0)) {
        if (!IsDialogMessageW(dlg, &m)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    }
    if (g_cd.ok) {
        wchar_t res[512];
        GetWindowTextW(g_cd.hEdit, res, 512);
        SetWindowTextW(target, res);
    }
    EnableWindow(g.hwnd, TRUE);
    DestroyWindow(dlg);
    SetForegroundWindow(g.hwnd);
}

/* ------------------------------------------------------------------------- */
/* Window & Pane Creation                                                    */
/* ------------------------------------------------------------------------- */

static HWND mk_label(HWND parent, const wchar_t *txt, int x, int y, int w, int h) {
    HWND hw = CreateWindowW(L"STATIC", txt, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | SS_CENTERIMAGE, x, y, w, h, parent, NULL, GetModuleHandleW(NULL), NULL);
    SendMessageW(hw, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    return hw;
}

static HWND mk_edit(HWND parent, int id, int x, int y, int w, int h, DWORD extra) {
    DWORD scroll = (extra & ES_MULTILINE) ? 0 : ES_AUTOHSCROLL;
    HWND hw = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP | scroll | extra,
                              x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(hw, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    lord_watch_edit(hw);
    return hw;
}

static HWND mk_btn(HWND parent, int id, const wchar_t *txt, int x, int y, int w, int h) {
    HWND hw = CreateWindowW(L"BUTTON", txt, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP | BS_OWNERDRAW,
                            x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(hw, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    lord_watch_button(hw);
    return hw;
}

static HWND mk_chk(HWND parent, int id, const wchar_t *txt, int x, int y, int w, int h) {
    HWND hw = CreateWindowW(L"BUTTON", txt, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP | BS_AUTOCHECKBOX,
                            x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(hw, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    return hw;
}

static HWND mk_group(HWND parent, const wchar_t *txt, int x, int y, int w, int h) {
    (void)h;
    HWND hw = CreateWindowW(L"BUTTON", txt, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_GROUPBOX,
                            x + 12, y + 8, w - 24, 22, parent, NULL, GetModuleHandleW(NULL), NULL);
    SendMessageW(hw, WM_SETFONT, (WPARAM)g.font_caption, TRUE);
    lord_watch_groupbox(hw);
    return hw;
}

static HWND mk_combo(HWND parent, int id, int x, int y, int w, int h, DWORD extra) {
    HWND hw = CreateWindowW(L"COMBOBOX", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL | extra,
                            x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(hw, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    return hw;
}

static HWND mk_listview(HWND parent, int id, int x, int y, int w, int h, const wchar_t *c0, int w0, const wchar_t *c1, int w1) {
    HWND lv = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
                              WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                              x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    LVCOLUMNW col = {0};
    col.mask = LVCF_TEXT | LVCF_WIDTH;
    col.pszText = (LPWSTR)c0; col.cx = w0;
    ListView_InsertColumn(lv, 0, &col);
    col.pszText = (LPWSTR)c1; col.cx = w1;
    ListView_InsertColumn(lv, 1, &col);
    lord_style_listview(lv);
    return lv;
}

static void build_tab_game(HWND p) {
    mk_group(p, L"Game Rules (lord.dat / wingame.dat)", 16, 12, 400, 266);
    mk_label(p, L"Deletion Grace (days, 0=never):", 32, 46, 224, 24);
    g.hGGrace = mk_edit(p, ID_G_GRACE, 266, 46, 126, 24, ES_NUMBER);
    mk_label(p, L"Forest Fights / Day:", 32, 78, 224, 24);
    g.hGForest = mk_edit(p, ID_G_FOREST, 266, 78, 126, 24, ES_NUMBER);
    mk_label(p, L"Human Fights / Day:", 32, 110, 224, 24);
    g.hGHuman = mk_edit(p, ID_G_HUMAN, 266, 110, 126, 24, ES_NUMBER);
    mk_label(p, L"Max Bank Transfer Gold:", 32, 142, 224, 24);
    g.hGMaxXfer = mk_edit(p, ID_G_MAX_XFER, 266, 142, 126, 24, ES_NUMBER);
    mk_label(p, L"Bank Transfers / Day (0=unlim):", 32, 174, 224, 24);
    g.hGXferDay = mk_edit(p, ID_G_XFER_DAY, 266, 174, 126, 24, ES_NUMBER);
    mk_label(p, L"Player Resurrect Limit (0=unlim):", 32, 206, 224, 24);
    g.hGResLimit = mk_edit(p, ID_G_RES_LIMIT, 266, 206, 126, 24, ES_NUMBER);
    mk_label(p, L"Dragon Kills to Win (0=unlim):", 32, 238, 224, 24);
    g.hGDragonWin = mk_edit(p, ID_G_DRAGON_WIN, 266, 238, 126, 24, ES_NUMBER);

    mk_group(p, L"Toggles & Extended Options", 430, 12, 460, 266);
    g.hGMultinode = mk_chk(p, ID_G_MULTINODE, L"Multinode Support", 448, 46, 420, 22);
    g.hGClean     = mk_chk(p, ID_G_CLEAN,     L"Clean Mode (Disable adult text)", 448, 74, 420, 22);
    g.hGBankXfer  = mk_chk(p, ID_G_BANK_XFER, L"Allow Bank Gold Transfers", 448, 102, 420, 22);
    g.hGIntroAnsi = mk_chk(p, ID_G_INTRO_ANSI,L"Intro ANSIs Enabled (NOANSI.DAT)", 448, 130, 420, 22);
    g.hGNpcChat   = mk_chk(p, ID_G_NPC_CHAT,  L"Inn NPC Chatter Enabled (NOCHAT.DAT)", 448, 158, 420, 22);
    g.hGDel1XP    = mk_chk(p, ID_G_DEL_1XP,   L"Delete 1-XP Players at Maint (LORDEXT)", 448, 186, 420, 22);
    g.hGKickSame  = mk_chk(p, ID_G_KICK_SAME, L"Kick Old Player on Same Node (LORDEXT)", 448, 214, 420, 22);
    g.hGGameOver  = mk_chk(p, ID_G_GAMEOVER,  L"Game Won Lock (GAMEOVER.DAT)", 448, 242, 420, 22);

    mk_group(p, L"Score Files, GSZ & Last Winner", 16, 290, 874, 156);
    mk_label(p, L"ANSI Score Path:", 32, 322, 140, 24);
    g.hGScoreAns = mk_edit(p, ID_G_SCORE_ANS, 176, 322, 694, 24, 0);
    mk_label(p, L"ASCII Score Path:", 32, 352, 140, 24);
    g.hGScoreAsc = mk_edit(p, ID_G_SCORE_ASC, 176, 352, 694, 24, 0);
    mk_label(p, L"GSZ.EXE Path:", 32, 382, 140, 24);
    g.hGGszPath = mk_edit(p, ID_G_GSZ_PATH, 176, 382, 694, 24, 0);
    mk_label(p, L"Last Winner:", 32, 412, 140, 24);
    g.hGWinner = mk_edit(p, ID_G_WINNER, 176, 412, 694, 24, 0);

    mk_group(p, L"Registration", 16, 458, 874, 96);
    mk_label(p, L"Credit / Reg Name:", 32, 490, 140, 24);
    g.hGRegName = mk_edit(p, ID_G_REG_NAME, 176, 490, 694, 24, 0);
    mk_label(p, L"Reg Code (5 nums):", 32, 520, 140, 24);
    for (int i = 0; i < 5; i++) {
        g.hGReg[i] = mk_edit(p, ID_G_REG1 + i, 176 + i * 140, 520, 130, 24, ES_NUMBER);
    }

    g.hGApply  = mk_btn(p, ID_G_APPLY,  L"Apply Changes", 16, 566, 136, 32);
    g.hGRevert = mk_btn(p, ID_G_REVERT, L"Revert",        162, 566, 96, 32);

    mk_btn(p, ID_G_BTN_ONNOW_OFF,    L"Turn 'On Now' Off (All)", 384, 566, 176, 32);
    mk_btn(p, ID_G_BTN_FIX_MARRIAGE, L"Fix Marriage Problems",   570, 566, 176, 32);
    mk_btn(p, ID_G_BTN_RESET_GAME,   L"Reset Game...",           756, 566, 134, 32);
}

static void build_tab_nodes(HWND p) {
    g.hNList = mk_listview(p, ID_N_LIST, 12, 12, 224, 490, L"Node", 110, L"Type", 96);
    mk_btn(p, ID_N_ADD, L"+ Add Node", 12, 512, 108, 30);
    mk_btn(p, ID_N_DEL, L"Delete Node", 128, 512, 108, 30);

    int rx = 256;
    mk_label(p, L"Node Number:", rx, 34, 140, 20);
    g.hNNum = mk_edit(p, ID_N_NUM, rx + 148, 31, 80, 24, ES_NUMBER);
    mk_label(p, L"BBS Name:", rx, 66, 140, 20);
    g.hNBbsName = mk_edit(p, ID_N_BBSNAME, rx + 148, 63, 320, 24, 0);
    mk_label(p, L"BBS Software:", rx, 98, 140, 20);
    g.hNBbsType = mk_combo(p, ID_N_BBSTYPE, rx + 148, 95, 180, 220, CBS_DROPDOWN);
    for (int i = 0; i < BBS_TYPE_COUNT; i++) SendMessageW(g.hNBbsType, CB_ADDSTRING, 0, (LPARAM)BBS_TYPES[i]);
    mk_label(p, L"Path To Drop File:", rx, 130, 140, 20);
    g.hNBbsDrop = mk_edit(p, ID_N_BBSDROP, rx + 148, 127, 320, 24, 0);
    mk_group(p, L"BBS & Dropfile", rx - 10, 8, 500, 156);

    mk_label(p, L"Fossil / Internal:", rx, 198, 140, 20);
    g.hNFossil = mk_combo(p, ID_N_FOSSIL, rx + 148, 195, 220, 120, 0);
    SendMessageW(g.hNFossil, CB_ADDSTRING, 0, (LPARAM)L"Internal Com Routines");
    SendMessageW(g.hNFossil, CB_ADDSTRING, 0, (LPARAM)L"Regular FOSSIL Driver");
    SendMessageW(g.hNFossil, CB_ADDSTRING, 0, (LPARAM)L"Extended FOSSIL Driver");

    mk_label(p, L"Locked Baud (0=off):", rx, 230, 140, 20);
    g.hNLockBaud = mk_edit(p, ID_N_LOCKBAUD, rx + 148, 227, 110, 24, ES_NUMBER);
    mk_label(p, L"Comport Mode:", rx, 262, 140, 20);
    g.hNComMode = mk_combo(p, ID_N_COMMODE, rx + 148, 259, 220, 120, 0);
    SendMessageW(g.hNComMode, CB_ADDSTRING, 0, (LPARAM)L"Read From Drop File");
    SendMessageW(g.hNComMode, CB_ADDSTRING, 0, (LPARAM)L"Standard COM Port #");
    SendMessageW(g.hNComMode, CB_ADDSTRING, 0, (LPARAM)L"Nonstandard (Port/IRQ/Hex)");

    mk_label(p, L"COM Port #:", rx, 294, 140, 20);
    g.hNComNum = mk_edit(p, ID_N_COMNUM, rx + 148, 291, 80, 24, ES_NUMBER);
    mk_label(p, L"Nonstandard Addr:", rx, 326, 140, 20);
    g.hNNonStd = mk_edit(p, ID_N_NONSTD, rx + 148, 323, 180, 24, 0);
    mk_group(p, L"Serial / FOSSIL", rx - 10, 172, 500, 184);

    g.hNOpen   = mk_chk(p, ID_N_OPEN,   L"Send Open Comports",     rx,       386, 200, 22);
    g.hNReset  = mk_chk(p, ID_N_RESET,  L"Send Reset Comports",    rx + 220, 386, 200, 22);
    g.hNAnsi   = mk_chk(p, ID_N_ANSI,   L"Special ANSI Settings",  rx,       414, 200, 22);
    g.hNDirect = mk_chk(p, ID_N_DIRECT, L"Direct Screen Writes",   rx + 220, 414, 200, 22);
    g.hNStatus = mk_chk(p, ID_N_STATUS, L"Status Bar Enabled",     rx,       442, 200, 22);

    mk_label(p, L"Stat Fore / Back:", rx, 474, 140, 20);
    g.hNStatFore = mk_edit(p, ID_N_STATFORE, rx + 148, 471, 50, 24, ES_NUMBER);
    g.hNStatBack = mk_edit(p, ID_N_STATBACK, rx + 206, 471, 50, 24, ES_NUMBER);
    mk_label(p, L"Tasker / Xtra:", rx + 270, 474, 96, 20);
    g.hNTasker   = mk_edit(p, ID_N_TASKER,   rx + 370, 471, 46, 24, ES_NUMBER);
    g.hNXtraTask = mk_edit(p, ID_N_XTRATASK, rx + 422, 471, 46, 24, ES_NUMBER);
    mk_group(p, L"Display & Flags", rx - 10, 364, 500, 140);

    mk_btn(p, ID_N_APPLY,  L"Apply Node", rx - 10, 512, 120, 30);
    mk_btn(p, ID_N_REVERT, L"Revert",     rx + 120, 512, 90, 30);
    lord_sink_groupboxes(p);
}

static void build_tab_players(HWND p) {
    g.hPSearch = mk_edit(p, ID_P_SEARCH, 12, 12, 224, 24, 0);
    SendMessageW(g.hPSearch, EM_SETCUEBANNER, FALSE, (LPARAM)L"Search players...");
    g.hPList = mk_listview(p, ID_P_LIST, 12, 42, 224, 426, L"Player", 160, L"Lvl", 48);
    mk_btn(p, ID_P_ADD, L"+ Add", 12, 476, 108, 28);
    mk_btn(p, ID_P_DEL, L"Delete", 128, 476, 108, 28);
    mk_btn(p, ID_P_NEWDAY, L"New Day (User)", 12, 510, 108, 28);
    mk_btn(p, ID_P_NEWDAY_ALL, L"New Day (All)", 128, 510, 108, 28);

    int rx = 250;
    g.hPSubBtn[0] = CreateWindowW(L"BUTTON", L"Profile & Combat", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                  rx, 12, 150, 28, p, (HMENU)ID_PSUB_BTN0, GetModuleHandleW(NULL), NULL);
    g.hPSubBtn[1] = CreateWindowW(L"BUTTON", L"Wealth, Daily & Skills", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                  rx + 156, 12, 170, 28, p, (HMENU)ID_PSUB_BTN1, GetModuleHandleW(NULL), NULL);
    SendMessageW(g.hPSubBtn[0], WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    SendMessageW(g.hPSubBtn[1], WM_SETFONT, (WPARAM)g.font_ui, TRUE);

    /* Subpane 0: Profile & Combat */
    g.hPSubProf = CreateWindowW(L"LordPanel", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, rx, 46, 620, 456, p, NULL, GetModuleHandleW(NULL), NULL);
    HWND s0 = g.hPSubProf;
    mk_label(s0, L"Handle (` codes):", 10, 18, 120, 20);
    g.hPName = mk_edit(s0, ID_P_NAME, 134, 15, 210, 24, 0);
    mk_label(s0, L"Real Name:", 10, 50, 120, 20);
    g.hPRealName = mk_edit(s0, ID_P_REALNAME, 134, 47, 290, 24, 0);
    mk_label(s0, L"Level:", 10, 82, 120, 20);
    g.hPLevel = mk_edit(s0, ID_P_LEVEL, 134, 79, 70, 24, ES_NUMBER);
    mk_label(s0, L"Class:", 220, 82, 50, 20);
    g.hPClass = mk_combo(s0, ID_P_CLASS, 274, 79, 150, 120, 0);
    SendMessageW(g.hPClass, CB_ADDSTRING, 0, (LPARAM)L"Death Knight");
    SendMessageW(g.hPClass, CB_ADDSTRING, 0, (LPARAM)L"Mystical");
    SendMessageW(g.hPClass, CB_ADDSTRING, 0, (LPARAM)L"Thieving");

    g.hPSexM = CreateWindowW(L"BUTTON", L"Male", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_AUTORADIOBUTTON | WS_GROUP,
                             450, 17, 70, 22, s0, (HMENU)ID_P_SEX_M, GetModuleHandleW(NULL), NULL);
    g.hPSexF = CreateWindowW(L"BUTTON", L"Female", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_AUTORADIOBUTTON,
                             526, 17, 80, 22, s0, (HMENU)ID_P_SEX_F, GetModuleHandleW(NULL), NULL);
    SendMessageW(g.hPSexM, WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    SendMessageW(g.hPSexF, WM_SETFONT, (WPARAM)g.font_ui, TRUE);

    mk_label(s0, L"Hit Points:", 10, 126, 120, 20); g.hPHP    = mk_edit(s0, ID_P_HP, 134, 123, 90, 24, ES_NUMBER);
    mk_label(s0, L"Hit Max:",    240, 126, 90, 20); g.hPHPMax = mk_edit(s0, ID_P_HPMAX, 334, 123, 90, 24, ES_NUMBER);
    mk_label(s0, L"Experience:", 10, 158, 120, 20); g.hPExp   = mk_edit(s0, ID_P_EXP, 134, 155, 130, 24, ES_NUMBER);
    mk_label(s0, L"Charm:",      280, 158, 60, 20); g.hPCharm = mk_edit(s0, ID_P_CHARM, 344, 155, 80, 24, ES_NUMBER);
    mk_label(s0, L"Strength:",   10, 190, 120, 20); g.hPStr   = mk_edit(s0, ID_P_STR, 134, 187, 90, 24, ES_NUMBER);
    mk_label(s0, L"Defense:",    240, 190, 90, 20); g.hPDef   = mk_edit(s0, ID_P_DEF, 334, 187, 90, 24, ES_NUMBER);

    mk_label(s0, L"Weapon #:", 10, 234, 120, 20);
    g.hPWepNum = mk_combo(s0, ID_P_WEPNUM, 134, 231, 170, 240, 0);
    for (int i = 0; i <= 15; i++) {
        wchar_t wl[48]; swprintf(wl, 48, L"%d - %ls", i, LORD_WEAPONS[i]);
        SendMessageW(g.hPWepNum, CB_ADDSTRING, 0, (LPARAM)wl);
    }
    g.hPWep = mk_edit(s0, ID_P_WEP, 314, 231, 190, 24, 0);

    mk_label(s0, L"Armour #:", 10, 266, 120, 20);
    g.hPArmNum = mk_combo(s0, ID_P_ARMNUM, 134, 263, 170, 240, 0);
    for (int i = 0; i <= 15; i++) {
        wchar_t al[48]; swprintf(al, 48, L"%d - %ls", i, LORD_ARMOURS[i]);
        SendMessageW(g.hPArmNum, CB_ADDSTRING, 0, (LPARAM)al);
    }
    g.hPArm = mk_edit(s0, ID_P_ARM, 314, 263, 190, 24, 0);

    mk_label(s0, L"Name DOS Preview:", 10, 306, 150, 20);
    g.hPPreview = CreateWindowW(L"BUTTON", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                10, 330, 494, 42, s0, (HMENU)ID_P_PREVIEW, GetModuleHandleW(NULL), NULL);

    /* Subpane 1: Wealth, Daily & Skills */
    g.hPSubFlags = CreateWindowW(L"LordPanel", L"", WS_CHILD | WS_CLIPSIBLINGS, rx, 46, 620, 456, p, NULL, GetModuleHandleW(NULL), NULL);
    HWND s1 = g.hPSubFlags;
    mk_label(s1, L"Gold in Hand:", 10, 14, 110, 20); g.hPGold   = mk_edit(s1, ID_P_GOLD, 124, 11, 120, 24, ES_NUMBER);
    mk_label(s1, L"Gold in Bank:", 260, 14, 100, 20); g.hPBank   = mk_edit(s1, ID_P_BANK, 364, 11, 120, 24, ES_NUMBER);
    mk_label(s1, L"Gems:",         10, 46, 110, 20); g.hPGem    = mk_edit(s1, ID_P_GEM, 124, 43, 80, 24, ES_NUMBER);
    mk_label(s1, L"Forest Fights:",260, 46, 100, 20); g.hPFights = mk_edit(s1, ID_P_FIGHTS, 364, 43, 80, 24, ES_NUMBER);
    mk_label(s1, L"Human Fights:", 10, 78, 110, 20); g.hPHuman  = mk_edit(s1, ID_P_HUMAN, 124, 75, 80, 24, ES_NUMBER);
    mk_label(s1, L"Player Kills:", 260, 78, 100, 20); g.hPKills  = mk_edit(s1, ID_P_KILLS, 364, 75, 80, 24, ES_NUMBER);
    mk_label(s1, L"Dragon Wins:",  10, 110, 110, 20); g.hPKing   = mk_edit(s1, ID_P_KING, 124, 107, 80, 24, ES_NUMBER);
    mk_label(s1, L"Times Laid:",   260, 110, 100, 20); g.hPLays   = mk_edit(s1, ID_P_LAYS, 364, 107, 80, 24, ES_NUMBER);
    mk_label(s1, L"Kids:",         10, 142, 110, 20); g.hPKids   = mk_edit(s1, ID_P_KIDS, 124, 139, 80, 24, ES_NUMBER);
    mk_label(s1, L"Married To #:", 260, 142, 100, 20); g.hPMarried= mk_edit(s1, ID_P_MARRIED, 364, 139, 80, 24, 0);

    g.hPHorse       = mk_chk(s1, ID_P_HORSE,        L"Has Horse",       10, 178, 120, 22);
    g.hPDead        = mk_chk(s1, ID_P_DEAD,         L"Dead",            140, 178, 90, 22);
    g.hPInn         = mk_chk(s1, ID_P_INN,          L"Staying at Inn",  240, 178, 130, 22);
    g.hPOnNow       = mk_chk(s1, ID_P_ON_NOW,       L"On Now",          380, 178, 100, 22);
    g.hPHighSpirits = mk_chk(s1, ID_P_HIGH_SPIRITS, L"High Spirits",    10, 206, 120, 22);
    g.hPSpecial     = mk_chk(s1, ID_P_SPECIAL,      L"Special Done",    140, 206, 120, 22);
    g.hPSeenMaster  = mk_chk(s1, ID_P_SEEN_MASTER,  L"Seen Master",     270, 206, 110, 22);
    g.hPSeenDragon  = mk_chk(s1, ID_P_SEEN_DRAGON,  L"Seen Dragon",     390, 206, 110, 22);
    g.hPSeenViolet  = mk_chk(s1, ID_P_SEEN_VIOLET,  L"Seen Violet",     10, 234, 120, 22);
    g.hPSeenBard    = mk_chk(s1, ID_P_SEEN_BARD,    L"Seen Bard",       140, 234, 110, 22);
    g.hPFlirted     = mk_chk(s1, ID_P_FLIRTED,      L"Flirted Today",   270, 234, 120, 22);

    mk_label(s1, L"DK Skill / Uses:",   10, 274, 120, 20);
    g.hPSkillW = mk_edit(s1, ID_P_SKILLW, 134, 271, 60, 24, ES_NUMBER);
    g.hPLevelW = mk_edit(s1, ID_P_LEVELW, 202, 271, 60, 24, ES_NUMBER);
    mk_label(s1, L"Mystic Skill / Uses:", 10, 306, 120, 20);
    g.hPSkillM = mk_edit(s1, ID_P_SKILLM, 134, 303, 60, 24, ES_NUMBER);
    g.hPLevelM = mk_edit(s1, ID_P_LEVELM, 202, 303, 60, 24, ES_NUMBER);
    mk_label(s1, L"Thief Skill / Uses:", 10, 338, 120, 20);
    g.hPSkillT = mk_edit(s1, ID_P_SKILLT, 134, 335, 60, 24, ES_NUMBER);
    g.hPLevelT = mk_edit(s1, ID_P_LEVELT, 202, 335, 60, 24, ES_NUMBER);

    mk_label(s1, L"Last Day On:", 290, 274, 100, 20); g.hPTimeDay   = mk_edit(s1, ID_P_TIME_DAY, 396, 271, 80, 24, ES_NUMBER);
    mk_label(s1, L"Time On:",     290, 306, 100, 20); g.hPTimeOn    = mk_edit(s1, ID_P_TIME_ON, 396, 303, 80, 24, 0);
    mk_label(s1, L"Last Res Day:",290, 338, 100, 20); g.hPLastAlive = mk_edit(s1, ID_P_LAST_ALIVE, 396, 335, 80, 24, ES_NUMBER);

    mk_btn(p, ID_P_APPLY,  L"Apply Player", rx, 510, 120, 28);
    mk_btn(p, ID_P_REVERT, L"Revert",       rx + 128, 510, 90, 28);
    mk_btn(p, ID_P_ONNOW_ALL_OFF, L"All 'On Now' Off", rx + 228, 510, 130, 28);
}

static void build_tab_monsters(HWND p) {
    g.hMSearch = mk_edit(p, ID_M_SEARCH, 16, 14, 240, 26, 0);
    SendMessageW(g.hMSearch, EM_SETCUEBANNER, FALSE, (LPARAM)L"Search monsters...");
    g.hMList = mk_listview(p, ID_M_LIST, 16, 46, 240, 524, L"Monster", 172, L"Lvl", 48);

    int rx = 274;
    mk_group(p, L"Monster Details (LENEMY.DAT)", rx, 12, 616, 232);
    mk_label(p, L"Monster Name:", rx + 16, 46, 124, 24);
    g.hMName = mk_edit(p, ID_M_NAME, rx + 146, 46, 452, 24, 0);
    mk_label(p, L"Weapon:", rx + 16, 78, 124, 24);
    g.hMWep = mk_edit(p, ID_M_WEP, rx + 146, 78, 452, 24, 0);
    mk_label(p, L"Power Kill Msg:", rx + 16, 110, 124, 24);
    g.hMDeath = mk_edit(p, ID_M_DEATH, rx + 146, 110, 452, 24, 0);

    mk_label(p, L"Strength:", rx + 16, 152, 124, 24);
    g.hMStr  = mk_edit(p, ID_M_STR, rx + 146, 152, 140, 24, ES_NUMBER);
    mk_label(p, L"Hit Points:", rx + 312, 152, 96, 24);
    g.hMHP   = mk_edit(p, ID_M_HP, rx + 412, 152, 140, 24, ES_NUMBER);
    mk_label(p, L"Gold:", rx + 16, 186, 124, 24);
    g.hMGold = mk_edit(p, ID_M_GOLD, rx + 146, 186, 140, 24, ES_NUMBER);
    mk_label(p, L"Experience:", rx + 312, 186, 96, 24);
    g.hMExp  = mk_edit(p, ID_M_EXP, rx + 412, 186, 140, 24, ES_NUMBER);

    mk_group(p, L"DOS ANSI Preview", rx, 256, 616, 150);
    g.hMPreview = CreateWindowW(L"BUTTON", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                rx + 16, 290, 584, 100, p, (HMENU)ID_M_PREVIEW, GetModuleHandleW(NULL), NULL);

    mk_btn(p, ID_M_APPLY,  L"Apply Monster", rx, 420, 136, 32);
    mk_btn(p, ID_M_REVERT, L"Revert",        rx + 146, 420, 96, 32);
}

static void build_tab_igms(HWND p) {
    g.hIList = mk_listview(p, ID_I_LIST, 12, 12, 320, 230, L"IGM Display Name", 180, L"Command", 128);
    mk_btn(p, ID_I_ADD, L"+ Add IGM", 12, 250, 100, 28);
    mk_btn(p, ID_I_DEL, L"Remove",    120, 250, 100, 28);
    mk_btn(p, ID_I_UP,  L"Move Up",   228, 250, 104, 28);

    int rx = 352;
    mk_label(p, L"Command (* = node):", rx, 34, 140, 20);
    g.hICmd = mk_edit(p, ID_I_CMD, rx, 56, 360, 24, 0);
    mk_label(p, L"Display Name (` codes):", rx, 88, 160, 20);
    g.hIName = mk_edit(p, ID_I_NAME, rx, 110, 360, 24, 0);
    g.hIPreview = CreateWindowW(L"BUTTON", L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | BS_OWNERDRAW,
                                rx, 144, 360, 44, p, (HMENU)ID_I_PREVIEW, GetModuleHandleW(NULL), NULL);
    mk_btn(p, ID_I_APPLY, L"Apply IGM", rx, 200, 110, 28);
    mk_group(p, L"3rd Party IGMs (3RDPARTY.DAT)", rx - 12, 8, 386, 234);

    mk_label(p, L"Required Access Level (IGMSEC.INI):", 20, 314, 230, 20);
    g.hISecLevel = mk_edit(p, ID_I_SEC_LEVEL, 256, 311, 80, 24, ES_NUMBER);
    mk_label(p, L"Denial Message:", 20, 344, 140, 20);
    g.hISecMsg = mk_edit(p, ID_I_SEC_MSG, 20, 366, 340, 120, ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL);
    mk_group(p, L"IGM Security", 12, 290, 360, 210);

    mk_label(p, L"Locked-Out Players (LOCKOUT.DAT):", 394, 314, 260, 20);
    g.hILockout = mk_edit(p, ID_I_LOCKOUT, 394, 338, 330, 148, ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL);
    mk_group(p, L"Player Lockout", 384, 290, 354, 210);

    mk_btn(p, ID_I_SAVE_SEC, L"Save All IGMs & Security", 12, 510, 180, 30);
    lord_sink_groupboxes(p);
}

static void build_tab_text_time(HWND p) {
    mk_group(p, L"Game Clock (time.dat)", 16, 12, 874, 82);
    mk_label(p, L"Current Game Day:", 32, 48, 150, 24);
    g.hTDay = mk_edit(p, ID_T_DAY, 190, 48, 110, 24, ES_NUMBER);
    mk_btn(p, ID_T_SAVE_DAY, L"Save Day", 314, 46, 110, 28);

    mk_group(p, L"Swear Patrol & Sayings (CP437)", 16, 108, 874, 468);
    mk_label(p, L"Select Text File:", 32, 144, 130, 24);
    g.hTFileCombo = mk_combo(p, ID_T_FILE_COMBO, 170, 144, 240, 180, 0);
    for (int i = 0; i < TEXT_FILE_COUNT; i++) SendMessageW(g.hTFileCombo, CB_ADDSTRING, 0, (LPARAM)TEXT_FILES[i]);
    SendMessageW(g.hTFileCombo, CB_SETCURSEL, 0, 0);
    mk_btn(p, ID_T_SAVE_TEXT, L"Save Text File", 424, 142, 130, 28);

    g.hTTextEdit = mk_edit(p, ID_T_TEXT_EDIT, 32, 182, 842, 378, ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL);
    SendMessageW(g.hTTextEdit, WM_SETFONT, (WPARAM)g.font_mono, TRUE);
}

/* ------------------------------------------------------------------------- */
/* Layout & Tab Switching                                                    */
/* ------------------------------------------------------------------------- */

static void switch_tab(int idx) {
    if (idx < 0 || idx > 5) return;
    g.cur_tab = idx;
    for (int i = 0; i < 6; i++) {
        ShowWindow(g.hPanes[i], i == idx ? SW_SHOW : SW_HIDE);
        if (g.hNavBtn[i]) InvalidateRect(g.hNavBtn[i], NULL, FALSE);
    }
    RedrawWindow(g.hPanes[idx], NULL, NULL, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

static void switch_player_subtab(int sub) {
    g.player_subtab = sub;
    ShowWindow(g.hPSubProf, sub == 0 ? SW_SHOW : SW_HIDE);
    ShowWindow(g.hPSubFlags, sub == 1 ? SW_SHOW : SW_HIDE);
    InvalidateRect(g.hPSubBtn[0], NULL, FALSE);
    InvalidateRect(g.hPSubBtn[1], NULL, FALSE);
}

static void layout_window(void) {
    RECT rc;
    GetClientRect(g.hwnd, &rc);
    int w = rc.right, h = rc.bottom;
    int status_h = 26;
    MoveWindow(g.hToolbar, 0, 0, w, LORD_TOOLBAR_H, TRUE);
    MoveWindow(g.hNav, 0, LORD_TOOLBAR_H, LORD_NAV_W, h - LORD_TOOLBAR_H - status_h, TRUE);
    MoveWindow(g.hStatus, 0, h - status_h, w, status_h, TRUE);
    int parts[2] = { w - 180, -1 };
    SendMessageW(g.hStatus, SB_SETPARTS, 2, (LPARAM)parts);
    SendMessageW(g.hStatus, SB_SETTEXTW, 1, (LPARAM)L"LORD 4.07/4.08");

    for (int i = 0; i < 6; i++) {
        MoveWindow(g.hPanes[i], LORD_NAV_W, LORD_TOOLBAR_H,
                   w - LORD_NAV_W, h - LORD_TOOLBAR_H - status_h, TRUE);
    }
}

static LRESULT CALLBACK nav_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_ERASEBKGND) return lord_sidebar_erase(hwnd, (HDC)wp);
    if (msg == WM_CTLCOLORSTATIC || msg == WM_CTLCOLORBTN) return lord_handle_ctlcolor((HWND)lp, (HDC)wp, msg);
    if (msg == WM_DRAWITEM) {
        const DRAWITEMSTRUCT *dis = (const DRAWITEMSTRUCT *)lp;
        int id = (int)dis->CtlID;
        if (id >= ID_NAV_BASE && id < ID_NAV_BASE + 6) {
            int idx = id - ID_NAV_BASE;
            int sel = (idx == g.cur_tab);
            RECT r = dis->rcItem;
            FillRect(dis->hDC, &r, g_th.br_sidebar);
            if (sel) {
                RECT card = r; InflateRect(&card, -10, -2);
                lord_fill_round_rect(dis->hDC, &card, g_th.c.accent_soft, g_th.c.border, 8);
                RECT pill = { card.left + 1, card.top + 7, card.left + 4, card.bottom - 7 };
                HBRUSH pb = CreateSolidBrush(g_th.c.accent);
                FillRect(dis->hDC, &pill, pb);
                DeleteObject(pb);
            }
            wchar_t txt[64];
            GetWindowTextW(dis->hwndItem, txt, 64);
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, sel ? g_th.c.text : g_th.c.text_muted);
            HFONT of = (HFONT)SelectObject(dis->hDC, sel ? g.font_bold : g.font_ui);
            RECT tr = r; tr.left += 22;
            DrawTextW(dis->hDC, txt, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, of);
            return TRUE;
        }
    }
    if (msg == WM_COMMAND) {
        int id = LOWORD(wp);
        if (id >= ID_NAV_BASE && id < ID_NAV_BASE + 6) {
            switch_tab(id - ID_NAV_BASE);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK panel_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_ERASEBKGND) {
        HDC hdc = (HDC)wp;
        lord_panel_erase(hwnd, hdc);
        if (hwnd == g.hPanes[0]) {
            lord_draw_card(hdc, 16, 12, 400, 266);
            lord_draw_card(hdc, 430, 12, 460, 266);
            lord_draw_card(hdc, 16, 290, 874, 156);
            lord_draw_card(hdc, 16, 458, 874, 96);
        } else if (hwnd == g.hPanes[1]) {
            lord_draw_card(hdc, 246, 8, 500, 156);
            lord_draw_card(hdc, 246, 172, 500, 184);
            lord_draw_card(hdc, 246, 364, 500, 140);
        } else if (hwnd == g.hPanes[3]) {
            lord_draw_card(hdc, 274, 12, 616, 232);
            lord_draw_card(hdc, 274, 256, 616, 150);
        } else if (hwnd == g.hPanes[4]) {
            lord_draw_card(hdc, 340, 8, 386, 234);
            lord_draw_card(hdc, 12, 290, 360, 210);
            lord_draw_card(hdc, 384, 290, 354, 210);
        } else if (hwnd == g.hPanes[5]) {
            lord_draw_card(hdc, 16, 12, 874, 82);
            lord_draw_card(hdc, 16, 108, 874, 468);
        } else if (hwnd == g.hPSubProf || hwnd == g.hPSubFlags) {
            RECT rc; GetClientRect(hwnd, &rc);
            lord_draw_card(hdc, 0, 0, rc.right, rc.bottom);
        }
        return 1;
    }
    if (msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX ||
        msg == WM_CTLCOLORSTATIC || msg == WM_CTLCOLORBTN) {
        return lord_handle_ctlcolor((HWND)lp, (HDC)wp, msg);
    }
    if (msg == WM_DRAWITEM) {
        const DRAWITEMSTRUCT *dis = (const DRAWITEMSTRUCT *)lp;
        if (dis->CtlID == ID_P_PREVIEW) {
            wchar_t buf[64]; get_text_w(g.hPName, buf, 64);
            draw_lord_preview(dis->hDC, &dis->rcItem, buf, g.font_mono);
            return TRUE;
        }
        if (dis->CtlID == ID_M_PREVIEW) {
            wchar_t n[128], w[128], d[128], comb[400];
            get_text_w(g.hMName, n, 128); get_text_w(g.hMWep, w, 128); get_text_w(g.hMDeath, d, 128);
            swprintf(comb, 400, L"%ls\nWeapon: %ls\n%ls", n, w, d);
            draw_lord_preview(dis->hDC, &dis->rcItem, comb, g.font_mono);
            return TRUE;
        }
        if (dis->CtlID == ID_I_PREVIEW) {
            wchar_t buf[260]; get_text_w(g.hIName, buf, 260);
            draw_lord_preview(dis->hDC, &dis->rcItem, buf, g.font_mono);
            return TRUE;
        }
        if (dis->CtlID == ID_PSUB_BTN0 || dis->CtlID == ID_PSUB_BTN1) {
            int idx = (int)(dis->CtlID - ID_PSUB_BTN0);
            int sel = (idx == g.player_subtab);
            RECT r = dis->rcItem;
            lord_fill_round_rect(dis->hDC, &r, sel ? g_th.c.accent_soft : g_th.c.btn,
                                 sel ? g_th.c.accent : g_th.c.btn_border, 6);
            wchar_t txt[64]; GetWindowTextW(dis->hwndItem, txt, 64);
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, sel ? g_th.c.text : g_th.c.text_muted);
            HFONT of = (HFONT)SelectObject(dis->hDC, g.font_ui);
            DrawTextW(dis->hDC, txt, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, of);
            return TRUE;
        }
        return lord_handle_draw_item(dis);
    }
    if (msg == WM_NOTIFY) {
        NMHDR *nm = (NMHDR *)lp;
        if (!g.suppress_notify && nm->code == LVN_ITEMCHANGED) {
            NMLISTVIEW *lv = (NMLISTVIEW *)lp;
            if ((lv->uNewState & LVIS_SELECTED) && !(lv->uOldState & LVIS_SELECTED)) {
                if (nm->idFrom == ID_N_LIST && lv->iItem >= 0 && lv->iItem < g.node_count) {
                    g.sel_node = lv->iItem;
                    populate_node_fields();
                } else if (nm->idFrom == ID_P_LIST && lv->iItem >= 0 && lv->iItem < g.player_filt_count) {
                    g.sel_player = g.player_filt[lv->iItem];
                    populate_player_fields();
                } else if (nm->idFrom == ID_M_LIST && lv->iItem >= 0 && lv->iItem < g.monster_filt_count) {
                    g.sel_monster = g.monster_filt[lv->iItem];
                    populate_monster_fields();
                } else if (nm->idFrom == ID_I_LIST && lv->iItem >= 0 && lv->iItem < g.igm_count) {
                    g.sel_igm = lv->iItem;
                    populate_igm_fields();
                }
            }
        }
    }
    if (msg == WM_COMMAND) {
        int id = LOWORD(wp), code = HIWORD(wp);
        if (code == EN_SETFOCUS) {
            g.hLastEdit = (HWND)lp;
            g.last_edit_max = (id == ID_P_NAME || id == ID_P_WEP || id == ID_P_ARM) ? 20
                            : (id == ID_M_NAME || id == ID_M_WEP) ? 60
                            : (id == ID_M_DEATH) ? 100
                            : (id == ID_G_WINNER) ? 146 : 60;
        }
        if (!g.suppress_notify && code == EN_CHANGE) {
            if (id == ID_P_SEARCH) { populate_player_list(); return 0; }
            if (id == ID_M_SEARCH) { populate_monster_list(); return 0; }
            if (id == ID_P_NAME && g.hPPreview) InvalidateRect(g.hPPreview, NULL, FALSE);
            if ((id == ID_M_NAME || id == ID_M_WEP || id == ID_M_DEATH) && g.hMPreview) InvalidateRect(g.hMPreview, NULL, FALSE);
            if (id == ID_I_NAME && g.hIPreview) InvalidateRect(g.hIPreview, NULL, FALSE);
        }
        if (!g.suppress_notify && code == CBN_SELCHANGE) {
            if (id == ID_P_WEPNUM) {
                int wn = (int)SendMessageW(g.hPWepNum, CB_GETCURSEL, 0, 0);
                if (wn >= 0 && wn <= 15) SetWindowTextW(g.hPWep, LORD_WEAPONS[wn]);
            } else if (id == ID_P_ARMNUM) {
                int an = (int)SendMessageW(g.hPArmNum, CB_GETCURSEL, 0, 0);
                if (an >= 0 && an <= 15) SetWindowTextW(g.hPArm, LORD_ARMOURS[an]);
            } else if (id == ID_T_FILE_COMBO) {
                load_selected_text_file();
            }
        }
        switch (id) {
        case ID_G_APPLY:  apply_game_ui(); break;
        case ID_G_REVERT: populate_game_ui(); break;
        case ID_G_BTN_ONNOW_OFF:
        case ID_P_ONNOW_ALL_OFF:
            for (int i = 0; i < g.player_count; i++) g.players[i].raw[PL_OFF_ON_NOW] = 0;
            g.player_dirty = 1;
            populate_player_fields();
            update_nav_labels();
            set_status(L"Cleared 'On Now' flag for all players (save Players tab to persist).");
            break;
        case ID_G_BTN_FIX_MARRIAGE:
            if (MessageBoxW(g.hwnd, L"Unmarry all players and clear marriage links?", L"Fix Marriage Problems", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                for (int i = 0; i < g.player_count; i++) {
                    write_i16(g.players[i].raw, PL_OFF_MARRIED, -1);
                    write_i16(g.players[i].raw, PL_OFF_MARRIED_TO, -1);
                }
                g.player_dirty = 1;
                populate_player_fields();
                update_nav_labels();
                set_status(L"Unmarried all players (save Players tab to persist).");
            }
            break;
        case ID_G_BTN_RESET_GAME:
            if (MessageBoxW(g.hwnd, L"Reset ALL players (keep only Sysop/empty) and reset game day to 1?\nAutomatic backups will be created first.", L"Reset Everything", MB_YESNO | MB_ICONWARNING) == IDYES) {
                wchar_t p[MAX_PATH], err[256];
                g.game_day = 1;
                save_time_dat(g.time_path, 1, err, 256);
                swprintf(p, MAX_PATH, L"%ls\\GAMEOVER.DAT", g.data_dir);
                DeleteFileW(p);
                g.gameover_flag = 0;
                write_pstr_w(g.lord.raw, LORD_OFF_WINNER, LORD_WINNER_MAX, L"NO WINNER", L"Winner", err, 256);
                g.lord_dirty = 1;
                if (g.player_count > 1) g.player_count = 1;
                if (g.player_count == 1) player_new_day(0);
                g.player_dirty = 1;
                populate_game_ui();
                populate_player_list();
                populate_text_time_ui();
                update_nav_labels();
                set_status(L"Game reset prepared. Click Save All to commit.");
            }
            break;
        case ID_N_ADD: {
            int next_num = 1;
            for (int i = 0; i < g.node_count; i++) {
                if (g.nodes[i].node_num >= next_num) next_num = g.nodes[i].node_num + 1;
            }
            if (g.node_count == g.node_cap) {
                g.node_cap = g.node_cap ? g.node_cap * 2 : 16;
                g.nodes = (NodeConfig *)realloc(g.nodes, (size_t)g.node_cap * sizeof(NodeConfig));
            }
            NodeConfig nc;
            if (g.node_count > 0) {
                nc = g.nodes[g.node_count > 1 ? 1 : 0];
                nc.node_num = next_num;
                swprintf(nc.filename, 64, L"node%d.dat", next_num);
            } else {
                init_default_node(&nc, next_num);
            }
            nc.dirty = 1;
            g.sel_node = g.node_count;
            g.nodes[g.node_count++] = nc;
            populate_node_list();
            update_nav_labels();
            break;
        }
        case ID_N_DEL:
            if (g.sel_node >= 0 && g.sel_node < g.node_count) {
                wchar_t msg[128];
                swprintf(msg, 128, L"Remove %ls from list and delete from disk?", g.nodes[g.sel_node].filename);
                if (MessageBoxW(g.hwnd, msg, L"Delete Node", MB_YESNO | MB_ICONWARNING) == IDYES) {
                    wchar_t p[MAX_PATH], err[256];
                    swprintf(p, MAX_PATH, L"%ls\\%ls", g.data_dir, g.nodes[g.sel_node].filename);
                    backup_file_now(p, NULL, 0, err, 256);
                    DeleteFileW(p);
                    memmove(&g.nodes[g.sel_node], &g.nodes[g.sel_node + 1],
                            (size_t)(g.node_count - g.sel_node - 1) * sizeof(NodeConfig));
                    g.node_count--;
                    if (g.sel_node >= g.node_count) g.sel_node = g.node_count - 1;
                    populate_node_list();
                    update_nav_labels();
                }
            }
            break;
        case ID_N_APPLY:  apply_node_fields(); break;
        case ID_N_REVERT: populate_node_fields(); break;

        case ID_PSUB_BTN0: switch_player_subtab(0); break;
        case ID_PSUB_BTN1: switch_player_subtab(1); break;
        case ID_P_ADD: {
            if (g.player_count >= g.player_cap) {
                g.player_cap = g.player_cap ? g.player_cap * 2 : 32;
                g.players = (PlayerRec *)realloc(g.players, (size_t)g.player_cap * sizeof(PlayerRec));
            }
            PlayerRec pr; memset(&pr, 0, sizeof(pr));
            wchar_t err[256];
            write_pstr_w(pr.raw, PL_OFF_NAME, 20, L"New Warrior", L"Name", err, 256);
            write_pstr_w(pr.raw, PL_OFF_REALNAME, 50, L"New User", L"Real", err, 256);
            write_pstr_w(pr.raw, PL_OFF_WEP, 20, L"Stick", L"Wep", err, 256);
            write_pstr_w(pr.raw, PL_OFF_ARM, 20, L"Coat", L"Arm", err, 256);
            write_i16(pr.raw, PL_OFF_LEVEL, 1);
            write_i16(pr.raw, PL_OFF_HP, 20); write_i16(pr.raw, PL_OFF_HPMAX, 20);
            write_i16(pr.raw, PL_OFF_STR, 10); write_i16(pr.raw, PL_OFF_DEF, 1);
            write_i16(pr.raw, PL_OFF_WEPNUM, 1); write_i16(pr.raw, PL_OFF_ARMNUM, 1);
            write_i16(pr.raw, PL_OFF_FIGHTS, 15); write_i16(pr.raw, PL_OFF_HUMAN, 3);
            write_i16(pr.raw, PL_OFF_MARRIED, -1); write_i16(pr.raw, PL_OFF_MARRIED_TO, -1);
            pr.raw[PL_OFF_CLASS] = 1;
            g.sel_player = g.player_count;
            g.players[g.player_count++] = pr;
            g.player_dirty = 1;
            populate_player_list();
            update_nav_labels();
            break;
        }
        case ID_P_DEL:
            if (g.sel_player >= 0 && g.sel_player < g.player_count) {
                memmove(&g.players[g.sel_player], &g.players[g.sel_player + 1],
                        (size_t)(g.player_count - g.sel_player - 1) * sizeof(PlayerRec));
                g.player_count--;
                if (g.sel_player >= g.player_count) g.sel_player = g.player_count - 1;
                g.player_dirty = 1;
                populate_player_list();
                update_nav_labels();
            }
            break;
        case ID_P_NEWDAY:
            player_new_day(g.sel_player);
            g.player_dirty = 1;
            populate_player_fields();
            update_nav_labels();
            set_status(L"Granted New Day (+10% bank interest) to selected player.");
            break;
        case ID_P_NEWDAY_ALL:
            for (int i = 0; i < g.player_count; i++) player_new_day(i);
            g.player_dirty = 1;
            populate_player_fields();
            update_nav_labels();
            set_status(L"Granted New Day (+10% bank interest) to ALL players.");
            break;
        case ID_P_APPLY:  apply_player_fields(); break;
        case ID_P_REVERT: populate_player_fields(); break;

        case ID_M_APPLY:  apply_monster_fields(); break;
        case ID_M_REVERT: populate_monster_fields(); break;

        case ID_I_ADD: {
            g.igms = (IgmEntry *)realloc(g.igms, (size_t)(g.igm_count + 1) * sizeof(IgmEntry));
            IgmEntry e; memset(&e, 0, sizeof(e));
            wcscpy(e.cmd, L"C:\\LORD\\IGM\\MYIGM.EXE *");
            wcscpy(e.name, L"`9New `@IGM `2Module");
            g.sel_igm = g.igm_count;
            g.igms[g.igm_count++] = e;
            g.igm_dirty = 1;
            populate_igm_ui();
            update_nav_labels();
            break;
        }
        case ID_I_DEL:
            if (g.sel_igm >= 0 && g.sel_igm < g.igm_count) {
                memmove(&g.igms[g.sel_igm], &g.igms[g.sel_igm + 1],
                        (size_t)(g.igm_count - g.sel_igm - 1) * sizeof(IgmEntry));
                g.igm_count--;
                if (g.sel_igm >= g.igm_count) g.sel_igm = g.igm_count - 1;
                g.igm_dirty = 1;
                populate_igm_ui();
                update_nav_labels();
            }
            break;
        case ID_I_UP:
            if (g.sel_igm > 0 && g.sel_igm < g.igm_count) {
                IgmEntry tmp = g.igms[g.sel_igm - 1];
                g.igms[g.sel_igm - 1] = g.igms[g.sel_igm];
                g.igms[g.sel_igm] = tmp;
                g.sel_igm--;
                g.igm_dirty = 1;
                populate_igm_ui();
                update_nav_labels();
            }
            break;
        case ID_I_APPLY:
            if (g.sel_igm >= 0 && g.sel_igm < g.igm_count) {
                get_text_w(g.hICmd, g.igms[g.sel_igm].cmd, 260);
                get_text_w(g.hIName, g.igms[g.sel_igm].name, 260);
                g.igm_dirty = 1;
                populate_igm_ui();
                update_nav_labels();
            }
            break;
        case ID_I_SAVE_SEC: save_igm_tab(); break;
        case ID_T_SAVE_DAY:
        case ID_T_SAVE_TEXT: save_text_time_tab(); break;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK toolbar_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_ERASEBKGND) {
        RECT rc; GetClientRect(hwnd, &rc);
        FillRect((HDC)wp, &rc, g_th.br_toolbar);
        HPEN pen = CreatePen(PS_SOLID, 1, g_th.c.toolbar_border);
        HPEN op = (HPEN)SelectObject((HDC)wp, pen);
        MoveToEx((HDC)wp, 0, rc.bottom - 1, NULL);
        LineTo((HDC)wp, rc.right, rc.bottom - 1);
        SelectObject((HDC)wp, op);
        DeleteObject(pen);
        return 1;
    }
    if (msg == WM_CTLCOLORSTATIC) return lord_handle_ctlcolor((HWND)lp, (HDC)wp, msg);
    if (msg == WM_DRAWITEM) return lord_handle_draw_item((const DRAWITEMSTRUCT *)lp);
    if (msg == WM_COMMAND) return SendMessageW(g.hwnd, msg, wp, lp);
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void save_current_tab(void) {
    switch (g.cur_tab) {
    case 0: save_game_tab(); break;
    case 1: save_nodes_tab(); break;
    case 2: save_players_tab(); break;
    case 3: save_monsters_tab(); break;
    case 4: save_igm_tab(); break;
    case 5: save_text_time_tab(); break;
    }
}

static void save_all_tabs(void) {
    if (save_game_tab() && save_nodes_tab() && save_players_tab() &&
        save_monsters_tab() && save_igm_tab() && save_text_time_tab()) {
        set_status(L"Saved all modified LORD data files.");
    }
}

static LRESULT CALLBACK main_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_SIZE:
        layout_window();
        return 0;
    case WM_GETMINMAXINFO: {
        MINMAXINFO *mm = (MINMAXINFO *)lp;
        mm->ptMinTrackSize.x = 1140;
        mm->ptMinTrackSize.y = 750;
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_BTN_OPEN: {
            BROWSEINFOW bi = {0};
            bi.hwndOwner = hwnd;
            bi.lpszTitle = L"Select Legend of the Red Dragon folder";
            bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
            LPITEMIDLIST pidl = SHBrowseForFolderW(&bi);
            if (pidl) {
                wchar_t dir[MAX_PATH];
                if (SHGetPathFromIDListW(pidl, dir)) load_directory(dir);
                CoTaskMemFree(pidl);
            }
            return 0;
        }
        case ID_BTN_RELOAD:    load_directory(g.data_dir); return 0;
        case ID_BTN_SAVE_CUR:  save_current_tab(); return 0;
        case ID_BTN_SAVE_ALL:  save_all_tabs(); return 0;
        case ID_BTN_BACKUP: {
            wchar_t err[256];
            const wchar_t *files[] = { g.lord_path, g.player_path, g.monster_path, g.lordext_path, g.igm_path, g.time_path };
            int n = 0;
            for (int i = 0; i < 6; i++) {
                if (file_exists_w(files[i]) && backup_file_now(files[i], NULL, 0, err, 256)) n++;
            }
            wchar_t st[128];
            swprintf(st, 128, L"Created %d timestamped backup(s) in backups\\", n);
            set_status(st);
            return 0;
        }
        case ID_BTN_COLOR_EDIT: open_color_picker(); return 0;
        case ID_BTN_PATCH_DOS:  action_patch_dos_exes(); return 0;
        case ID_BTN_THEME:      lord_theme_toggle(hwnd, (HWND)lp); return 0;
        }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        lord_theme_free_brushes();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

/* ------------------------------------------------------------------------- */
/* Entry Point (GUI + --selftest)                                            */
/* ------------------------------------------------------------------------- */

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, LPWSTR lpCmd, int nShow) {
    (void)hPrev; (void)lpCmd;
    int argc = 0;
    LPWSTR *argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv && argc >= 2 && wcscmp(argv[1], L"--selftest") == 0) {
        if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) == FILE_TYPE_UNKNOWN) {
            if (!AttachConsole(ATTACH_PARENT_PROCESS)) AllocConsole();
            FILE *fp = NULL;
            freopen_s(&fp, "CONOUT$", "w", stdout);
        }
        const wchar_t *dir = (argc >= 3) ? argv[2] : L".";
        int rc = lord_selftest(dir);
        fflush(stdout);
        LocalFree(argv);
        return rc;
    }

    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    INITCOMMONCONTROLSEX ic = { sizeof(ic), ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES };
    InitCommonControlsEx(&ic);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = main_wnd_proc;
    wc.hInstance = hInst;
    wc.hIcon = LoadIconW(hInst, MAKEINTRESOURCEW(1));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"LordEditorMain";
    RegisterClassW(&wc);

    wc.lpfnWndProc = toolbar_proc;
    wc.hIcon = NULL;
    wc.lpszClassName = L"LordToolbar";
    RegisterClassW(&wc);

    wc.lpfnWndProc = nav_proc;
    wc.lpszClassName = L"LordNav";
    RegisterClassW(&wc);

    wc.lpfnWndProc = panel_proc;
    wc.lpszClassName = L"LordPanel";
    RegisterClassW(&wc);

    g.font_display  = CreateFontW(-20, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g.font_ui       = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g.font_bold     = CreateFontW(-14, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g.font_caption  = CreateFontW(-12, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g.font_subtitle = CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g.font_mono     = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");

    g.hwnd = CreateWindowExW(0, L"LordEditorMain", L"LORD Config",
                             WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                             CW_USEDEFAULT, CW_USEDEFAULT, 1180, 760, NULL, NULL, hInst, NULL);
    lord_theme_init(g.hwnd, 1); /* start in sleek Obsidian/Dragon-Gold dark mode */
    lord_theme_bind_fonts(g.font_display, g.font_bold, g.font_ui, g.font_caption, g.font_mono);

    g.hToolbar = CreateWindowW(L"LordToolbar", L"", WS_CHILD | WS_VISIBLE, 0, 0, 1180, LORD_TOOLBAR_H, g.hwnd, NULL, hInst, NULL);
    g_th.hwnd_toolbar = g.hToolbar;

    g.hAppTitle = CreateWindowW(L"STATIC", L"LORD Config", WS_CHILD | WS_VISIBLE, 20, 10, 260, 26, g.hToolbar, NULL, hInst, NULL);
    SendMessageW(g.hAppTitle, WM_SETFONT, (WPARAM)g.font_display, TRUE);
    g.hDirLabel = CreateWindowW(L"STATIC", L".", WS_CHILD | WS_VISIBLE | SS_ENDELLIPSIS, 18, 40, 280, 20, g.hToolbar, NULL, hInst, NULL);
    SendMessageW(g.hDirLabel, WM_SETFONT, (WPARAM)g.font_subtitle, TRUE);

    mk_btn(g.hToolbar, ID_BTN_OPEN,       L"Open Folder...", 310, 20, 108, 32);
    mk_btn(g.hToolbar, ID_BTN_RELOAD,     L"Reload",         424, 20, 72, 32);
    mk_btn(g.hToolbar, ID_BTN_SAVE_CUR,   L"Save Tab",       502, 20, 82, 32);
    mk_btn(g.hToolbar, ID_BTN_SAVE_ALL,   L"Save All",       590, 20, 82, 32);
    mk_btn(g.hToolbar, ID_BTN_BACKUP,     L"Backup Now",     678, 20, 92, 32);
    mk_btn(g.hToolbar, ID_BTN_COLOR_EDIT, L"Color Picker...",776, 20, 104, 32);
    mk_btn(g.hToolbar, ID_BTN_PATCH_DOS,  L"DOS Fix/Patch",  886, 20, 104, 32);
    mk_btn(g.hToolbar, ID_BTN_THEME,      L"Light appearance", 996, 20, 120, 32);

    g.hNav = CreateWindowW(L"LordNav", L"", WS_CHILD | WS_VISIBLE, 0, LORD_TOOLBAR_H, LORD_NAV_W, 600, g.hwnd, NULL, hInst, NULL);
    const wchar_t *nav_names[6] = { L"Game Options", L"Nodes", L"Players", L"Monsters", L"IGMs & Security", L"Text & Time" };
    for (int i = 0; i < 6; i++) {
        g.hNavBtn[i] = CreateWindowW(L"BUTTON", nav_names[i], WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                                     0, 16 + i * 44, LORD_NAV_W, 40, g.hNav, (HMENU)(INT_PTR)(ID_NAV_BASE + i), hInst, NULL);
        SendMessageW(g.hNavBtn[i], WM_SETFONT, (WPARAM)g.font_ui, TRUE);
    }

    g.hStatus = CreateWindowW(STATUSCLASSNAMEW, L"", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, g.hwnd, (HMENU)ID_STATUS, hInst, NULL);
    lord_watch_status(g.hStatus);

    for (int i = 0; i < 6; i++) {
        g.hPanes[i] = CreateWindowW(L"LordPanel", L"", WS_CHILD | (i == 0 ? WS_VISIBLE : 0),
                                    LORD_NAV_W, LORD_TOOLBAR_H, 900, 600, g.hwnd, NULL, hInst, NULL);
    }

    build_tab_game(g.hPanes[0]);
    build_tab_nodes(g.hPanes[1]);
    build_tab_players(g.hPanes[2]);
    build_tab_monsters(g.hPanes[3]);
    build_tab_igms(g.hPanes[4]);
    build_tab_text_time(g.hPanes[5]);

    wchar_t init_dir[MAX_PATH];
    if (argv && argc >= 2) {
        wcsncpy(init_dir, argv[1], MAX_PATH - 1);
        init_dir[MAX_PATH - 1] = 0;
    } else {
        GetCurrentDirectoryW(MAX_PATH, init_dir);
    }
    if (argv) LocalFree(argv);

    load_directory(init_dir);
    lord_theme_apply(g.hwnd);
    layout_window();
    ShowWindow(g.hwnd, nShow);
    UpdateWindow(g.hwnd);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0)) {
        if (!IsDialogMessageW(g.hwnd, &m)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    }
    return (int)m.wParam;
}
