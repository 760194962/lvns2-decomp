/* Loading and saving whole files. Shared with To Heart (LVNS3) */
#include "match.h"

// SYMBOL 0x41DA60 g_ini_value

extern char g_ini_value[];
int     str_format(char *buf, char *fmt, ...);
void    game_exit(char *msg);
HGLOBAL mem_alloc(DWORD size, char *tag);
int     file_size(HFILE f);
#define ERR_OPEN  "\203t\203@\203C\203\213\202\252\212J\202\257\202\334\202\271\202\361 : %s"  /* ファイルが開けません : %s */
#define ERR_ALLOC "\203\201\203\202\203\212\225s\221\253\202\305\202\267 : %s"  /* メモリ不足です : %s */

// FUNCTION 0x407E70
HGLOBAL file_load(char *name, DWORD *size)
{
    char     buf[80], path[256];
    OFSTRUCT of;
    HFILE    f;
    HGLOBAL  h;
    void    *p;

    str_format(path, "%s\\%s", g_ini_value, name);
    f = OpenFile(path, &of, OF_READ);
    if (f == HFILE_ERROR) {
        str_format(buf, ERR_OPEN, name);
        game_exit(buf);
        return 0;
    }
    *size = file_size(f);
    h = mem_alloc(*size, name);
    if (!h) {
        _lclose(f);
        str_format(buf, ERR_ALLOC, name);
        game_exit(buf);
        return 0;
    }
    p = mem_lock(h);
    _lread(f, p, *size);
    _lclose(f);
    mem_unlock(h);
    return h;
}

// FUNCTION 0x407F70
int file_save(char *name, void *data, DWORD size)
{
    char     buf[80], path[256];
    OFSTRUCT of;
    HFILE    f;

    str_format(path, "%s\\%s", g_ini_value, name);
    f = OpenFile(path, &of, OF_CREATE);
    if (f == HFILE_ERROR) {
        str_format(buf, ERR_OPEN, name);
        game_exit(buf);
        return 0;
    }
    _lwrite(f, data, size);
    _lclose(f);
    return 1;
}
