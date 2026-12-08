/*
 * lord_theme.h — Visual system for the Legend of the Red Dragon data editor.
 * Crimson, warm gold, and parchment/obsidian chrome. Light and dark share one design.
 */

#ifndef LORD_THEME_H
#define LORD_THEME_H

#include <windows.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <dwmapi.h>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#ifndef DWMWA_TEXT_COLOR
#define DWMWA_TEXT_COLOR 36
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif

typedef struct {
    int dark;
    COLORREF window;
    COLORREF toolbar;
    COLORREF toolbar_border;
    COLORREF surface;
    COLORREF surface_alt;
    COLORREF border;
    COLORREF text;
    COLORREF text_muted;
    COLORREF accent;
    COLORREF accent_hover;
    COLORREF accent_text;
    COLORREF btn;
    COLORREF btn_hover;
    COLORREF btn_border;
    COLORREF btn_primary;
    COLORREF btn_primary_text;
    COLORREF tab_sel;
    COLORREF tab_track;
    COLORREF lv_bg;
    COLORREF lv_text;
    COLORREF lv_sel_bg;
    COLORREF lv_sel_text;
    COLORREF edit_bg;
    COLORREF edit_text;
    COLORREF group_text;
    COLORREF status_bg;
    COLORREF status_text;
    COLORREF sidebar;
    COLORREF card;
    COLORREF accent_soft;
} LordPalette;

typedef struct {
    LordPalette c;
    HBRUSH br_window, br_surface, br_surface_alt, br_edit, br_toolbar;
    HBRUSH br_btn, br_btn_primary, br_tab_track, br_sidebar, br_card, br_status;
    HFONT font_title;
    HFONT font_display;
    HFONT font_ui;
    HFONT font_caption;
    HFONT font_mono;
    HWND hwnd_root;
    HWND hwnd_toolbar;
    HWND hot_btn;
} LordTheme;

static LordTheme g_th;

static LordPalette lord_palette_light(void) {
    LordPalette p;
    memset(&p, 0, sizeof(p));
    p.dark = 0;
    p.window = RGB(245, 239, 231);
    p.toolbar = RGB(251, 247, 242);
    p.toolbar_border = RGB(214, 198, 182);
    p.surface = RGB(253, 250, 246);
    p.surface_alt = RGB(245, 238, 229);
    p.border = RGB(214, 198, 182);
    p.text = RGB(30, 20, 18);
    p.text_muted = RGB(114, 92, 82);
    p.accent = RGB(158, 34, 34);        /* Dragon Crimson */
    p.accent_hover = RGB(130, 24, 24);
    p.accent_text = RGB(255, 248, 240);
    p.btn = RGB(253, 250, 246);
    p.btn_hover = RGB(244, 232, 222);
    p.btn_border = RGB(198, 178, 162);
    p.btn_primary = RGB(158, 34, 34);
    p.btn_primary_text = RGB(255, 248, 240);
    p.tab_sel = RGB(158, 34, 34);
    p.tab_track = RGB(245, 239, 231);
    p.lv_bg = RGB(253, 250, 246);
    p.lv_text = RGB(30, 20, 18);
    p.lv_sel_bg = RGB(242, 222, 214);
    p.lv_sel_text = RGB(86, 18, 18);
    p.edit_bg = RGB(255, 253, 250);
    p.edit_text = RGB(30, 20, 18);
    p.group_text = RGB(142, 34, 28);
    p.status_bg = RGB(238, 229, 218);
    p.status_text = RGB(96, 74, 64);
    p.sidebar = RGB(238, 229, 218);
    p.card = RGB(255, 252, 248);
    p.accent_soft = RGB(242, 218, 210);
    return p;
}

