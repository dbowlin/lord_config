/*
 * lord_data.h — Corruption-safe binary & text models for Legend of the Red Dragon (4.07/4.08):
 *   - lord.dat     (  629 bytes / 0x0275 single record)
 *   - player.dat   (  236 bytes / 0x00EC per record)
 *   - lenemy.dat   (  239 bytes / 0x00EF per record, 131 monsters = 12 levels x 11 - 1)
 *   - lordext.dat  (7,308 bytes / 0x1C8C single record)
 *   - node*.dat    (text node configuration files)
 *   - 3rdparty.dat (IGM list, 2 lines per entry)
 *   - igmsec.ini   (IGM access level + denial message)
 *   - lockout.dat  (locked-out player names)
 *   - time.dat     (current game day integer)
 *   - noansi.dat, nochat.dat, wingame.dat, gameover.dat (flag files)
 */

#ifndef LORD_DATA_H
#define LORD_DATA_H

#define WIN32_LEAN_AND_MEAN
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

/* ------------------------------------------------------------------------- */
/* Record Sizes & Offsets (verified from LORDSTRC.PAS & LORDCFG.EXE)         */
/* ------------------------------------------------------------------------- */

#define LORD_REC_SIZE       629     /* 0x0275 */
#define PLAYER_REC_SIZE     236     /* 0x00EC */
#define MONSTER_REC_SIZE    239     /* 0x00EF */
#define LORDEXT_REC_SIZE    7308    /* 0x1C8C */

/* lord.dat offsets */
#define LORD_OFF_REG1       0x0000  /* int32 */
#define LORD_OFF_REG2       0x0004  /* int32 */
#define LORD_OFF_UNK08      0x0008  /* int16 */
#define LORD_OFF_REG3       0x000A  /* int32 */
#define LORD_OFF_WINNER     0x000E  /* String[146] */
#define LORD_WINNER_MAX     146
#define LORD_OFF_MULTINODE  0x00A1  /* uint8 (0/1) */
#define LORD_OFF_REG4       0x00A2  /* int32 */
#define LORD_OFF_BANK_XFER  0x00A6  /* uint8 (0/1) */
#define LORD_OFF_MAX_XFER   0x00A7  /* int32 */
#define LORD_OFF_HUMAN_DAY  0x00AB  /* int32 */
#define LORD_OFF_REG5       0x00AF  /* int32 */
#define LORD_OFF_GRACE      0x00B3  /* int32 */
#define LORD_OFF_SCORE_ANS  0x00B7  /* String[60] */
#define LORD_OFF_SCORE_ASC  0x00F4  /* String[60] */
#define LORD_OFF_GSZ_PATH   0x0131  /* String[60] */
#define LORD_PATH_MAX       60
#define LORD_OFF_CLEAN      0x016E  /* uint8 (0 = off, 5 = on) */
#define LORD_OFF_FOREST_DAY 0x016F  /* int32 */
#define LORD_OFF_REG_NAME   0x0173  /* String[255] */
#define LORD_REG_NAME_MAX   255
#define LORD_OFF_XFER_DAY   0x0273  /* uint8 (0 = unlimited) */
#define LORD_OFF_RES_LIMIT  0x0274  /* uint8 (0 = unlimited) */

/* player.dat offsets (from LORDSTRC.PAS player_info) */
#define PL_OFF_NAME         0x00    /* String[20] */
#define PL_OFF_REALNAME     0x15    /* String[50] */
#define PL_OFF_HP           0x48    /* int16 */
#define PL_OFF_BAD          0x4A    /* int16 */
#define PL_OFF_RATE         0x4C    /* int16 */
#define PL_OFF_HPMAX        0x4E    /* int16 */
#define PL_OFF_WEPNUM       0x50    /* int16 */
#define PL_OFF_WEP          0x52    /* String[20] */
#define PL_OFF_SEEN_MASTER  0x67    /* int16 (5 or 0) */
#define PL_OFF_FIGHTS       0x69    /* int16 */
#define PL_OFF_HUMAN        0x6B    /* int16 */
#define PL_OFF_GOLD         0x6D    /* int32 */
#define PL_OFF_BANK         0x71    /* int32 */
#define PL_OFF_DEF          0x75    /* int16 */
#define PL_OFF_STR          0x77    /* int16 */
#define PL_OFF_CHARM        0x79    /* int16 */
#define PL_OFF_SEEN_DRAGON  0x7B    /* int16 (5 or 0) */
#define PL_OFF_SEEN_VIOLET  0x7D    /* int16 (5 or 0) */
#define PL_OFF_LEVEL        0x7F    /* int16 */
#define PL_OFF_TIME         0x81    /* uint16 */
#define PL_OFF_ARM          0x83    /* String[20] */
#define PL_OFF_ARMNUM       0x98    /* int16 */
#define PL_OFF_DEAD         0x9A    /* int8 (5 or 0) */
#define PL_OFF_INN          0x9B    /* int8 (5 or 0) */
#define PL_OFF_GEM          0x9C    /* int16 */
#define PL_OFF_EXP          0x9E    /* int32 */
#define PL_OFF_SEX          0xA2    /* int8 (5=F, 0=M) */
#define PL_OFF_SEEN_BARD    0xA3    /* int8 (5 or 0) */
#define PL_OFF_LAST_ALIVE   0xA4    /* int16 */
#define PL_OFF_LAYS         0xA6    /* int16 */
#define PL_OFF_WHY          0xA8    /* int16 */
#define PL_OFF_ON_NOW       0xAA    /* uint8 (bool) */
#define PL_OFF_M_TIME       0xAB    /* int16 */
#define PL_OFF_TIME_ON      0xAD    /* String[5] */
#define PL_OFF_CLASS        0xB3    /* int8 (1=DK, 2=Myst, 3=Thief) */
#define PL_OFF_HORSE        0xB4    /* int16 (1=horse) */
#define PL_OFF_LOVE         0xB6    /* String[25] */
#define PL_OFF_MARRIED      0xD0    /* int16 (-1=none) */
#define PL_OFF_KIDS         0xD2    /* int16 */
#define PL_OFF_KING         0xD4    /* int16 (times won) */
#define PL_OFF_SKILLW       0xD6    /* int8 */
#define PL_OFF_SKILLM       0xD7    /* int8 */
#define PL_OFF_SKILLT       0xD8    /* int8 */
#define PL_OFF_LEVELW       0xD9    /* int8 */
#define PL_OFF_LEVELM       0xDA    /* int8 */
#define PL_OFF_LEVELT       0xDB    /* int8 */
#define PL_OFF_INN_RANDOM   0xDC    /* uint8 */
#define PL_OFF_MARRIED_TO   0xDD    /* int16 */
#define PL_OFF_V1           0xDF    /* int32 */
#define PL_OFF_V2           0xE3    /* int16 (player kills) */
#define PL_OFF_V3           0xE5    /* int16 (5=high spirits) */
#define PL_OFF_V4           0xE7    /* uint8 (special done) */
#define PL_OFF_V5           0xE8    /* int8 (5=flirted today) */
#define PL_OFF_NEW1         0xE9    /* int8 */
#define PL_OFF_NEW2         0xEA    /* int8 */
#define PL_OFF_NEW3         0xEB    /* int8 */

