/* Rectangles and handles. Shared with To Heart (LVNS3) */
#include "match.h"

int mem_free(HGLOBAL h);

// FUNCTION 0x40D170
int handle_free(HGLOBAL *h)
{
    if (*h) {
        mem_unlock(*h);
        mem_free(*h);
        *h = 0;
    }
}

// FUNCTION 0x40D460
void rect_set(RECT *r, int left, int top, int right, int bottom)
{
    r->left = left;
    r->top = top;
    r->right = right;
    r->bottom = bottom;
}

// FUNCTION 0x40D4C0
void rect_union(RECT *d, RECT *s)
{
    if (d->left > s->left)
        d->left = s->left;
    if (d->top > s->top)
        d->top = s->top;
    if (d->right < s->right)
        d->right = s->right;
    if (d->bottom < s->bottom)
        d->bottom = s->bottom;
}

// FUNCTION 0x40D500
void rect_copy(RECT *d, RECT *s)
{
    d->left = s->left;
    d->top = s->top;
    d->right = s->right;
    d->bottom = s->bottom;
}