static LordPalette lord_palette_dark(void) {
    LordPalette p;
    memset(&p, 0, sizeof(p));
    p.dark = 1;
    p.window = RGB(14, 12, 14);
    p.toolbar = RGB(20, 16, 18);
    p.toolbar_border = RGB(56, 40, 42);
    p.surface = RGB(22, 18, 20);
    p.surface_alt = RGB(28, 22, 24);
    p.border = RGB(62, 46, 48);
    p.text = RGB(244, 236, 226);
    p.text_muted = RGB(164, 146, 138);
    p.accent = RGB(218, 162, 62);       /* Dragon Gold */
    p.accent_hover = RGB(234, 184, 92);
    p.accent_text = RGB(24, 16, 10);
    p.btn = RGB(34, 26, 28);
    p.btn_hover = RGB(48, 36, 38);
    p.btn_border = RGB(82, 58, 60);
    p.btn_primary = RGB(182, 42, 38);   /* Dragon Crimson */
    p.btn_primary_text = RGB(255, 246, 238);
    p.tab_sel = RGB(218, 162, 62);
    p.tab_track = RGB(20, 16, 18);
    p.lv_bg = RGB(18, 15, 17);
    p.lv_text = RGB(244, 236, 226);
    p.lv_sel_bg = RGB(68, 32, 32);
    p.lv_sel_text = RGB(255, 240, 222);
    p.edit_bg = RGB(12, 10, 12);
    p.edit_text = RGB(244, 236, 226);
    p.group_text = RGB(226, 178, 86);
    p.status_bg = RGB(12, 10, 12);
    p.status_text = RGB(176, 158, 148);
    p.sidebar = RGB(16, 13, 15);
    p.card = RGB(26, 21, 23);
    p.accent_soft = RGB(58, 28, 28);
    return p;
}

static void lord_theme_free_brushes(void) {
    HBRUSH *brs[] = {
        &g_th.br_window, &g_th.br_surface, &g_th.br_surface_alt, &g_th.br_edit,
        &g_th.br_toolbar, &g_th.br_btn, &g_th.br_btn_primary, &g_th.br_tab_track,
        &g_th.br_sidebar, &g_th.br_card, &g_th.br_status
    };
    for (int i = 0; i < (int)(sizeof(brs) / sizeof(brs[0])); i++) {
        if (*brs[i]) { DeleteObject(*brs[i]); *brs[i] = NULL; }
    }
}

static void lord_theme_rebuild_brushes(void) {
    lord_theme_free_brushes();
    const LordPalette *c = &g_th.c;
    g_th.br_window = CreateSolidBrush(c->window);
    g_th.br_surface = CreateSolidBrush(c->surface);
    g_th.br_surface_alt = CreateSolidBrush(c->surface_alt);
    g_th.br_edit = CreateSolidBrush(c->edit_bg);
    g_th.br_toolbar = CreateSolidBrush(c->toolbar);
    g_th.br_btn = CreateSolidBrush(c->btn);
    g_th.br_btn_primary = CreateSolidBrush(c->btn_primary);
    g_th.br_tab_track = CreateSolidBrush(c->tab_track);
    g_th.br_sidebar = CreateSolidBrush(c->sidebar);
    g_th.br_card = CreateSolidBrush(c->card);
    g_th.br_status = CreateSolidBrush(c->status_bg);
}

static void lord_theme_set_dark(int dark) {
    g_th.c = dark ? lord_palette_dark() : lord_palette_light();
    lord_theme_rebuild_brushes();
}

static void lord_allow_dark_mode(void) {
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux) ux = LoadLibraryW(L"uxtheme.dll");
    if (!ux) return;
    typedef BOOL (WINAPI *SetPreferredAppModeFn)(int);
    SetPreferredAppModeFn fn = (SetPreferredAppModeFn)(void *)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    if (fn) fn(1);
}

static void lord_theme_init(HWND root, int start_dark) {
    memset(&g_th, 0, sizeof(g_th));
    g_th.hwnd_root = root;
    lord_allow_dark_mode();
    lord_theme_set_dark(start_dark);
}

