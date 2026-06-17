#include "textrw.h"
#include <stdlib.h>
#include <string.h>

void gwhelper(
    struct gnode *grammar, FILE *f, struct nonterminals *loopers, char rootlike
) {
    if (!rootlike) {
        struct nonterminal *sought = ntseek(loopers, grammar, NULL);
        if (sought && sought->name[0]) {
            fprintf(f, "%s", sought->name);
            return;
        }
    }
    char *left = (char *)(&grammar->l);
    char *right = (char *)(&grammar->r);
    switch (grammar->t) {
    case FAIL:
        fprintf(f, "∅");
        break;
    case CHAR_UNION:
        fprintf(f, "[%s%s]", left, right);
        break;
    case CHAR_CONCAT:
        if (grammar->l || grammar->r) {
            fprintf(f, "%s%s", left, right);
        } else {
            fprintf(f, "ε");
        }
        break;
    case UNION:
        fprintf(f, "(");
        gwhelper(grammar->l, f, loopers, 0);
        fprintf(f, " + ");
        gwhelper(grammar->r, f, loopers, 0);
        fprintf(f, ")");
        break;
    case CONCAT:
        gwhelper(grammar->l, f, loopers, 0);
        fprintf(f, " ");
        gwhelper(grammar->r, f, loopers, 0);
        break;
    case REPEAT:
        fprintf(f, "(");
        gwhelper(grammar->l, f, loopers, 0);
        fprintf(f, ")*");
        break;
    default:
        fprintf(f, "INVALID");
        break;
    }
}

void gwrite(struct gnode *grammar, FILE *f) {
    if (!grammar) {
        fprintf(stderr, "NULL grammar passed to gwrite()\n");
        return;
    }
    struct nonterminals *nt = nttraverse(NULL, grammar);
    ntname(nt, ntseek(nt, grammar, NULL));
    for (int i = 0; i < nt->cap && nt->list[i].node; i++) {
        struct nonterminal *rule = nt->list + i;
        if (rule->name[0]) {
            fprintf(f, "%s = ", rule->name);
            gwhelper(rule->node, f, nt, 1);
            fprintf(f, "\n");
        }
    }
}
