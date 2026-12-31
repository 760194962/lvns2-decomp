#include "match.h"

// SYMBOL 0x41D872 g_cd_thread
// SYMBOL 0x41D9A8 g_cd_sem
extern WORD   g_cd_thread;
extern HANDLE g_cd_sem;

// SYMBOL 0x418840 g_ini_file
// SYMBOL 0x418844 g_ini_section
// SYMBOL 0x418848 g_ini_key
// SYMBOL 0x41DA60 g_ini_value
// SYMBOL 0x40A3F0 cd_open
// SYMBOL 0x40A550 cd_close
// SYMBOL 0x408040 font_load
// SYMBOL 0x408220 font_free
// SYMBOL 0x408230 pak_load
// SYMBOL 0x409760 ini_read
// SYMBOL 0x40D170 handle_free
// SYMBOL 0x41A560 g_knj
// SYMBOL 0x41D6E0 g_bg_image
// ?SYMBOL 0x418920 g_chr_image
// SYMBOL 0x41A54C g_scn_event
// SYMBOL 0x41A564 g_scn_text
// SYMBOL 0x41D730 g_se_data
// SYMBOL 0x41A554 g_mem_418954
// SYMBOL 0x41D734 g_hwnd

extern char   *g_ini_file, *g_ini_section, *g_ini_key;
extern char    g_ini_value[256];
extern HGLOBAL g_knj, g_bg_image, g_chr_image[8], g_scn_event, g_scn_text, g_se_data, g_mem_418954;

void    cd_open(int quiet);
void    cd_close(void);
int     font_load(void);
void    font_free(void);
HGLOBAL pak_load(char *name, DWORD *size);
void    ini_read(void);

// FUNCTION 0x40CE00
int game_init(void)
{
    DWORD size;

    GetPrivateProfileString(g_ini_section, g_ini_key, 0, g_ini_value, 256, g_ini_file);
    g_cd_thread++;
    WaitForSingleObject(g_cd_sem, INFINITE);
    cd_open(0);
    ReleaseSemaphore(g_cd_sem, 1, 0);
    g_cd_thread--;
    if (!font_load())
        return 0;
    g_knj = pak_load("KNJ_ALL.KNJ", &size);
    if (!g_knj)
        return 0;
    SetTimer(g_hwnd, 1, 60, 0);
    ini_read();
    return 1;
}

// FUNCTION 0x40CEC0
void game_free(void)
{
    KillTimer(g_hwnd, 1);
    handle_free(&g_knj);
    handle_free(&g_bg_image);
    handle_free(&g_scn_event);
    handle_free(&g_scn_text);
    handle_free(&g_se_data);
    handle_free(&g_mem_418954);
    font_free();
    cd_close();
}