static void lord_theme_bind_fonts(HFONT display, HFONT title, HFONT ui, HFONT caption, HFONT mono) {
    g_th.font_display = display;
    g_th.font_title = title;
    g_th.font_ui = ui;
    g_th.font_caption = caption;
    g_th.font_mono = mono;
}

static void lord_dwm_set_dark(HWND hwnd, int dark) {
    BOOL on = dark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &on, sizeof(on));
    COLORREF border = dark ? RGB(56, 40, 42) : RGB(180, 156, 138);
    COLORREF caption = g_th.c.sidebar;
    COLORREF caption_text = g_th.c.text;
    int corner = DWMWCP_ROUND;
    DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &border, sizeof(border));
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &caption, sizeof(caption));
    DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &caption_text, sizeof(caption_text));
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
}

static BOOL lord_is_groupbox(HWND ctrl) {
    wchar_t cls[16];
    if (GetClassNameW(ctrl, cls, 16) && wcscmp(cls, L"Button") == 0) {
        if ((GetWindowLongW(ctrl, GWL_STYLE) & BS_TYPEMASK) == BS_GROUPBOX) return TRUE;
    }
    return FALSE;
}

static BOOL lord_is_check_or_radio(HWND ctrl) {
    wchar_t cls[16];
    if (!GetClassNameW(ctrl, cls, 16) || wcscmp(cls, L"Button") != 0) return FALSE;
    UINT t = (UINT)(GetWindowLongW(ctrl, GWL_STYLE) & BS_TYPEMASK);
    return t == BS_AUTOCHECKBOX || t == BS_CHECKBOX || t == BS_3STATE ||
           t == BS_AUTORADIOBUTTON || t == BS_RADIOBUTTON;
}

/* Primary & quiet button IDs (must match lord_editor.c enum) */
static BOOL lord_is_primary_btn(int id) {
    if (id == 1003 || id == 1004) return TRUE; /* Save Tab, Save All */
    if (id == 2001) return TRUE;               /* Apply Game Options */
    if (id == 3005) return TRUE;               /* Apply Node */
    if (id == 4005) return TRUE;               /* Apply Player */
    if (id == 5005) return TRUE;               /* Apply Monster */
    if (id == 6005 || id == 6010) return TRUE; /* Apply IGM / Save Security */
    if (id == 7002 || id == 7005) return TRUE; /* Save Time / Save Text */
    if (id == 8005) return TRUE;               /* Color Editor Apply */
    return FALSE;
}

static BOOL lord_is_quiet_btn(int id) {
    if (id == 2002 || id == 3006 || id == 4006 || id == 5006 || id == 8006) return TRUE;
    return FALSE;
}

