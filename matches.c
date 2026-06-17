#include "matches.h"
#include <stdio.h>
#include <stdlib.h>

const int PTR_BYTES = sizeof(struct gnode *);

int hasempty(struct gnode *grammar) {
    if (!grammar) {
        fprintf(stderr, "NULL re passed to hasempty()\n");
        return 0;
    }
    //printf("hasempty(%d)\n", re->t);
    switch (grammar->t) {
    case FAIL:
        return 0;
    case CHAR_UNION:
        return 0;
    case CHAR_CONCAT:
        return !((unsigned long)(grammar->l) & 0xFF);
    case UNION:
        return hasempty(grammar->l) || hasempty(grammar->r);
    case CONCAT:
        return hasempty(grammar->l) && hasempty(grammar->r);
    case REPEAT:
        return 1;
    default:
        return 0;
    }
}

struct gnode *deriv(struct gnode *grammar, char c) {
    if (!grammar || !c) {
        fprintf(stderr, "NULL grammar passed to deriv() at char %x\n", c);
        return NULL;
    }
    //printf("deriv(%d)\n", grammar->t);
    struct gnode *out = malloc(sizeof(struct gnode));
    unsigned long l, r;
    switch (grammar->t) {
    case FAIL:
        free(out);
        out = grammar;
        break;
    case CHAR_UNION:
        for (int dir = 0; dir < 2; dir++) {
            char *opts = (char *)(dir ? &grammar->r : &grammar->l);
            for (int i = 0; i < PTR_BYTES && opts[i]; i++) {
                if (opts[i] == c) {
                    out->t = CHAR_CONCAT;
                    out->l = out->r = NULL;
                    return out;
                }
            }
        }
        out->t = FAIL;
        break;
    case CHAR_CONCAT:
        l = (unsigned long)(grammar->l);
        r = (unsigned long)(grammar->r);
        if ((l & 0xFF) == c) {
            out->t = CHAR_CONCAT;
            out->l = (struct renode *)(
                l >> 8 | (r & 0xFF) << ((PTR_BYTES - 1) * 8)
            );
            out->r = (struct gnode *)(r >> 8);
        } else {
            out->t = FAIL;
        }
        break;
    case UNION:
        out->t = UNION;
        out->l = deriv(grammar->l, c);
        out->r = deriv(grammar->r, c);
        break;
    case CONCAT:
        if (hasempty(grammar->l)) {
            free(out);
            out = malloc(3 * sizeof(struct gnode));
            out[0].t = UNION;
            out[0].l = out + 1;
            out[0].r = deriv(grammar->r, c);
            out[1].t = CONCAT;
            out[1].l = deriv(grammar->l, c);
            out[1].r = grammar->r;
        } else {
            out[0].t = CONCAT;
            out[0].l = deriv(grammar->l, c);
            out[0].r = grammar->r;
        }
        break;
    case REPEAT:
        out->t = CONCAT;
        out->l = deriv(grammar->l, c);
        out->r = grammar;
        break;
    default:
        out->t = FAIL;
    }
    return out;
}

int matches(struct gnode *grammar, char *s, int i) {
    if (s[i]) {
        struct gnode *d = deriv(grammar, s[i]);
        //showre(d, stdout, NULL);
        //puts("");
        return matches(d, s, i + 1);
    } else {
        return hasempty(grammar);
    }
}
