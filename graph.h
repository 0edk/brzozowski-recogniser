enum nodetag {
    FAIL,
    CHAR_UNION,
    CHAR_CONCAT,
    UNION,
    CONCAT,
    REPEAT,
};

struct gnode {
    enum nodetag t;
    struct gnode *l;
    struct gnode *r;
};