/* lenemy.dat offsets (from LORDSTRC.PAS monst) */
#define MON_OFF_NAME        0x00    /* String[60] */
#define MON_OFF_STR         0x3D    /* int32 */
#define MON_OFF_GOLD        0x41    /* int32 */
#define MON_OFF_WEP         0x45    /* String[60] */
#define MON_OFF_EXP         0x82    /* int32 */
#define MON_OFF_HP          0x86    /* int32 */
#define MON_OFF_DEATH       0x8A    /* String[100] */

/* lordext.dat offsets (from LORDCFG.EXE) */
#define LEXT_OFF_DEL_1XP    0x0546  /* 'Y' / 'N' */
#define LEXT_OFF_KICK_SAME  0x0547  /* 'Y' / 'N' */

typedef struct { uint8_t raw[LORD_REC_SIZE];    } LordRec;
typedef struct { uint8_t raw[PLAYER_REC_SIZE];  } PlayerRec;
typedef struct { uint8_t raw[MONSTER_REC_SIZE]; } MonsterRec;
typedef struct { uint8_t raw[LORDEXT_REC_SIZE]; } LordExtRec;

typedef struct {
    int     node_num;
    wchar_t filename[64];
    wchar_t bbs_name[128];
    wchar_t bbs_type[64];
    wchar_t bbs_drop[MAX_PATH];
    int     fossil_mode;    /* 0 = Internal (;FOSSIL), 1 = FOSSIL, 2 = Extended (XFOSSIL) */
    int32_t lock_baud;      /* 0 = Port Not Locked, or baud */
    int     comport_mode;   /* 0 = Read From Drop File (;COMPORT 0), 1 = Standard COM, 2 = Nonstandard */
    int     comport_num;
    wchar_t nonstd_addr[64];
    int     status_on;
    int     stat_fore;
    int     stat_back;
    int     special_ansi;   /* 0 = No (;NODE1), 1 = Yes (NODE1 / ANSI) */
    int     direct_write;   /* 0 = NODIRECT, 1 = DIRECT */
    int     open_com;       /* 1 = OPEN / ;UNUSED, 0 = NOOPEN */
    int     reset_com;      /* 1 = RESET / ;UNUSED, 0 = NORESET */
    int     tasker;
    int     xtratask;
    int     dirty;
} NodeConfig;

typedef struct {
    wchar_t cmd[260];
    wchar_t name[260];
} IgmEntry;

static const wchar_t *LORD_WEAPONS[16] = {
    L"None",
    L"Stick", L"Dagger", L"Short Sword", L"Long Sword", L"Huge Axe",
    L"Bone Cruncher", L"Twin Swords", L"Power Axe", L"Able's Sword", L"Wans's Weapon",
    L"Spear Of Gold", L"Crystal Shard", L"Niras's Teeth", L"Blood Sword", L"Death Sword"
};

static const wchar_t *LORD_ARMOURS[16] = {
    L"None",
    L"Coat", L"Heavy Coat", L"Leather Vest", L"Bronze Armour", L"Iron Armour",
    L"Graphite Armour", L"Erdricks Armour", L"Armour Of Death", L"Able's Armour", L"Full Body Armour",
    L"Blood Armour", L"Magic Protection", L"Belars's Mail", L"Golden Armour", L"Armour Of Lore"
};

static const wchar_t *BBS_TYPES[] = {
    L"QBBS", L"PCBoard12", L"WWIV", L"PCBoard15", L"RBBS16+",
    L"Phoenix", L"Wildcat", L"PCBoard14", L"DOORSYS", L"Spitfire",
    L"2am-bbs", L"TriBBS", L"Local"
};
#define BBS_TYPE_COUNT 13

/* ------------------------------------------------------------------------- */
/* Low-Level Little-Endian & CP437 Pascal ShortString Helpers                */
/* ------------------------------------------------------------------------- */

static int16_t read_i16(const uint8_t *buf, size_t off) {
    uint16_t v = (uint16_t)buf[off] | ((uint16_t)buf[off + 1] << 8);
    return (int16_t)v;
}

static uint16_t read_u16(const uint8_t *buf, size_t off) {
    return (uint16_t)buf[off] | ((uint16_t)buf[off + 1] << 8);
}

static void write_i16(uint8_t *buf, size_t off, int16_t val) {
    uint16_t u = (uint16_t)val;
    buf[off]     = (uint8_t)(u & 0xFF);
    buf[off + 1] = (uint8_t)((u >> 8) & 0xFF);
}

static void write_u16(uint8_t *buf, size_t off, uint16_t val) {
    buf[off]     = (uint8_t)(val & 0xFF);
    buf[off + 1] = (uint8_t)((val >> 8) & 0xFF);
}

static int32_t read_i32(const uint8_t *buf, size_t off) {
    uint32_t v = (uint32_t)buf[off]
               | ((uint32_t)buf[off + 1] << 8)
               | ((uint32_t)buf[off + 2] << 16)
               | ((uint32_t)buf[off + 3] << 24);
    return (int32_t)v;
}

