#include "graph.h"

int hasempty(struct gnode *grammar);
struct gnode *deriv(struct gnode *grammar, char c);
int matches(struct gnode *grammar, char *s, int i);