static LRESULT CALLBACK lord_header_subclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                             UINT_PTR sid, DWORD_PTR ref) {
    (void)sid; (void)ref;
    if (msg == WM_ERASEBKGND) {
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect((HDC)wp, &rc, g_th.br_surface_alt ? g_th.br_surface_alt : g_th.br_surface);
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, g_th.br_surface_alt ? g_th.br_surface_alt : g_th.br_surface);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, g_th.c.text_muted);
        HFONT f = g_th.font_caption ? g_th.font_caption : g_th.font_ui;
        HFONT of = f ? (HFONT)SelectObject(hdc, f) : NULL;
        int n = Header_GetItemCount(hwnd);
        for (int i = 0; i < n; i++) {
            RECT ir;
            if (!Header_GetItemRect(hwnd, i, &ir)) continue;
            wchar_t text[160];
            HDITEMW hi;
            memset(&hi, 0, sizeof(hi));
            hi.mask = HDI_TEXT | HDI_FORMAT;
            hi.pszText = text;
            hi.cchTextMax = 160;
            text[0] = 0;
            Header_GetItem(hwnd, i, &hi);
            RECT tr = ir;
            tr.left += 10;
            tr.right -= 6;
            UINT dt = DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX;
            if (hi.fmt & HDF_RIGHT) dt |= DT_RIGHT;
            else if (hi.fmt & HDF_CENTER) dt |= DT_CENTER;
            else dt |= DT_LEFT;
            DrawTextW(hdc, text, -1, &tr, dt);
            if (i + 1 < n) {
                HPEN pen = CreatePen(PS_SOLID, 1, g_th.c.border);
                HPEN op = (HPEN)SelectObject(hdc, pen);
                MoveToEx(hdc, ir.right - 1, ir.top + 6, NULL);
                LineTo(hdc, ir.right - 1, ir.bottom - 6);
                SelectObject(hdc, op);
                DeleteObject(pen);
            }
        }
        HPEN rule = CreatePen(PS_SOLID, 1, g_th.c.border);
        HPEN oldp = (HPEN)SelectObject(hdc, rule);
        MoveToEx(hdc, 0, rc.bottom - 1, NULL);
        LineTo(hdc, rc.right, rc.bottom - 1);
        SelectObject(hdc, oldp);
        DeleteObject(rule);
        if (of) SelectObject(hdc, of);
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static void lord_style_listview(HWND lv) {
    if (!lv) return;
    const LordPalette *c = &g_th.c;
    ListView_SetBkColor(lv, c->lv_bg);
    ListView_SetTextBkColor(lv, c->lv_bg);
    ListView_SetTextColor(lv, c->lv_text);
    ListView_SetOutlineColor(lv, c->border);
    SendMessageW(lv, LVM_SETEXTENDEDLISTVIEWSTYLE, 0,
                 LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_INFOTIP);
    const wchar_t *th = c->dark ? L"DarkMode_Explorer" : L"Explorer";
    SetWindowTheme(lv, th, NULL);
    HWND hdr = ListView_GetHeader(lv);
    if (hdr) {
        SetWindowTheme(hdr, L"", L"");
        SetWindowSubclass(hdr, lord_header_subclass, 5, 0);
        if (g_th.font_caption) SendMessageW(hdr, WM_SETFONT, (WPARAM)g_th.font_caption, TRUE);
    }
}

static void lord_theme_register_listviews(void);
static void lord_theme_style_listviews(void) {
    lord_theme_register_listviews();
}

static void lord_style_control(HWND ctrl) {
    if (!ctrl) return;
    wchar_t cls[32];
    if (!GetClassNameW(ctrl, cls, 32)) return;
    const wchar_t *explorer = g_th.c.dark ? L"DarkMode_Explorer" : L"Explorer";
    if (wcscmp(cls, L"Edit") == 0 || wcscmp(cls, L"ComboBox") == 0) {
        SetWindowTheme(ctrl, g_th.c.dark ? L"DarkMode_CFD" : L"CFD", NULL);
    } else if (wcscmp(cls, L"Button") == 0 || wcscmp(cls, L"ListBox") == 0 || wcscmp(cls, L"LordPanel") == 0) {
        SetWindowTheme(ctrl, explorer, NULL);
    } else if (wcscmp(cls, L"SysListView32") == 0) {
        lord_style_listview(ctrl);
    }
}

