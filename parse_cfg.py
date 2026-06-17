import enum
import struct
import sys
import lark

CFG_GRAMMAR = r"""
start: rule ("\n" rule)* "\n"?

rule: nt "=" expr

nt: /[A-Z]/

term: /[a-z0-9]/

?expr: eps
    | term+ -> char_concat
    | "[" term+ "]" -> char_union
    | nt
    | "(" expr ("+" expr)+ ")" -> union
    | expr expr+ -> concat

eps: "ε"

%ignore " "
"""

PTR_BYTES = struct.calcsize("P")

class NodeTag(enum.Enum):
    CHAR_UNION = enum.auto()
    CHAR_CONCAT = enum.auto()
    UNION = enum.auto()
    CONCAT = enum.auto()
    NON_TERMINAL = enum.auto()

def hexed(s: str) -> str:
    return f"0x{bytes(s, 'utf-8')[::-1].hex()}"

class GrammarNode:
    def __init__(
        self, t: NodeTag,
        left: "GrammarNode" | str | None, right: "GrammarNode" | None,
    ):
        self.t = t
        self.l = left
        self.r = right

    def flatten(
        self, flat: list["GrammarNode"] | None = None,
    ) -> list["GrammarNode"]:
        if flat is None:
            flat = []
        match self.t:
            case NodeTag.CHAR_UNION | NodeTag.CHAR_CONCAT:
                self.r = self.l[PTR_BYTES:]
                self.l = self.l[:PTR_BYTES]
                flat.append(self)
            case NodeTag.UNION | NodeTag.CONCAT:
                if self.l.t == NodeTag.NON_TERMINAL:
                    self.l = self.l.l
                if self.r.t == NodeTag.NON_TERMINAL:
                    self.r = self.r.l
                flat.append(self)
                if isinstance(self.l, GrammarNode):
                    self.l.flatten(flat)
                if isinstance(self.r, GrammarNode):
                    self.r.flatten(flat)
            case NodeTag.NON_TERMINAL:
                raise AssertionError
        return flat

    def __repr__(self) -> str:
        return repr((self.t, self.l, self.r))

    def struct_literal(self, name: str) -> str:
        t = self.t.name
        left = (name + ("" if self.l == 0 else f" + {self.l}")
            if isinstance(self.l, int) else ("NULL" if self.l == ""
                 else f"(struct gnode *)({hexed(self.l)})"))
        right = (name + ("" if self.r == 0 else f" + {self.r}")
            if isinstance(self.r, int) else ("NULL" if self.r == ""
                 else f"(struct gnode *)({hexed(self.r)})"))
        return f"{{ .t = {t}, .l = {left}, .r = {right} }}"

generated_nodes: list[GrammarNode] = []
nt_indices: dict[str, int] = {}

class TreeToCfg(lark.Transformer):
    def eps(self, t):
        return GrammarNode(NodeTag.CHAR_CONCAT, "", None)

    def nt(self, t):
        return GrammarNode(NodeTag.NON_TERMINAL, t[0][0], None)

    def term(self, t):
        return t[0][0]

    def char_union(self, t):
        return GrammarNode(NodeTag.CHAR_UNION, t[0], None)

    def char_concat(self, t):
        return GrammarNode(NodeTag.CHAR_CONCAT, t[0], None)

    def union(self, items):
        while len(items) > 1:
            items.append(GrammarNode(NodeTag.UNION, items.pop(-2), items.pop()))
        return items[0]

    def concat(self, items):
        while len(items) > 1:
            items.append(GrammarNode(NodeTag.CONCAT, items.pop(-2), items.pop()))
        return items[0]

    def rule(self, lr):
        nt_indices[lr[0].l] = len(generated_nodes)
        generated_nodes.extend(lr[1].flatten())

parser = lark.Lark(CFG_GRAMMAR, parser="lalr", transformer=TreeToCfg())
parser.parse(sys.stdin.read())

for gn in generated_nodes:
    match gn.t:
        case NodeTag.UNION | NodeTag.CONCAT:
            if isinstance(gn.l, str):
                gn.l = nt_indices[gn.l]
            elif isinstance(gn.l, GrammarNode):
                gn.l = generated_nodes.index(gn.l)
            else:
                raise AssertionError
            if isinstance(gn.r, str):
                gn.r = nt_indices[gn.r]
            elif isinstance(gn.r, GrammarNode):
                gn.r = generated_nodes.index(gn.r)
            else:
                raise AssertionError


grammar_var = sys.argv[1] if len(sys.argv) >= 2 else "grammar"
print(f"struct gnode {grammar_var}[{len(generated_nodes)}] = {{")
for gn in generated_nodes:
    print(f"    {gn.struct_literal(grammar_var)},")
print("};")