static void write_i32(uint8_t *buf, size_t off, int32_t val) {
    uint32_t u = (uint32_t)val;
    buf[off]     = (uint8_t)(u & 0xFF);
    buf[off + 1] = (uint8_t)((u >> 8) & 0xFF);
    buf[off + 2] = (uint8_t)((u >> 16) & 0xFF);
    buf[off + 3] = (uint8_t)((u >> 24) & 0xFF);
}

static void cp437_to_utf16(const uint8_t *src, size_t len, wchar_t *dst, size_t dst_cap) {
    if (!dst || dst_cap == 0) return;
    if (!src || len == 0) { dst[0] = L'\0'; return; }
    int n = MultiByteToWideChar(437, 0, (const char *)src, (int)len, dst, (int)(dst_cap - 1));
    if (n < 0) n = 0;
    dst[n] = L'\0';
}

static int utf16_to_cp437(const wchar_t *src, uint8_t *dst, size_t dst_cap, size_t *out_len) {
    if (!src || !src[0]) {
        if (out_len) *out_len = 0;
        return 1;
    }
    BOOL used_default = FALSE;
    int n = WideCharToMultiByte(437, WC_NO_BEST_FIT_CHARS, src, -1,
                                (char *)dst, (int)dst_cap, NULL, &used_default);
    if (n <= 0 || used_default) {
        return 0;
    }
    if (out_len) *out_len = (size_t)(n - 1);
    return 1;
}

static void read_pstr_w(const uint8_t *buf, size_t off, size_t max_len, wchar_t *dst, size_t dst_cap) {
    uint8_t len = buf[off];
    if (len > max_len) len = (uint8_t)max_len;
    cp437_to_utf16(buf + off + 1, len, dst, dst_cap);
}

static int write_pstr_w(uint8_t *buf, size_t off, size_t max_len, const wchar_t *src,
                        const wchar_t *field_label, wchar_t *err, size_t err_cap) {
    wchar_t cur[512];
    read_pstr_w(buf, off, max_len, cur, 512);
    if (wcscmp(cur, src ? src : L"") == 0) {
        return 1; /* unchanged: preserve trailing bytes verbatim */
    }
    uint8_t encoded[512];
    size_t enc_len = 0;
    if (!utf16_to_cp437(src ? src : L"", encoded, sizeof(encoded), &enc_len)) {
        if (err) swprintf(err, err_cap, L"%ls contains characters not supported by DOS CP437.", field_label);
        return 0;
    }
    if (enc_len > max_len) {
        if (err) swprintf(err, err_cap, L"%ls exceeds %u bytes (%u bytes).",
                          field_label, (unsigned)max_len, (unsigned)enc_len);
        return 0;
    }
    buf[off] = (uint8_t)enc_len;
    if (enc_len > 0) memcpy(buf + off + 1, encoded, enc_len);
    if (enc_len < max_len) memset(buf + off + 1 + enc_len, 0, max_len - enc_len);
    return 1;
}

static int validate_pstr(const uint8_t *buf, size_t off, size_t max_len) {
    return buf[off] <= max_len;
}

/* Strip LORD `x color codes (e.g. `1..`0, `!..`%, `c, `l, etc.) for display */
static void strip_lord_codes(const wchar_t *src, wchar_t *dst, size_t dst_cap) {
    size_t j = 0;
    for (size_t i = 0; src[i] != L'\0' && j + 1 < dst_cap; i++) {
        if (src[i] == L'`' && src[i + 1] != L'\0') {
            i++;
            continue;
        }
        dst[j++] = src[i];
    }
    dst[j] = L'\0';
}

/* ------------------------------------------------------------------------- */
/* LORD Color Palette (15 foreground colors from LORDSTRC.PAS)               */
/* ------------------------------------------------------------------------- */

static const COLORREF DOS_VGA[16] = {
    RGB(0x00, 0x00, 0x00), /* 0 Black */
    RGB(0x00, 0x00, 0xAA), /* 1 Blue */
    RGB(0x00, 0xAA, 0x00), /* 2 Green */
    RGB(0x00, 0xAA, 0xAA), /* 3 Cyan */
    RGB(0xAA, 0x00, 0x00), /* 4 Red */
    RGB(0xAA, 0x00, 0xAA), /* 5 Magenta */
    RGB(0xAA, 0x55, 0x00), /* 6 Brown */
    RGB(0xAA, 0xAA, 0xAA), /* 7 Light Gray */
    RGB(0x55, 0x55, 0x55), /* 8 Dark Gray */
    RGB(0x55, 0x55, 0xFF), /* 9 Bright Blue */
    RGB(0x55, 0xFF, 0x55), /* A Bright Green */
    RGB(0x55, 0xFF, 0xFF), /* B Bright Cyan */
    RGB(0xFF, 0x55, 0x55), /* C Bright Red */
    RGB(0xFF, 0x55, 0xFF), /* D Bright Magenta */
    RGB(0xFF, 0xFF, 0x55), /* E Yellow */
    RGB(0xFF, 0xFF, 0xFF), /* F Bright White */
};

typedef struct {
    wchar_t code;
    int     dos_idx;
    const wchar_t *name;
} LordColorDef;

static const LordColorDef LORD_COLORS[15] = {
    { L'1', 1,  L"Blue" },
    { L'2', 2,  L"Green" },
    { L'3', 3,  L"Cyan" },
    { L'4', 4,  L"Red" },
    { L'5', 5,  L"Magenta" },
    { L'6', 6,  L"Brown" },
    { L'7', 7,  L"Light Gray" },
    { L'8', 8,  L"Dark Gray" },
    { L'9', 9,  L"Bright Blue" },
    { L'0', 10, L"Bright Green" },
    { L'!', 11, L"Bright Cyan" },
    { L'@', 12, L"Bright Red" },
    { L'#', 13, L"Bright Magenta" },
    { L'$', 14, L"Yellow" },
    { L'%', 15, L"White" },
};

static int lord_code_to_dos_idx(wchar_t c) {
    for (int i = 0; i < 15; i++) {
        if (LORD_COLORS[i].code == c) return LORD_COLORS[i].dos_idx;
    }
    return -1;
}

/* ------------------------------------------------------------------------- */
/* File I/O, Backup & Atomic Save                                            */
/* ------------------------------------------------------------------------- */