static void lord_restyle_tree(HWND h) {
    if (!h) return;
    lord_style_control(h);
    RedrawWindow(h, NULL, NULL, RDW_FRAME | RDW_INVALIDATE | RDW_ERASE);
    for (HWND c = GetWindow(h, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) {
        lord_restyle_tree(c);
    }
}

static void lord_invalidate_tree(HWND h) {
    if (!h) return;
    InvalidateRect(h, NULL, TRUE);
    for (HWND c = GetWindow(h, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) {
        lord_invalidate_tree(c);
    }
}

static LRESULT CALLBACK lord_btn_subclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                          UINT_PTR sid, DWORD_PTR ref) {
    (void)sid; (void)ref;
    if (msg == WM_MOUSEMOVE) {
        if (g_th.hot_btn != hwnd) {
            HWND old = g_th.hot_btn;
            g_th.hot_btn = hwnd;
            if (old) InvalidateRect(old, NULL, FALSE);
            InvalidateRect(hwnd, NULL, FALSE);
            TRACKMOUSEEVENT tme;
            memset(&tme, 0, sizeof(tme));
            tme.cbSize = sizeof(tme);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            TrackMouseEvent(&tme);
        }
    } else if (msg == WM_MOUSELEAVE) {
        if (g_th.hot_btn == hwnd) g_th.hot_btn = NULL;
        InvalidateRect(hwnd, NULL, FALSE);
    } else if (msg == WM_NCDESTROY) {
        if (g_th.hot_btn == hwnd) g_th.hot_btn = NULL;
        RemoveWindowSubclass(hwnd, lord_btn_subclass, sid);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK lord_edit_subclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                           UINT_PTR sid, DWORD_PTR ref) {
    (void)ref;
    if (msg == WM_NCPAINT) {
        LRESULT hit = DefSubclassProc(hwnd, msg, wp, lp);
        HDC hdc = GetWindowDC(hwnd);
        if (hdc) {
            RECT rc;
            GetWindowRect(hwnd, &rc);
            OffsetRect(&rc, -rc.left, -rc.top);
            int focused = (GetFocus() == hwnd);
            COLORREF edge = focused ? g_th.c.accent : g_th.c.border;
            HPEN pen = CreatePen(PS_SOLID, 1, edge);
            HPEN op = (HPEN)SelectObject(hdc, pen);
            HBRUSH ob = (HBRUSH)SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
            Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
            SelectObject(hdc, ob);
            SelectObject(hdc, op);
            DeleteObject(pen);
            ReleaseDC(hwnd, hdc);
        }
        return hit;
    }
    if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS) {
        LRESULT hit = DefSubclassProc(hwnd, msg, wp, lp);
        RedrawWindow(hwnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
        return hit;
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, lord_edit_subclass, sid);
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static void lord_draw_card(HDC hdc, int x, int y, int w, int h) {
    RECT rc = { x, y, x + w, y + h };
    HBRUSH br = CreateSolidBrush(g_th.c.card);
    HPEN pen = CreatePen(PS_SOLID, 1, g_th.c.border);
    HBRUSH ob = (HBRUSH)SelectObject(hdc, br);
    HPEN op = (HPEN)SelectObject(hdc, pen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 10, 10);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(br);
    DeleteObject(pen);
}

static void lord_paint_section_header(HDC hdc, HWND hwnd) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    wchar_t title[160];
    GetWindowTextW(hwnd, title, 160);
    if (g_th.br_card) FillRect(hdc, &rc, g_th.br_card);

    RECT mark = { 0, 4, 3, 16 };
    HBRUSH ab = CreateSolidBrush(g_th.c.accent);
    FillRect(hdc, &mark, ab);
    DeleteObject(ab);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, g_th.c.group_text);
    HFONT font = g_th.font_caption ? g_th.font_caption : (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HFONT of = (HFONT)SelectObject(hdc, font);
    RECT tr = { 10, 0, rc.right - 8, 20 };
    DrawTextW(hdc, title, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SIZE sz = {0};
    GetTextExtentPoint32W(hdc, title, (int)wcslen(title), &sz);
    int x = 10 + sz.cx + 10;
    if (x < rc.right - 6) {
        HPEN pen = CreatePen(PS_SOLID, 1, g_th.c.border);
        HPEN op = (HPEN)SelectObject(hdc, pen);
        MoveToEx(hdc, x, 10, NULL);
        LineTo(hdc, rc.right - 2, 10);
        SelectObject(hdc, op);
        DeleteObject(pen);
    }
    SelectObject(hdc, of);
}

static LRESULT CALLBACK lord_group_subclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                            UINT_PTR sid, DWORD_PTR ref) {
    (void)ref;
    if (msg == WM_ERASEBKGND) {
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect((HDC)wp, &rc, g_th.br_card ? g_th.br_card : g_th.br_surface);
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        lord_paint_section_header(hdc, hwnd);
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, lord_group_subclass, sid);
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static void lord_watch_button(HWND btn) {
    if (btn) SetWindowSubclass(btn, lord_btn_subclass, 1, 0);
}

static void lord_watch_edit(HWND edit) {
    if (edit) SetWindowSubclass(edit, lord_edit_subclass, 2, 0);
}

static void lord_watch_groupbox(HWND box) {
    if (box) {
        SetWindowTheme(box, L"", L"");
        SetWindowSubclass(box, lord_group_subclass, 3, 0);
    }
}

static LRESULT lord_handle_ctlcolor(HWND ctrl, HDC hdc, UINT msg) {
    const LordPalette *c = &g_th.c;
    if (msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX) {
        SetBkColor(hdc, c->edit_bg);
        SetTextColor(hdc, c->edit_text);
        return (LRESULT)g_th.br_edit;
    }
    if (msg == WM_CTLCOLORSTATIC) {
        SetBkMode(hdc, TRANSPARENT);
        HFONT f = (HFONT)SendMessageW(ctrl, WM_GETFONT, 0, 0);
        SetTextColor(hdc, c->text);
        HWND parent = GetParent(ctrl);
        if (parent == g_th.hwnd_toolbar) {
            if (f == g_th.font_title || f == g_th.font_display) SetTextColor(hdc, c->text);
            else SetTextColor(hdc, c->text_muted);
            return (LRESULT)g_th.br_toolbar;
        }
        wchar_t pcls[32];
        if (parent && GetClassNameW(parent, pcls, 32) && wcscmp(pcls, L"LordNav") == 0) {
            SetTextColor(hdc, c->text_muted);
            return (LRESULT)g_th.br_sidebar;
        }
        if (parent && GetClassNameW(parent, pcls, 32) && wcscmp(pcls, L"LordSidebar") == 0) {
            SetTextColor(hdc, c->accent);
            return (LRESULT)g_th.br_sidebar;
        }
        if (lord_is_groupbox(ctrl)) {
            SetTextColor(hdc, c->group_text);
            return (LRESULT)g_th.br_card;
        }
        if (f == g_th.font_caption) SetTextColor(hdc, c->group_text);
        /* Controls inside card-based panes use br_card unless they are on subpanels */
        HWND parent2 = GetParent(ctrl);
        if (parent2 == g_th.hwnd_root) return (LRESULT)g_th.br_surface;
        return (LRESULT)g_th.br_card;
    }
    if (msg == WM_CTLCOLORBTN) {
        if (lord_is_check_or_radio(ctrl) || lord_is_groupbox(ctrl)) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, c->text);
            HWND parent = GetParent(ctrl);
            wchar_t pcls[32];
            if (parent && GetClassNameW(parent, pcls, 32) && wcscmp(pcls, L"LordSidebar") == 0)
                return (LRESULT)g_th.br_sidebar;
            return (LRESULT)g_th.br_card;
        }
        int id = GetDlgCtrlID(ctrl);
        if (lord_is_primary_btn(id)) {
            SetBkColor(hdc, c->btn_primary);
            SetTextColor(hdc, c->btn_primary_text);
            return (LRESULT)g_th.br_btn_primary;
        }
        SetBkColor(hdc, c->btn);
        SetTextColor(hdc, c->text);
        return (LRESULT)g_th.br_btn;
    }
    return 0;
}

static void lord_fill_round_rect(HDC hdc, const RECT *rc, COLORREF fill, COLORREF border, int radius) {
    HBRUSH br = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HBRUSH ob = (HBRUSH)SelectObject(hdc, br);
    HPEN op = (HPEN)SelectObject(hdc, pen);
    int r = radius < 1 ? 1 : radius;
    RoundRect(hdc, rc->left, rc->top, rc->right, rc->bottom, r, r);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(br);
    DeleteObject(pen);
}

static void lord_draw_push_button(const DRAWITEMSTRUCT *dis) {
    const LordPalette *c = &g_th.c;
    int id = (int)dis->CtlID;
    int primary = lord_is_primary_btn(id);
    int quiet = lord_is_quiet_btn(id);
    BOOL pressed = (dis->itemState & ODS_SELECTED) != 0;
    BOOL disabled = (dis->itemState & ODS_DISABLED) != 0;
    BOOL hot = (g_th.hot_btn == dis->hwndItem) || pressed;
    BOOL focused = (dis->itemState & ODS_FOCUS) != 0;

    RECT r = dis->rcItem;
    InflateRect(&r, -1, -1);
    COLORREF fill = primary ? c->btn_primary : (quiet ? c->surface : c->btn);
    COLORREF border = primary ? c->btn_primary : c->btn_border;
    COLORREF text = primary ? c->btn_primary_text : (quiet ? c->text_muted : c->text);
    if (!disabled && hot && !primary) fill = c->btn_hover;
    if (!disabled && hot && primary) fill = c->accent_hover;
    if (!disabled && pressed && primary) fill = c->accent;
    if (disabled) {
        fill = c->surface_alt;
        border = c->border;
        text = c->text_muted;
    }
    if (focused && !primary) border = c->accent;
    int rad = (r.bottom - r.top) < 26 ? 6 : 8;
    lord_fill_round_rect(dis->hDC, &r, fill, border, rad);

    wchar_t cap[96];
    GetWindowTextW(dis->hwndItem, cap, 96);
    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, text);
    HFONT f = (HFONT)SendMessageW(dis->hwndItem, WM_GETFONT, 0, 0);
    if (!f) f = g_th.font_ui;
    HFONT of = f ? (HFONT)SelectObject(dis->hDC, f) : NULL;
    DrawTextW(dis->hDC, cap, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (of) SelectObject(dis->hDC, of);
}

static BOOL lord_is_swatch_id(int id) {
    if (id >= 8100 && id < 8120) return TRUE;
    return FALSE;
}

static LRESULT lord_handle_draw_item(const DRAWITEMSTRUCT *dis) {
    if (!dis || dis->CtlType != ODT_BUTTON) return FALSE;
    int id = (int)dis->CtlID;
    if (lord_is_swatch_id(id)) return FALSE;
    if (id >= 1090 && id < 1096) return FALSE;
    if (id >= 4300 && id <= 4301) return FALSE;
    lord_draw_push_button(dis);
    return TRUE;
}

static void lord_theme_apply(HWND root) {
    g_th.hwnd_root = root;
    lord_dwm_set_dark(root, g_th.c.dark);
    if (g_th.hwnd_toolbar) InvalidateRect(g_th.hwnd_toolbar, NULL, TRUE);
    lord_theme_style_listviews();
    lord_restyle_tree(root);
    lord_invalidate_tree(root);
}

static void lord_theme_toggle(HWND root, HWND hBtnTheme) {
    lord_theme_set_dark(!g_th.c.dark);
    lord_theme_apply(root);
    if (hBtnTheme) {
        SetWindowTextW(hBtnTheme, g_th.c.dark ? L"Light appearance" : L"Dark appearance");
    }
}

static LRESULT lord_panel_erase(HWND hwnd, HDC hdc) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    FillRect(hdc, &rc, g_th.br_surface);
    return 1;
}

