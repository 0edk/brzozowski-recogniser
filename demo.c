#include <string.h>
#include "textrw.h"
#include "matches.h"

int main(void) {
    // 0* via a CFG instead of a regexp
    struct gnode repeat_cfg[4] = {
        { .t = UNION, .l = repeat_cfg + 1, .r = repeat_cfg + 2 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = CONCAT, .l = repeat_cfg + 3, .r = repeat_cfg },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x30), .r = NULL },
    };
    // 0^n 1^n 0^k
    struct gnode count_extra[10] = {
        { .t = CONCAT, .l = count_extra + 1, .r = count_extra + 7 },
        { .t = UNION, .l = count_extra + 2, .r = count_extra + 3 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = CONCAT, .l = count_extra + 4, .r = count_extra + 5 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x30), .r = NULL },
        { .t = CONCAT, .l = count_extra + 1, .r = count_extra + 6 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x31), .r = NULL },
        { .t = UNION, .l = count_extra + 2, .r = count_extra + 8 },
        { .t = CONCAT, .l = count_extra + 9, .r = count_extra + 7 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x30), .r = NULL },
    };
    // regexp [01]*00[01]*: contains two consecutive 0s somewhere
    struct gnode ex2_11[5] = {
        { .t = CONCAT, .l = ex2_11 + 1, .r = ex2_11 + 2 },
        { .t = CONCAT, .l = ex2_11 + 2, .r = ex2_11 + 4 },
        { .t = REPEAT, .l = ex2_11 + 3, .r = NULL },
        { .t = CHAR_UNION, .l = (struct gnode *)(0x3031), .r = NULL },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x3030), .r = NULL },
    };
    // Dyck language for bracket-balanced 0, 1
    // stack overflow when diff'ing wrt 0
    struct gnode parens[8] = {
        { .t = UNION, .l = parens + 1, .r = parens + 2 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = UNION, .l = parens + 3, .r = parens + 7 },
        { .t = CONCAT, .l = parens + 4, .r = parens + 5 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x30), .r = NULL },
        { .t = CONCAT, .l = parens, .r = parens + 6 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x31), .r = NULL },
        { .t = CONCAT, .l = parens, .r = parens },
    };
    // equally many total 0s as 1s, distributed however
    struct gnode balanced[9] = {
        { .t = UNION, .l = balanced + 1, .r = balanced + 2 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = UNION, .l = balanced + 3, .r = balanced + 4 },
        { .t = CONCAT, .l = balanced + 5, .r = balanced + 6 },
        { .t = CONCAT, .l = balanced + 6, .r = balanced + 5 },
        { .t = CONCAT, .l = balanced + 7, .r = balanced },
        { .t = CONCAT, .l = balanced + 8, .r = balanced },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x30), .r = NULL },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x31), .r = NULL },
    };
    // Dyck language, better?
    struct gnode dyck[7] = {
        { .t = UNION, .l = dyck + 1, .r = dyck + 2 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = CONCAT, .l = dyck + 3, .r = dyck + 4 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x30), .r = NULL },
        { .t = CONCAT, .l = dyck, .r = dyck + 5 },
        { .t = CONCAT, .l = dyck + 6, .r = dyck },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x31), .r = NULL },
    };
    // alternative form of balanced
    struct gnode ex4_3[21] = {
        { .t = UNION, .l = ex4_3 + 1, .r = ex4_3 + 3 },
        { .t = CONCAT, .l = ex4_3 + 2, .r = ex4_3 + 13 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x61), .r = NULL },
        { .t = CONCAT, .l = ex4_3 + 4, .r = ex4_3 + 5 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x62), .r = NULL },
        { .t = UNION, .l = ex4_3 + 6, .r = ex4_3 + 10 },
        { .t = CONCAT, .l = ex4_3 + 7, .r = ex4_3 + 8 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x61), .r = NULL },
        { .t = UNION, .l = ex4_3 + 9, .r = ex4_3 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = CONCAT, .l = ex4_3 + 11, .r = ex4_3 + 12 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x62), .r = NULL },
        { .t = CONCAT, .l = ex4_3 + 5, .r = ex4_3 + 5 },
        { .t = UNION, .l = ex4_3 + 14, .r = ex4_3 + 18 },
        { .t = CONCAT, .l = ex4_3 + 15, .r = ex4_3 + 16 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x62), .r = NULL },
        { .t = UNION, .l = ex4_3 + 17, .r = ex4_3 },
        { .t = CHAR_CONCAT, .l = NULL, .r = NULL },
        { .t = CONCAT, .l = ex4_3 + 19, .r = ex4_3 + 20 },
        { .t = CHAR_CONCAT, .l = (struct gnode *)(0x61), .r = NULL },
        { .t = CONCAT, .l = ex4_3 + 13, .r = ex4_3 + 13 },
    };
    struct gnode *goal = dyck;
    gwrite(goal, stdout);
    char test[80];
    while (fgets(test, 80, stdin)) {
        test[strcspn(test, "\n")] = 0;
        printf("%d\n", matches(goal, test, 0));
    }
}