static int read_entire_file(const wchar_t *path, uint8_t **out_buf, size_t *out_len,
                            wchar_t *err, size_t err_cap) {
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        if (err) swprintf(err, err_cap, L"Failed to open %ls (error %lu).", path, GetLastError());
        return 0;
    }
    LARGE_INTEGER li;
    if (!GetFileSizeEx(h, &li) || li.QuadPart < 0 || li.QuadPart > 64 * 1024 * 1024) {
        CloseHandle(h);
        if (err) swprintf(err, err_cap, L"Invalid file size for %ls.", path);
        return 0;
    }
    size_t sz = (size_t)li.QuadPart;
    uint8_t *buf = (uint8_t *)malloc(sz ? sz : 1);
    if (!buf) {
        CloseHandle(h);
        if (err) swprintf(err, err_cap, L"Out of memory reading %ls.", path);
        return 0;
    }
    size_t total = 0;
    while (total < sz) {
        DWORD chunk = 0;
        if (!ReadFile(h, buf + total, (DWORD)(sz - total), &chunk, NULL) || chunk == 0) {
            free(buf);
            CloseHandle(h);
            if (err) swprintf(err, err_cap, L"Read error on %ls.", path);
            return 0;
        }
        total += chunk;
    }
    CloseHandle(h);
    *out_buf = buf;
    *out_len = sz;
    return 1;
}

static void get_dir_and_name(const wchar_t *path, wchar_t *dir, size_t dir_cap,
                             wchar_t *name, size_t name_cap) {
    const wchar_t *slash = wcsrchr(path, L'\\');
    const wchar_t *fslash = wcsrchr(path, L'/');
    if (fslash && (!slash || fslash > slash)) slash = fslash;
    if (!slash) {
        wcsncpy(dir, L".", dir_cap - 1); dir[dir_cap - 1] = L'\0';
        wcsncpy(name, path, name_cap - 1); name[name_cap - 1] = L'\0';
    } else {
        size_t dlen = (size_t)(slash - path);
        if (dlen >= dir_cap) dlen = dir_cap - 1;
        memcpy(dir, path, dlen * sizeof(wchar_t));
        dir[dlen] = L'\0';
        wcsncpy(name, slash + 1, name_cap - 1);
        name[name_cap - 1] = L'\0';
    }
}

static int backup_file_now(const wchar_t *path, wchar_t *out_backup, size_t out_cap,
                           wchar_t *err, size_t err_cap) {
    DWORD attr = GetFileAttributesW(path);
    if (attr == INVALID_FILE_ATTRIBUTES) return 1; /* nothing to back up */

    wchar_t dir[MAX_PATH], name[MAX_PATH], bdir[MAX_PATH], bpath[MAX_PATH];
    get_dir_and_name(path, dir, MAX_PATH, name, MAX_PATH);
    swprintf(bdir, MAX_PATH, L"%ls\\backups", dir);
    CreateDirectoryW(bdir, NULL);

    SYSTEMTIME st;
    GetLocalTime(&st);
    swprintf(bpath, MAX_PATH, L"%ls\\%ls.%04u%02u%02u-%02u%02u%02u.bak",
             bdir, name, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    if (!CopyFileW(path, bpath, FALSE)) {
        if (err) swprintf(err, err_cap, L"Backup failed for %ls (error %lu).", name, GetLastError());
        return 0;
    }
    if (out_backup && out_cap > 0) {
        wcsncpy(out_backup, bpath, out_cap - 1);
        out_backup[out_cap - 1] = L'\0';
    }
    return 1;
}

static int save_atomic(const wchar_t *path, const void *data, size_t len,
                       wchar_t *err, size_t err_cap) {
    if (!backup_file_now(path, NULL, 0, err, err_cap)) return 0;

    DWORD attr = GetFileAttributesW(path);
    if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_READONLY)) {
        SetFileAttributesW(path, attr & ~FILE_ATTRIBUTE_READONLY);
    }

    wchar_t tmp[MAX_PATH];
    swprintf(tmp, MAX_PATH, L"%ls.tmp", path);

    HANDLE h = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        if (err) swprintf(err, err_cap, L"Cannot create temp file %ls (error %lu).", tmp, GetLastError());
        return 0;
    }

    const uint8_t *p = (const uint8_t *)data;
    size_t written_total = 0;
    while (written_total < len) {
        DWORD chunk = 0;
        if (!WriteFile(h, p + written_total, (DWORD)(len - written_total), &chunk, NULL) || chunk == 0) {
            CloseHandle(h);
            DeleteFileW(tmp);
            if (err) swprintf(err, err_cap, L"Write failed on %ls.", tmp);
            return 0;
        }
        written_total += chunk;
    }

    FlushFileBuffers(h);
    CloseHandle(h);

    if (!MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp);
        if (err) swprintf(err, err_cap, L"Atomic replace failed on %ls (error %lu).", path, GetLastError());
        return 0;
    }
    return 1;
}

/* ------------------------------------------------------------------------- */
/* Typed Load / Save / Validators                                            */
/* ------------------------------------------------------------------------- */

static int load_lord_dat(const wchar_t *path, LordRec *out, wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;
    if (len != LORD_REC_SIZE) {
        free(buf);
        if (err) swprintf(err, err_cap, L"lord.dat size is %zu (expected %d).", len, LORD_REC_SIZE);
        return 0;
    }
    memcpy(out->raw, buf, LORD_REC_SIZE);
    free(buf);
    return 1;
}

static int save_lord_dat(const wchar_t *path, const LordRec *rec, wchar_t *err, size_t err_cap) {
    if (!validate_pstr(rec->raw, LORD_OFF_WINNER, LORD_WINNER_MAX) ||
        !validate_pstr(rec->raw, LORD_OFF_SCORE_ANS, LORD_PATH_MAX) ||
        !validate_pstr(rec->raw, LORD_OFF_SCORE_ASC, LORD_PATH_MAX) ||
        !validate_pstr(rec->raw, LORD_OFF_GSZ_PATH, LORD_PATH_MAX) ||
        !validate_pstr(rec->raw, LORD_OFF_REG_NAME, LORD_REG_NAME_MAX)) {
        if (err) swprintf(err, err_cap, L"lord.dat failed Pascal string integrity check.");
        return 0;
    }
    return save_atomic(path, rec->raw, LORD_REC_SIZE, err, err_cap);
}