static LRESULT lord_sidebar_erase(HWND hwnd, HDC hdc) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    FillRect(hdc, &rc, g_th.br_sidebar);
    HPEN pen = CreatePen(PS_SOLID, 1, g_th.c.border);
    HPEN op = (HPEN)SelectObject(hdc, pen);
    MoveToEx(hdc, rc.right - 1, 0, NULL);
    LineTo(hdc, rc.right - 1, rc.bottom);
    SelectObject(hdc, op);
    DeleteObject(pen);
    return 1;
}

static void lord_paint_color_swatch(HDC hdc, const RECT *rc, COLORREF rgb, COLORREF text_rgb,
                                    const wchar_t *label, UINT state, HFONT font) {
    BOOL hot = (state & ODS_SELECTED) || (state & ODS_FOCUS);
    RECT r = *rc;
    InflateRect(&r, -1, -1);
    HBRUSH br = CreateSolidBrush(rgb);
    FillRect(hdc, &r, br);
    DeleteObject(br);
    COLORREF border = hot ? g_th.c.accent : g_th.c.border;
    HPEN pen = CreatePen(PS_SOLID, hot ? 2 : 1, border);
    HPEN op = (HPEN)SelectObject(hdc, pen);
    HBRUSH nb = (HBRUSH)GetStockObject(HOLLOW_BRUSH);
    HBRUSH ob = (HBRUSH)SelectObject(hdc, nb);
    RoundRect(hdc, r.left, r.top, r.right - 1, r.bottom - 1, 4, 4);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(pen);
    if (label && label[0]) {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, text_rgb);
        HFONT of = font ? (HFONT)SelectObject(hdc, font) : NULL;
        DrawTextW(hdc, label, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        if (of) SelectObject(hdc, of);
    }
}

