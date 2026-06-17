#include "textrw.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

struct nonterminal *ntseek(
    struct nonterminals *nt, struct gnode *node, char *name
) {
    for (int i = 0; i < nt->cap && nt->list[i].node; i++) {
        if (
            node && nt->list[i].node == node ||
            name && !strcmp(nt->list[i].name, name)
        ) {
            return nt->list + i;
        }
    }
    return NULL;
}

struct nonterminal *ntinsert(
    struct nonterminals *nt, struct gnode *node, char *name
) {
    int i = 0;
    for (; i < nt->cap && nt->list[i].node; i++) {
        if (
            node && nt->list[i].node == node ||
            name && !strcmp(nt->list[i].name, name)
        ) {
            return nt->list + i;
        }
    }
    if (i == nt->cap) {
        nt->cap *= 2;
        nt->list = realloc(nt->list, sizeof(struct nonterminal) * nt->cap);
    }
    nt->list[i].node = node;
    strcpy(nt->list[i].name, name ? name : "");
    nt->list[i + 1].node = NULL;
    return nt->list + i;
}

const int ALPHABET = 26;

char *ntname(struct nonterminals *nt, struct nonterminal *target) {
    if (target->name[0]) {
        return target->name;
    }
    char used[ALPHABET];
    for (int i = 0; i < ALPHABET; i++) {
        used[i] = 0;
    }
    for (int i = 0; i < nt->cap && nt->list[i].node; i++) {
        char first = nt->list[i].name[0];
        if (first) {
            used[first - 'A'] = 1;
        }
    }
    if (target == nt->list && !used['S' - 'A']) {
        target->name[0] = 'S';
        target->name[1] = 0;
        return target->name;
    }
    for (int i = 0; i < ALPHABET; i++) {
        if (!used[i]) {
            target->name[0] = 'A' + i;
            target->name[1] = 0;
            return target->name;
        }
    }
    fprintf(stderr, "couldn't name nonterminal\n");
    return NULL;
}

struct nonterminals *nttraverse(struct nonterminals *nt, struct gnode *node) {
    if (!nt) {
        nt = malloc(sizeof(struct nonterminals));
        nt->cap = 16;
        nt->list = calloc(sizeof(struct nonterminal), nt->cap);
    }
    struct nonterminal *sought = ntseek(nt, node, NULL);
    if (sought) {
        if (sought == nt->list) {
            strcpy(nt->list[0].name, "S");
        } else {
            ntname(nt, sought);
        }
        return nt;
    } else {
        ntinsert(nt, node, NULL);
    }
    switch (node->t) {
    case UNION:
    case CONCAT:
        nttraverse(nt, node->r);
    case REPEAT:
        nttraverse(nt, node->l);
    case FAIL:
    case CHAR_UNION:
    case CHAR_CONCAT:
        break;
    default:
        fprintf(stderr, "INVALID");
        break;
    }
    return nt;
}