static int load_players(const wchar_t *path, PlayerRec **out_arr, int *out_count,
                        wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;
    if (len % PLAYER_REC_SIZE != 0) {
        free(buf);
        if (err) swprintf(err, err_cap, L"player.dat size %zu is not a multiple of %d.", len, PLAYER_REC_SIZE);
        return 0;
    }
    int n = (int)(len / PLAYER_REC_SIZE);
    PlayerRec *arr = (PlayerRec *)malloc((n ? n : 1) * sizeof(PlayerRec));
    if (!arr) { free(buf); return 0; }
    for (int i = 0; i < n; i++) memcpy(arr[i].raw, buf + i * PLAYER_REC_SIZE, PLAYER_REC_SIZE);
    free(buf);
    *out_arr = arr;
    *out_count = n;
    return 1;
}

static int save_players(const wchar_t *path, const PlayerRec *arr, int count,
                        wchar_t *err, size_t err_cap) {
    for (int i = 0; i < count; i++) {
        const uint8_t *r = arr[i].raw;
        if (!validate_pstr(r, PL_OFF_NAME, 20) ||
            !validate_pstr(r, PL_OFF_REALNAME, 50) ||
            !validate_pstr(r, PL_OFF_WEP, 20) ||
            !validate_pstr(r, PL_OFF_ARM, 20) ||
            !validate_pstr(r, PL_OFF_TIME_ON, 5) ||
            !validate_pstr(r, PL_OFF_LOVE, 25)) {
            if (err) swprintf(err, err_cap, L"Player #%d failed Pascal string check.", i + 1);
            return 0;
        }
    }
    return save_atomic(path, arr, (size_t)count * PLAYER_REC_SIZE, err, err_cap);
}

static int load_monsters(const wchar_t *path, MonsterRec **out_arr, int *out_count,
                         wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;
    if (len % MONSTER_REC_SIZE != 0) {
        free(buf);
        if (err) swprintf(err, err_cap, L"lenemy.dat size %zu is not a multiple of %d.", len, MONSTER_REC_SIZE);
        return 0;
    }
    int n = (int)(len / MONSTER_REC_SIZE);
    MonsterRec *arr = (MonsterRec *)malloc((n ? n : 1) * sizeof(MonsterRec));
    if (!arr) { free(buf); return 0; }
    for (int i = 0; i < n; i++) memcpy(arr[i].raw, buf + i * MONSTER_REC_SIZE, MONSTER_REC_SIZE);
    free(buf);
    *out_arr = arr;
    *out_count = n;
    return 1;
}

static int save_monsters(const wchar_t *path, const MonsterRec *arr, int count,
                         wchar_t *err, size_t err_cap) {
    for (int i = 0; i < count; i++) {
        const uint8_t *r = arr[i].raw;
        if (!validate_pstr(r, MON_OFF_NAME, 60) ||
            !validate_pstr(r, MON_OFF_WEP, 60) ||
            !validate_pstr(r, MON_OFF_DEATH, 100)) {
            if (err) swprintf(err, err_cap, L"Monster #%d failed Pascal string check.", i + 1);
            return 0;
        }
    }
    return save_atomic(path, arr, (size_t)count * MONSTER_REC_SIZE, err, err_cap);
}

static int load_lordext(const wchar_t *path, LordExtRec *out, wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;
    if (len != LORDEXT_REC_SIZE) {
        free(buf);
        if (err) swprintf(err, err_cap, L"lordext.dat size is %zu (expected %d).", len, LORDEXT_REC_SIZE);
        return 0;
    }
    memcpy(out->raw, buf, LORDEXT_REC_SIZE);
    free(buf);
    return 1;
}

static int save_lordext(const wchar_t *path, const LordExtRec *rec, wchar_t *err, size_t err_cap) {
    return save_atomic(path, rec->raw, LORDEXT_REC_SIZE, err, err_cap);
}

static int load_time_dat(const wchar_t *path, int32_t *out_day, wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;
    char tmp[64];
    size_t cpy = len < 63 ? len : 63;
    memcpy(tmp, buf, cpy); tmp[cpy] = '\0';
    free(buf);
    *out_day = (int32_t)strtol(tmp, NULL, 10);
    return 1;
}

static int save_time_dat(const wchar_t *path, int32_t day, wchar_t *err, size_t err_cap) {
    char tmp[32];
    int n = sprintf(tmp, "%d\r\n", (int)day);
    return save_atomic(path, tmp, (size_t)n, err, err_cap);
}

/* ------------------------------------------------------------------------- */
/* Node*.dat Parser & Writer                                                 */
/* ------------------------------------------------------------------------- */

static void trim_ws_w(wchar_t *s) {
    size_t len = wcslen(s);
    while (len > 0 && (s[len - 1] == L' ' || s[len - 1] == L'\t' || s[len - 1] == L'\r' || s[len - 1] == L'\n'))
        s[--len] = L'\0';
    size_t start = 0;
    while (s[start] == L' ' || s[start] == L'\t') start++;
    if (start > 0) memmove(s, s + start, (wcslen(s + start) + 1) * sizeof(wchar_t));
}

static void init_default_node(NodeConfig *nc, int node_num) {
    memset(nc, 0, sizeof(*nc));
    nc->node_num = node_num;
    swprintf(nc->filename, 64, L"node%d.dat", node_num);
    wcscpy(nc->bbs_name, L"A Pretty Cool BBS");
    wcscpy(nc->bbs_type, node_num == 0 ? L"Local" : L"QBBS");
    wcscpy(nc->bbs_drop, L"..\\..\\BBS");
    nc->fossil_mode = (node_num == 0) ? 0 : 1;
    nc->lock_baud = 0;
    nc->comport_mode = 0;
    nc->comport_num = 0;
    nc->status_on = 1;
    nc->stat_fore = 15;
    nc->stat_back = 1;
    nc->special_ansi = 0;
    nc->direct_write = 0;
    nc->open_com = (node_num == 0) ? 0 : 1;
    nc->reset_com = (node_num == 0) ? 0 : 1;
    nc->tasker = 4;
    nc->xtratask = 0;
}

