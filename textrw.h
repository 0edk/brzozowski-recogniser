#include <stdio.h>
#include "graph.h"

struct nonterminal {
    struct gnode *node;
    char name[4];
};

struct nonterminals {
    struct nonterminal *list;
    int cap;
};

struct nonterminal *ntseek(struct nonterminals *nt, struct gnode *node, char *name);
struct nonterminal *ntinsert(struct nonterminals *nt, struct gnode *node, char *name);
char *ntname(struct nonterminals *nt, struct nonterminal *target);
struct nonterminals *nttraverse(struct nonterminals *nt, struct gnode *node);

void gwrite(struct gnode *grammar, FILE *f);
struct gnode *gread(FILE *f, struct nonterminals *loopers);