static void lord_paint_status(HWND hwnd, HDC hdc) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    FillRect(hdc, &rc, g_th.br_status);
    RECT rule = { 0, 0, rc.right, 1 };
    HBRUSH line = CreateSolidBrush(g_th.c.border);
    FillRect(hdc, &rule, line);
    DeleteObject(line);
    RECT mark = { 0, 0, 36, 2 };
    HBRUSH accent = CreateSolidBrush(g_th.c.accent);
    FillRect(hdc, &mark, accent);
    DeleteObject(accent);

    int edges[8];
    int n = (int)SendMessageW(hwnd, SB_GETPARTS, 8, (LPARAM)edges);
    if (n < 1) n = 1;
    if (n > 8) n = 8;
    SetBkMode(hdc, TRANSPARENT);
    HFONT font = g_th.font_ui ? g_th.font_ui : (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HFONT of = (HFONT)SelectObject(hdc, font);
    int x0 = 0;
    for (int i = 0; i < n; i++) {
        int x1 = (edges[i] < 0) ? rc.right : edges[i];
        wchar_t buf[512];
        buf[0] = 0;
        SendMessageW(hwnd, SB_GETTEXTW, (WPARAM)i, (LPARAM)buf);
        RECT pr = { x0 + 14, 1, x1 - 10, rc.bottom };
        SetTextColor(hdc, (i == 0) ? g_th.c.status_text : g_th.c.text_muted);
        UINT fmt = DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX;
        fmt |= (i == n - 1 && n > 1) ? DT_RIGHT : DT_LEFT;
        DrawTextW(hdc, buf, -1, &pr, fmt);
        x0 = x1;
    }
    SelectObject(hdc, of);
}

static LRESULT CALLBACK lord_status_subclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                             UINT_PTR sid, DWORD_PTR ref) {
    (void)ref;
    if (msg == WM_ERASEBKGND) {
        lord_paint_status(hwnd, (HDC)wp);
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        lord_paint_status(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, lord_status_subclass, sid);
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static void lord_watch_status(HWND bar) {
    if (bar) SetWindowSubclass(bar, lord_status_subclass, 4, 0);
}

static void lord_sink_groupboxes(HWND h) {
    if (!h) return;
    HWND boxes[64];
    int n = 0;
    for (HWND c = GetWindow(h, GW_CHILD); c && n < 64; c = GetWindow(c, GW_HWNDNEXT)) {
        lord_sink_groupboxes(c);
        if (lord_is_groupbox(c)) boxes[n++] = c;
    }
    for (int i = 0; i < n; i++) {
        SetWindowPos(boxes[i], HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

#endif /* LORD_THEME_H */