static int load_node_dat(const wchar_t *path, int node_num, NodeConfig *nc,
                         wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;

    init_default_node(nc, node_num);
    const wchar_t *slash = wcsrchr(path, L'\\');
    wcsncpy(nc->filename, slash ? slash + 1 : path, 63);

    wchar_t *wbuf = (wchar_t *)malloc((len + 2) * sizeof(wchar_t));
    if (!wbuf) { free(buf); return 0; }
    cp437_to_utf16(buf, len, wbuf, len + 1);
    free(buf);

    wchar_t *ctx = NULL;
    for (wchar_t *line = wcstok(wbuf, L"\r\n", &ctx); line; line = wcstok(NULL, L"\r\n", &ctx)) {
        trim_ws_w(line);
        if (!line[0] || line[0] == L'*') continue;

        if (_wcsnicmp(line, L"BBSNAME ", 8) == 0) {
            wcsncpy(nc->bbs_name, line + 8, 127); trim_ws_w(nc->bbs_name);
        } else if (_wcsnicmp(line, L"BBSTYPE ", 8) == 0) {
            wcsncpy(nc->bbs_type, line + 8, 63); trim_ws_w(nc->bbs_type);
        } else if (_wcsnicmp(line, L"BBSDROP ", 8) == 0) {
            wcsncpy(nc->bbs_drop, line + 8, MAX_PATH - 1); trim_ws_w(nc->bbs_drop);
        } else if (_wcsicmp(line, L";FOSSIL") == 0) {
            nc->fossil_mode = 0;
        } else if (_wcsicmp(line, L"FOSSIL") == 0) {
            nc->fossil_mode = 1;
        } else if (_wcsicmp(line, L"XFOSSIL") == 0) {
            nc->fossil_mode = 2;
        } else if (_wcsnicmp(line, L"LOCKBAUD ", 9) == 0) {
            nc->lock_baud = (int32_t)_wtoi(line + 9);
        } else if (_wcsnicmp(line, L";COMPORT", 8) == 0) {
            nc->comport_mode = 0;
            nc->comport_num = 0;
        } else if (_wcsnicmp(line, L"COMPORT ", 8) == 0) {
            wchar_t *arg = line + 8; trim_ws_w(arg);
            if (wcschr(arg, L' ') || wcschr(arg, L'x') || wcschr(arg, L'X')) {
                nc->comport_mode = 2;
                wcsncpy(nc->nonstd_addr, arg, 63);
            } else {
                nc->comport_mode = 1;
                nc->comport_num = _wtoi(arg);
            }
        } else if (_wcsicmp(line, L"STATUS ON") == 0) {
            nc->status_on = 1;
        } else if (_wcsicmp(line, L"STATUS OFF") == 0) {
            nc->status_on = 0;
        } else if (_wcsnicmp(line, L"STATFORE ", 9) == 0) {
            nc->stat_fore = _wtoi(line + 9);
        } else if (_wcsnicmp(line, L"STATBACK ", 9) == 0) {
            nc->stat_back = _wtoi(line + 9);
        } else if (_wcsicmp(line, L"NODE1") == 0 || _wcsicmp(line, L"ANSI") == 0) {
            nc->special_ansi = 1;
        } else if (_wcsicmp(line, L";NODE1") == 0) {
            nc->special_ansi = 0;
        } else if (_wcsicmp(line, L"DIRECT") == 0) {
            nc->direct_write = 1;
        } else if (_wcsicmp(line, L"NODIRECT") == 0) {
            nc->direct_write = 0;
        } else if (_wcsicmp(line, L"NOOPEN") == 0) {
            nc->open_com = 0;
        } else if (_wcsicmp(line, L"NORESET") == 0) {
            nc->reset_com = 0;
        } else if (_wcsnicmp(line, L"TASKER ", 7) == 0) {
            nc->tasker = _wtoi(line + 7);
        } else if (_wcsnicmp(line, L"XTRATASK ", 9) == 0) {
            nc->xtratask = _wtoi(line + 9);
        }
    }
    free(wbuf);
    nc->dirty = 0;
    return 1;
}

static int save_node_dat(const wchar_t *path, const NodeConfig *nc,
                         wchar_t *err, size_t err_cap) {
    wchar_t wout[2048];
    const wchar_t *fossil_str = (nc->fossil_mode == 2) ? L"XFOSSIL"
                              : (nc->fossil_mode == 1) ? L"FOSSIL" : L";FOSSIL";
    wchar_t com_line[96];
    if (nc->comport_mode == 0) {
        wcscpy(com_line, L";COMPORT 0");
    } else if (nc->comport_mode == 1) {
        swprintf(com_line, 96, L"COMPORT %d", nc->comport_num);
    } else {
        swprintf(com_line, 96, L"COMPORT %ls", nc->nonstd_addr[0] ? nc->nonstd_addr : L"0");
    }

    swprintf(wout, 2048,
        L"**Seth Able's Node Data System, for node %d\r\n"
        L"BBSNAME %ls\r\n"
        L"BBSTYPE %ls\r\n"
        L"%ls\r\n"
        L"%ls\r\n"
        L"LOCKBAUD %d\r\n"
        L"STATUS %ls\r\n"
        L"STATFORE %d\r\n"
        L"STATBACK %d\r\n"
        L"%ls\r\n"
        L"%ls\r\n"
        L";UNUSED\r\n"
        L"BBSDROP %ls\r\n"
        L"%ls\r\n"
        L"%ls\r\n"
        L";UNUSED\r\n"
        L"TASKER %d\r\n"
        L"XTRATASK %d\r\n",
        nc->node_num,
        nc->bbs_name,
        nc->bbs_type,
        com_line,
        fossil_str,
        (int)nc->lock_baud,
        nc->status_on ? L"ON" : L"OFF",
        nc->stat_fore,
        nc->stat_back,
        nc->special_ansi ? L"NODE1" : L";NODE1",
        nc->direct_write ? L"DIRECT" : L"NODIRECT",
        nc->bbs_drop,
        nc->open_com ? L";UNUSED" : L"NOOPEN",
        nc->reset_com ? L";UNUSED" : L"NORESET",
        nc->tasker,
        nc->xtratask);

    uint8_t cp[2048];
    size_t cplen = 0;
    if (!utf16_to_cp437(wout, cp, sizeof(cp), &cplen)) {
        if (err) swprintf(err, err_cap, L"Node %d contains non-CP437 characters.", nc->node_num);
        return 0;
    }
    return save_atomic(path, cp, cplen, err, err_cap);
}

/* ------------------------------------------------------------------------- */
/* 3RDPARTY.DAT / IGMSEC.INI / LOCKOUT.DAT                                   */
/* ------------------------------------------------------------------------- */

static int load_3rdparty(const wchar_t *path, IgmEntry **out_arr, int *out_count,
                         wchar_t *err, size_t err_cap) {
    uint8_t *buf = NULL; size_t len = 0;
    if (!read_entire_file(path, &buf, &len, err, err_cap)) return 0;
    wchar_t *wbuf = (wchar_t *)malloc((len + 2) * sizeof(wchar_t));
    if (!wbuf) { free(buf); return 0; }
    cp437_to_utf16(buf, len, wbuf, len + 1);
    free(buf);

    int cap = 16, count = 0;
    IgmEntry *arr = (IgmEntry *)calloc((size_t)cap, sizeof(IgmEntry));
    wchar_t *ctx = NULL;
    int expecting_name = 0;
    IgmEntry cur;
    memset(&cur, 0, sizeof(cur));

    for (wchar_t *line = wcstok(wbuf, L"\r\n", &ctx); line; line = wcstok(NULL, L"\r\n", &ctx)) {
        if (line[0] == L';') continue;
        size_t l = wcslen(line);
        while (l > 0 && (line[l - 1] == L' ' || line[l - 1] == L'\t')) line[--l] = L'\0';
        if (!line[0]) continue;
        if (!expecting_name) {
            wcsncpy(cur.cmd, line, 259);
            expecting_name = 1;
        } else {
            wcsncpy(cur.name, line, 259);
            if (count == cap) {
                cap *= 2;
                arr = (IgmEntry *)realloc(arr, (size_t)cap * sizeof(IgmEntry));
            }
            arr[count++] = cur;
            memset(&cur, 0, sizeof(cur));
            expecting_name = 0;
        }
    }
    free(wbuf);
    *out_arr = arr;
    *out_count = count;
    return 1;
}

static int save_3rdparty(const wchar_t *path, const IgmEntry *arr, int count,
                         wchar_t *err, size_t err_cap) {
    size_t cap = 1024 + (size_t)count * 600;
    wchar_t *wout = (wchar_t *)malloc(cap * sizeof(wchar_t));
    if (!wout) return 0;
    wcscpy(wout,
        L";-=-=-=-= LORD'S INTERNAL 3RD PARTY SOFTWARE OPTION =-=-=-\r\n"
        L";Example of correct usage:\r\n"
        L";C:\\LORD\\3RD\\PROGRAM.EXE <PARMS>  (* will have LORD.EXE interject node #)\r\n"
        L";`9Name `3As `3It `2Appears `%to `2Users\r\n"
        L";(Yes, two lines are needed for each app)\r\n");
    for (int i = 0; i < count; i++) {
        wcscat(wout, arr[i].cmd);
        wcscat(wout, L"\r\n");
        wcscat(wout, arr[i].name);
        wcscat(wout, L"\r\n");
    }
    uint8_t *cp = (uint8_t *)malloc(cap);
    size_t cplen = 0;
    int ok = utf16_to_cp437(wout, cp, cap, &cplen);
    free(wout);
    if (!ok) {
        free(cp);
        if (err) swprintf(err, err_cap, L"3RDPARTY.DAT contains non-CP437 characters.");
        return 0;
    }
    ok = save_atomic(path, cp, cplen, err, err_cap);
    free(cp);
    return ok;
}

/* ------------------------------------------------------------------------- */
/* Self-Test Suite (--selftest <dir>)                                        */
/* ------------------------------------------------------------------------- */

static int lord_selftest(const wchar_t *dir) {
    wchar_t path[MAX_PATH], err[256];
    int fails = 0;

    wprintf(L"Running LORD Editor self-test on: %ls\n", dir);

    /* 1. lord.dat */
    LordRec lrec;
    swprintf(path, MAX_PATH, L"%ls\\lord.dat", dir);
    if (!load_lord_dat(path, &lrec, err, 256)) {
        wprintf(L"  [FAIL] load_lord_dat: %ls\n", err);
        fails++;
    } else {
        int ok = validate_pstr(lrec.raw, LORD_OFF_WINNER, LORD_WINNER_MAX)
              && validate_pstr(lrec.raw, LORD_OFF_SCORE_ANS, LORD_PATH_MAX)
              && validate_pstr(lrec.raw, LORD_OFF_SCORE_ASC, LORD_PATH_MAX)
              && validate_pstr(lrec.raw, LORD_OFF_GSZ_PATH, LORD_PATH_MAX)
              && validate_pstr(lrec.raw, LORD_OFF_REG_NAME, LORD_REG_NAME_MAX);
        if (!ok) {
            wprintf(L"  [FAIL] lord.dat Pascal string bounds check failed\n");
            fails++;
        } else {
            wprintf(L"  [PASS] lord.dat (%d bytes, grace=%d, forest=%d, human=%d)\n",
                    LORD_REC_SIZE,
                    (int)read_i32(lrec.raw, LORD_OFF_GRACE),
                    (int)read_i32(lrec.raw, LORD_OFF_FOREST_DAY),
                    (int)read_i32(lrec.raw, LORD_OFF_HUMAN_DAY));
        }

        /* Patch isolation test on in-memory copy */
        LordRec copy = lrec;
        write_i32(copy.raw, LORD_OFF_GRACE, 99);
        int diff_ok = 1;
        for (size_t i = 0; i < LORD_REC_SIZE; i++) {
            if (i >= LORD_OFF_GRACE && i < LORD_OFF_GRACE + 4) continue;
            if (copy.raw[i] != lrec.raw[i]) { diff_ok = 0; break; }
        }
        if (!diff_ok) { wprintf(L"  [FAIL] lord.dat patch isolation failed\n"); fails++; }
        else wprintf(L"  [PASS] lord.dat patch isolation\n");
    }

    /* 2. player.dat */
    PlayerRec *players = NULL; int pcount = 0;
    swprintf(path, MAX_PATH, L"%ls\\player.dat", dir);
    if (!load_players(path, &players, &pcount, err, 256)) {
        wprintf(L"  [FAIL] load_players: %ls\n", err);
        fails++;
    } else {
        int p_ok = 1;
        for (int i = 0; i < pcount; i++) {
            const uint8_t *r = players[i].raw;
            if (!validate_pstr(r, PL_OFF_NAME, 20) || !validate_pstr(r, PL_OFF_REALNAME, 50) ||
                !validate_pstr(r, PL_OFF_WEP, 20) || !validate_pstr(r, PL_OFF_ARM, 20)) {
                p_ok = 0; break;
            }
        }
        if (!p_ok) { wprintf(L"  [FAIL] player.dat string bounds\n"); fails++; }
        else wprintf(L"  [PASS] player.dat (%d record(s) x %d bytes)\n", pcount, PLAYER_REC_SIZE);
    }

    /* 3. lenemy.dat */
    MonsterRec *monsters = NULL; int mcount = 0;
    swprintf(path, MAX_PATH, L"%ls\\LENEMY.DAT", dir);
    if (!load_monsters(path, &monsters, &mcount, err, 256)) {
        wprintf(L"  [FAIL] load_monsters: %ls\n", err);
        fails++;
    } else {
        int m_ok = 1;
        for (int i = 0; i < mcount; i++) {
            const uint8_t *r = monsters[i].raw;
            if (!validate_pstr(r, MON_OFF_NAME, 60) || !validate_pstr(r, MON_OFF_WEP, 60) ||
                !validate_pstr(r, MON_OFF_DEATH, 100)) {
                m_ok = 0; break;
            }
        }
        if (!m_ok) { wprintf(L"  [FAIL] LENEMY.DAT string bounds\n"); fails++; }
        else wprintf(L"  [PASS] LENEMY.DAT (%d record(s) x %d bytes)\n", mcount, MONSTER_REC_SIZE);
    }

    /* 4. lordext.dat */
    LordExtRec lex;
    swprintf(path, MAX_PATH, L"%ls\\LORDEXT.DAT", dir);
    if (!load_lordext(path, &lex, err, 256)) {
        wprintf(L"  [FAIL] load_lordext: %ls\n", err);
        fails++;
    } else {
        wprintf(L"  [PASS] LORDEXT.DAT (%d bytes)\n", LORDEXT_REC_SIZE);
    }

    /* 5. node0.dat & node1.dat */
    NodeConfig nc0, nc1;
    swprintf(path, MAX_PATH, L"%ls\\node0.dat", dir);
    if (!load_node_dat(path, 0, &nc0, err, 256)) {
        wprintf(L"  [FAIL] load_node_dat(0): %ls\n", err);
        fails++;
    } else {
        wprintf(L"  [PASS] node0.dat (BBS=%ls, Type=%ls)\n", nc0.bbs_name, nc0.bbs_type);
    }
    swprintf(path, MAX_PATH, L"%ls\\node1.dat", dir);
    if (!load_node_dat(path, 1, &nc1, err, 256)) {
        wprintf(L"  [FAIL] load_node_dat(1): %ls\n", err);
        fails++;
    } else {
        wprintf(L"  [PASS] node1.dat (BBS=%ls, Type=%ls, Fossil=%d)\n", nc1.bbs_name, nc1.bbs_type, nc1.fossil_mode);
    }

    /* 6. time.dat & 3RDPARTY.DAT */
    int32_t day = 0;
    swprintf(path, MAX_PATH, L"%ls\\time.dat", dir);
    if (!load_time_dat(path, &day, err, 256)) {
        wprintf(L"  [FAIL] load_time_dat: %ls\n", err);
        fails++;
    } else {
        wprintf(L"  [PASS] time.dat (day=%d)\n", (int)day);
    }

    IgmEntry *igms = NULL; int igm_cnt = 0;
    swprintf(path, MAX_PATH, L"%ls\\3RDPARTY.DAT", dir);
    if (!load_3rdparty(path, &igms, &igm_cnt, err, 256)) {
        wprintf(L"  [FAIL] load_3rdparty: %ls\n", err);
        fails++;
    } else {
        wprintf(L"  [PASS] 3RDPARTY.DAT (%d IGM entry/entries)\n", igm_cnt);
    }
    free(igms);

    /* 7. Strict CP437 rejection test */
    PlayerRec tmp_p;
    memset(&tmp_p, 0, sizeof(tmp_p));
    if (write_pstr_w(tmp_p.raw, PL_OFF_NAME, 20, L"Dragon\x2603", L"Test", err, 256)) {
        wprintf(L"  [FAIL] strict CP437 did not reject U+2603\n");
        fails++;
    } else {
        wprintf(L"  [PASS] strict CP437 rejection\n");
    }

    /* 8. Atomic round-trip save test in %TEMP% */
    wchar_t tmpdir[MAX_PATH], tmppath[MAX_PATH];
    GetTempPathW(MAX_PATH, tmpdir);
    swprintf(tmppath, MAX_PATH, L"%ls\\lord_selftest_player.dat", tmpdir);
    DeleteFileW(tmppath);
    if (players && pcount > 0) {
        if (!save_players(tmppath, players, pcount, err, 256)) {
            wprintf(L"  [FAIL] atomic save_players: %ls\n", err);
            fails++;
        } else {
            PlayerRec *reloaded = NULL; int rcnt = 0;
            if (!load_players(tmppath, &reloaded, &rcnt, err, 256) || rcnt != pcount ||
                memcmp(reloaded, players, (size_t)pcount * PLAYER_REC_SIZE) != 0) {
                wprintf(L"  [FAIL] round-trip player.dat mismatch\n");
                fails++;
            } else {
                wprintf(L"  [PASS] atomic round-trip player.dat\n");
            }
            free(reloaded);
            DeleteFileW(tmppath);
        }
    }

    free(players);
    free(monsters);

    wprintf(L"\nSelf-test complete: %d failure(s).\n", fails);
    return fails ? 1 : 0;
}

#endif /* LORD_DATA_H */
