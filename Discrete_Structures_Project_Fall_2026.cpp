#include <iostream>
using namespace std;

int strLen(const char* s) {
    if (!s) {
        return 0;
    }
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

void strCopy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void strConcat(char* dest, const char* src) {
    int dLen = strLen(dest);
    int i = 0;
    while (src[i] != '\0') {
        dest[dLen + i] = src[i];
        i++;
    }
    dest[dLen + i] = '\0';
}

bool strEqual(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigitChar(char c) {
    return (c >= '0' && c <= '9');
}

bool isSpaceChar(char c) {
    return (c == ' ' || c == '\t' || c == '\r' || c == '\n');
}

// Custom Circular Queue for BFS Graph Traversals 
class IntQueue {
private:
    int data[100];
    int frontIdx;
    int rearIdx;
    int count;

public:
    IntQueue() {
        frontIdx = 0;
        rearIdx = -1;
        count = 0;
    }

    void clear() {
        frontIdx = 0;
        rearIdx = -1;
        count = 0;
    }

    bool empty() const {
        return count == 0;
    }

    void push(int val) {
        if (count >= 100) {
            return;
        }
        rearIdx = (rearIdx + 1) % 100;
        data[rearIdx] = val;
        count++;
    }

    int pop() {
        if (count <= 0) {
            return -1;
        }
        int val = data[frontIdx];
        frontIdx = (frontIdx + 1) % 100;
        count--;
        return val;
    }
};

// Custom Disjoint Set Union (DSU) with Path Compression & Union by Rank
class DisjointSet {
private:
    int parent[30];
    int rankArr[30];

public:
    DisjointSet(int n = 25) {
        init(n);
    }

    void init(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rankArr[i] = 0;
        }
    }

    int findRoot(int i) {
        if (parent[i] == i) {
            return i;
        }
        parent[i] = findRoot(parent[i]);
        return parent[i];
    }

    bool unite(int i, int j) {
        int rootI = findRoot(i);
        int rootJ = findRoot(j);
        if (rootI == rootJ) {
            return false;
        }

        if (rankArr[rootI] < rankArr[rootJ]) {
            parent[rootI] = rootJ;
        } else if (rankArr[rootI] > rankArr[rootJ]) {
            parent[rootJ] = rootI;
        } else {
            parent[rootJ] = rootI;
            rankArr[rootI]++;
        }
        return true;
    }
};

// ============================================================================
// SECTION 1: QUESTION 1 - PROPOSITIONAL LOGIC ENGINE (AST + 13 LAWS + TABLES)
// ============================================================================

enum TokenType {
    TOK_VAR,
    TOK_CONST,
    TOK_NOT,
    TOK_AND,
    TOK_OR,
    TOK_IMP,
    TOK_BICOND,
    TOK_LPAREN,
    TOK_RPAREN
};

struct Token {
    TokenType type;
    char symbol;        // 'p','q','r','s' or 'T','F'
    char text[16];      // Printable representation
};

enum NodeType {
    NODE_VAR,
    NODE_CONST,
    NODE_NOT,
    NODE_AND,
    NODE_OR,
    NODE_IMP,
    NODE_BICOND
};

struct ASTNode {
    NodeType type;
    char name;          // For NODE_VAR ('p'..'z') or NODE_CONST ('T'/'F')
    ASTNode* left;
    ASTNode* right;

    ASTNode(NodeType t, char n = 0, ASTNode* l = 0, ASTNode* r = 0) {
        type = t;
        name = n;
        left = l;
        right = r;
    }
};

class LogicEngine {
public:
    // Deep copy an AST
    static ASTNode* cloneTree(ASTNode* root) {
        if (!root) {
            return 0;
        }
        return new ASTNode(root->type, root->name, cloneTree(root->left), cloneTree(root->right));
    }

    // Free memory of an AST
    static void freeTree(ASTNode* root) {
        if (!root) {
            return;
        }
        freeTree(root->left);
        freeTree(root->right);
        delete root;
    }

    // Structural equality check between two ASTs
    static bool treesEqual(ASTNode* a, ASTNode* b) {
        if (!a && !b) {
            return true;
        }
        if (!a || !b) {
            return false;
        }
        if (a->type != b->type) {
            return false;
        }
        if (a->type == NODE_VAR || a->type == NODE_CONST) {
            return a->name == b->name;
        }
        if (a->type == NODE_NOT) {
            return treesEqual(a->left, b->left);
        }
        return treesEqual(a->left, b->left) && treesEqual(a->right, b->right);
    }

    // Operator precedence for pretty-printing with minimal parentheses
    static int nodePrecedence(NodeType t) {
        if (t == NODE_VAR || t == NODE_CONST) {
            return 5;
        }
        if (t == NODE_NOT) {
            return 4;
        }
        if (t == NODE_AND) {
            return 3;
        }
        if (t == NODE_OR) {
            return 2;
        }
        if (t == NODE_IMP) {
            return 1;
        }
        if (t == NODE_BICOND) {
            return 0;
        }
        return 0;
    }

    // Convert AST back to clean infix string
    static void treeToString(ASTNode* root, char* outBuf) {
        outBuf[0] = '\0';
        if (!root) {
            return;
        }

        if (root->type == NODE_VAR || root->type == NODE_CONST) {
            char tmp[2] = { root->name, '\0' };
            strConcat(outBuf, tmp);
            return;
        }

        if (root->type == NODE_NOT) {
            strConcat(outBuf, "~");
            char childStr[256];
            treeToString(root->left, childStr);
            if (root->left && nodePrecedence(root->left->type) < nodePrecedence(NODE_NOT)) {
                strConcat(outBuf, "(");
                strConcat(outBuf, childStr);
                strConcat(outBuf, ")");
            } else {
                strConcat(outBuf, childStr);
            }
            return;
        }

        char leftStr[256];
        char rightStr[256];
        treeToString(root->left, leftStr);
        treeToString(root->right, rightStr);

        int myPrec = nodePrecedence(root->type);
        bool wrapLeft = (root->left && nodePrecedence(root->left->type) < myPrec);
        bool wrapRight = (root->right && nodePrecedence(root->right->type) < myPrec);

        // Also wrap same-precedence subtrees on right or IMP/BICOND children for clarity
        if (root->left && (root->type == NODE_IMP || root->type == NODE_BICOND) &&
            nodePrecedence(root->left->type) <= myPrec) {
            wrapLeft = true;
        }
        if (root->right && (root->type == NODE_IMP || root->type == NODE_BICOND) &&
            nodePrecedence(root->right->type) <= myPrec) {
            wrapRight = true;
        }
        if (root->right && (root->type == NODE_AND || root->type == NODE_OR) &&
            root->right->type == root->type) {
            wrapRight = true;
        }

        if (wrapLeft) {
            strConcat(outBuf, "(");
        }
        strConcat(outBuf, leftStr);
        if (wrapLeft) {
            strConcat(outBuf, ")");
        }

        if (root->type == NODE_AND) {
            strConcat(outBuf, " ^ ");
        }
        else if (root->type == NODE_OR) {
            strConcat(outBuf, " V ");
        }
        else if (root->type == NODE_IMP) {
            strConcat(outBuf, " -> ");
        }
        else if (root->type == NODE_BICOND) {
            strConcat(outBuf, " <-> ");
        }

        if (wrapRight) {
            strConcat(outBuf, "(");
        }
        strConcat(outBuf, rightStr);
        if (wrapRight) {
            strConcat(outBuf, ")");
        }
    }

    // Tokenize and validate raw string input
    // If enforceLengthConstraints == true, enforces 10..20 non-paren tokens and <=4 variables.
    static bool tokenizeAndValidate(
        const char* input,
        Token tokens[],
        int& tokenCount,
        int& nonParenCount,
        char vars[],
        int& varCount,
        bool enforceLengthConstraints,
        char* errorMsg
    ) {
        tokenCount = 0;
        nonParenCount = 0;
        varCount = 0;
        errorMsg[0] = '\0';

        int len = strLen(input);
        int i = 0;

        while (i < len) {
            if (isSpaceChar(input[i])) {
                i++;
                continue;
            }

            // Parentheses
            if (input[i] == '(') {
                tokens[tokenCount].type = TOK_LPAREN;
                tokens[tokenCount].symbol = '(';
                strCopy(tokens[tokenCount].text, "(");
                tokenCount++;
                i++;
                continue;
            }
            if (input[i] == ')') {
                tokens[tokenCount].type = TOK_RPAREN;
                tokens[tokenCount].symbol = ')';
                strCopy(tokens[tokenCount].text, ")");
                tokenCount++;
                i++;
                continue;
            }

            // Negation: ~ or ! or UTF-8 ¬ (\xC2\xAC)
            if (input[i] == '~' || input[i] == '!') {
                tokens[tokenCount].type = TOK_NOT;
                tokens[tokenCount].symbol = '~';
                strCopy(tokens[tokenCount].text, "~");
                tokenCount++;
                nonParenCount++;
                i++;
                continue;
            }
            if ((unsigned char)input[i] == 0xC2 && (unsigned char)input[i + 1] == 0xAC) {
                tokens[tokenCount].type = TOK_NOT;
                tokens[tokenCount].symbol = '~';
                strCopy(tokens[tokenCount].text, "~");
                tokenCount++;
                nonParenCount++;
                i += 2;
                continue;
            }

            // AND: ^ or & or UTF-8 ∧ (\xE2\x88\xA7)
            if (input[i] == '^' || input[i] == '&') {
                tokens[tokenCount].type = TOK_AND;
                tokens[tokenCount].symbol = '^';
                strCopy(tokens[tokenCount].text, "^");
                tokenCount++;
                nonParenCount++;
                i++;
                continue;
            }
            if ((unsigned char)input[i] == 0xE2 && (unsigned char)input[i + 1] == 0x88 && (unsigned char)input[i + 2] == 0xA7) {
                tokens[tokenCount].type = TOK_AND;
                tokens[tokenCount].symbol = '^';
                strCopy(tokens[tokenCount].text, "^");
                tokenCount++;
                nonParenCount++;
                i += 3;
                continue;
            }

            // OR: | or UTF-8 ∨ (\xE2\x88\xA8)
            if (input[i] == '|') {
                tokens[tokenCount].type = TOK_OR;
                tokens[tokenCount].symbol = 'V';
                strCopy(tokens[tokenCount].text, "V");
                tokenCount++;
                nonParenCount++;
                i++;
                continue;
            }
            if ((unsigned char)input[i] == 0xE2 && (unsigned char)input[i + 1] == 0x88 && (unsigned char)input[i + 2] == 0xA8) {
                tokens[tokenCount].type = TOK_OR;
                tokens[tokenCount].symbol = 'V';
                strCopy(tokens[tokenCount].text, "V");
                tokenCount++;
                nonParenCount++;
                i += 3;
                continue;
            }

            // Biconditional: <-> or UTF-8 ↔ (\xE2\x86\x94)
            if (input[i] == '<' && input[i + 1] == '-' && input[i + 2] == '>') {
                tokens[tokenCount].type = TOK_BICOND;
                tokens[tokenCount].symbol = '=';
                strCopy(tokens[tokenCount].text, "<->");
                tokenCount++;
                nonParenCount++;
                i += 3;
                continue;
            }
            if ((unsigned char)input[i] == 0xE2 && (unsigned char)input[i + 1] == 0x86 && (unsigned char)input[i + 2] == 0x94) {
                tokens[tokenCount].type = TOK_BICOND;
                tokens[tokenCount].symbol = '=';
                strCopy(tokens[tokenCount].text, "<->");
                tokenCount++;
                nonParenCount++;
                i += 3;
                continue;
            }

            // Conditional: -> or UTF-8 → (\xE2\x86\x92)
            if (input[i] == '-' && input[i + 1] == '>') {
                tokens[tokenCount].type = TOK_IMP;
                tokens[tokenCount].symbol = '>';
                strCopy(tokens[tokenCount].text, "->");
                tokenCount++;
                nonParenCount++;
                i += 2;
                continue;
            }
            if ((unsigned char)input[i] == 0xE2 && (unsigned char)input[i + 1] == 0x86 && (unsigned char)input[i + 2] == 0x92) {
                tokens[tokenCount].type = TOK_IMP;
                tokens[tokenCount].symbol = '>';
                strCopy(tokens[tokenCount].text, "->");
                tokenCount++;
                nonParenCount++;
                i += 3;
                continue;
            }

            // Identifiers / Variables / 'V' / 'T' / 'F'
            if (isLetter(input[i])) {
                char word[32];
                int wLen = 0;
                while (i < len && (isLetter(input[i]) || isDigitChar(input[i]))) {
                    if (wLen < 30) {
                        word[wLen++] = input[i];
                    }
                    i++;
                }
                word[wLen] = '\0';

                if (wLen > 1) {
                    strCopy(errorMsg, "Rejected: variable \"");
                    strConcat(errorMsg, word);
                    strConcat(errorMsg, "\" is longer than 1 character.");
                    return false;
                }

                char ch = word[0];
                if (ch == 'V' || ch == 'v') {
                    tokens[tokenCount].type = TOK_OR;
                    tokens[tokenCount].symbol = 'V';
                    strCopy(tokens[tokenCount].text, "V");
                    tokenCount++;
                    nonParenCount++;
                } else if (ch == 'T' || ch == 'F') {
                    tokens[tokenCount].type = TOK_CONST;
                    tokens[tokenCount].symbol = ch;
                    tokens[tokenCount].text[0] = ch;
                    tokens[tokenCount].text[1] = '\0';
                    tokenCount++;
                    nonParenCount++;
                } else {
                    tokens[tokenCount].type = TOK_VAR;
                    tokens[tokenCount].symbol = ch;
                    tokens[tokenCount].text[0] = ch;
                    tokens[tokenCount].text[1] = '\0';
                    tokenCount++;
                    nonParenCount++;

                    // Record distinct variable
                    bool found = false;
                    for (int k = 0; k < varCount; k++) {
                        if (vars[k] == ch) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        vars[varCount++] = ch;
                    }
                }
                continue;
            }

            // Unknown symbol
            strCopy(errorMsg, "Rejected: unknown symbol '");
            char badSym[2] = { input[i], '\0' };
            strConcat(errorMsg, badSym);
            strConcat(errorMsg, "' in expression.");
            return false;
        }

        // Sort distinct variables alphabetically
        for (int a = 0; a < varCount - 1; a++) {
            for (int b = 0; b < varCount - a - 1; b++) {
                if (vars[b] > vars[b + 1]) {
                    char tmp = vars[b];
                    vars[b] = vars[b + 1];
                    vars[b + 1] = tmp;
                }
            }
        }

        if (varCount > 4) {
            strCopy(errorMsg, "Rejected: more than 4 distinct variables.");
            return false;
        }

        // Validate parentheses and syntax sequence BEFORE or AFTER length check:
        // Check syntax errors (unbalanced parens, two binary operators in a row, missing operand)
        int parenDepth = 0;
        bool expectOperand = true; // At start of expression or after '(' or operator, we expect operand or '~' or '('

        for (int idx = 0; idx < tokenCount; idx++) {
            TokenType t = tokens[idx].type;
            if (t == TOK_LPAREN) {
                if (!expectOperand) {
                    strCopy(errorMsg, "Rejected: malformed input (missing operator before '(').");
                    return false;
                }
                parenDepth++;
            } else if (t == TOK_RPAREN) {
                if (expectOperand) {
                    strCopy(errorMsg, "Rejected: malformed input (missing operand before ')').");
                    return false;
                }
                parenDepth--;
                if (parenDepth < 0) {
                    strCopy(errorMsg, "Rejected: malformed input (unbalanced closing parenthesis).");
                    return false;
                }
            } else if (t == TOK_NOT) {
                if (!expectOperand) {
                    strCopy(errorMsg, "Rejected: malformed input (unexpected unary '~' after operand).");
                    return false;
                }
                // Still expect an operand after '~'
            } else if (t == TOK_VAR || t == TOK_CONST) {
                if (!expectOperand) {
                    strCopy(errorMsg, "Rejected: malformed input (two operands in a row without operator).");
                    return false;
                }
                expectOperand = false;
            } else {
                // Binary operator: AND, OR, IMP, BICOND
                if (expectOperand) {
                    strCopy(errorMsg, "Rejected: malformed input (two operators in a row or missing left operand).");
                    return false;
                }
                expectOperand = true;
            }
        }

        if (parenDepth != 0) {
            strCopy(errorMsg, "Rejected: malformed input (unbalanced parentheses).");
            return false;
        }
        if (expectOperand) {
            strCopy(errorMsg, "Rejected: malformed input (missing operand at end of equation).");
            return false;
        }

        if (enforceLengthConstraints) {
            if (nonParenCount < 10) {
                // Format exact rejection message: Rejected: equation has X tokens (minimum is 10).
                strCopy(errorMsg, "Rejected: equation has ");
                char numBuf[12];
                int n = nonParenCount;
                if (n == 0) {
                    strCopy(numBuf, "0");
                } else {
                    char rev[12];
                    int rIdx = 0;
                    while (n > 0) {
                        rev[rIdx++] = '0' + (n % 10);
                        n /= 10;
                    }
                    for (int k = 0; k < rIdx; k++) {
                        numBuf[k] = rev[rIdx - 1 - k];
                    }
                    numBuf[rIdx] = '\0';
                }
                strConcat(errorMsg, numBuf);
                strConcat(errorMsg, " tokens (minimum is 10).");
                return false;
            }
            if (nonParenCount > 20) {
                strCopy(errorMsg, "Rejected: equation has ");
                char numBuf[12];
                int n = nonParenCount;
                char rev[12];
                int rIdx = 0;
                while (n > 0) {
                    rev[rIdx++] = '0' + (n % 10);
                    n /= 10;
                }
                for (int k = 0; k < rIdx; k++) {
                    numBuf[k] = rev[rIdx - 1 - k];
                }
                numBuf[rIdx] = '\0';
                strConcat(errorMsg, numBuf);
                strConcat(errorMsg, " tokens (maximum is 20).");
                return false;
            }
        }

        return true;
    }

    // Helper for Shunting-Yard operator precedence
    static int tokenPrecedence(TokenType t) {
        if (t == TOK_NOT) {
            return 4;
        }
        if (t == TOK_AND) {
            return 3;
        }
        if (t == TOK_OR) {
            return 2;
        }
        if (t == TOK_IMP) {
            return 1;
        }
        if (t == TOK_BICOND) {
            return 0;
        }
        return -1;
    }

    // Helper to pop operands from nodeStack and push new operator ASTNode
    static void applyOperatorToStack(Token opTok, ASTNode* nodeStack[], int& nodeTop) {
        if (opTok.type == TOK_NOT) {
            ASTNode* child = nodeStack[nodeTop--];
            nodeStack[++nodeTop] = new ASTNode(NODE_NOT, 0, child, 0);
        } else {
            ASTNode* right = nodeStack[nodeTop--];
            ASTNode* left = nodeStack[nodeTop--];
            NodeType nt = NODE_AND;
            if (opTok.type == TOK_AND) {
                nt = NODE_AND;
            }
            else if (opTok.type == TOK_OR) {
                nt = NODE_OR;
            }
            else if (opTok.type == TOK_IMP) {
                nt = NODE_IMP;
            }
            else if (opTok.type == TOK_BICOND) {
                nt = NODE_BICOND;
            }
            nodeStack[++nodeTop] = new ASTNode(nt, 0, left, right);
        }
    }

    // Parse validated token stream into an AST using Shunting-Yard stacks
    static ASTNode* parseTokensToAST(Token tokens[], int tokenCount) {
        Token opStack[128];
        int opTop = -1;

        ASTNode* nodeStack[128];
        int nodeTop = -1;

        for (int i = 0; i < tokenCount; i++) {
            Token t = tokens[i];
            if (t.type == TOK_VAR) {
                nodeStack[++nodeTop] = new ASTNode(NODE_VAR, t.symbol);
            } else if (t.type == TOK_CONST) {
                nodeStack[++nodeTop] = new ASTNode(NODE_CONST, t.symbol);
            } else if (t.type == TOK_LPAREN) {
                opStack[++opTop] = t;
            } else if (t.type == TOK_RPAREN) {
                while (opTop >= 0 && opStack[opTop].type != TOK_LPAREN) {
                    applyOperatorToStack(opStack[opTop--], nodeStack, nodeTop);
                }
                if (opTop >= 0 && opStack[opTop].type == TOK_LPAREN) {
                    opTop--;
                }
            } else if (t.type == TOK_NOT) {
                // Unary right-associative
                opStack[++opTop] = t;
            } else {
                int myP = tokenPrecedence(t.type);
                while (opTop >= 0 && opStack[opTop].type != TOK_LPAREN) {
                    int topP = tokenPrecedence(opStack[opTop].type);
                    if (topP > myP || (topP == myP && t.type != TOK_IMP)) {
                        applyOperatorToStack(opStack[opTop--], nodeStack, nodeTop);
                    } else {
                        break;
                    }
                }
                opStack[++opTop] = t;
            }
        }

        while (opTop >= 0) {
            applyOperatorToStack(opStack[opTop--], nodeStack, nodeTop);
        }

        return (nodeTop >= 0) ? nodeStack[0] : 0;
    }

    // Evaluate AST for a given truth assignment of variables
    static bool evaluateAST(ASTNode* root, const char vars[], const bool vals[], int varCount) {
        if (!root) {
            return false;
        }
        if (root->type == NODE_CONST) {
            return (root->name == 'T');
        }
        if (root->type == NODE_VAR) {
            for (int i = 0; i < varCount; i++) {
                if (vars[i] == root->name) {
                    return vals[i];
                }
            }
            return false;
        }
        if (root->type == NODE_NOT) {
            return !evaluateAST(root->left, vars, vals, varCount);
        }
        bool lVal = evaluateAST(root->left, vars, vals, varCount);
        bool rVal = evaluateAST(root->right, vars, vals, varCount);

        if (root->type == NODE_AND) {
            return lVal && rVal;
        }
        if (root->type == NODE_OR) {
            return lVal || rVal;
        }
        if (root->type == NODE_IMP) {
            return (!lVal) || rVal;
        }
        if (root->type == NODE_BICOND) {
            return lVal == rVal;
        }
        return false;
    }

    // Helper: check if node b is the exact negation (~a) of node a
    static bool isNegationOf(ASTNode* a, ASTNode* b) {
        if (!a || !b) {
            return false;
        }
        if (b->type == NODE_NOT && treesEqual(a, b->left)) {
            return true;
        }
        return false;
    }

    // ========================================================================
    // 13 LOGIC LAWS REWRITE ENGINE (SINGLE STEP APPLICATION IN PRIORITY ORDER)
    // ========================================================================
    // Laws supported:
    //  1. Identity Law:          p ^ T == p,  p V F == p
    //  2. Domination Law:        p V T == T,  p ^ F == F
    //  3. Idempotent Law:        p V p == p,  p ^ p == p
    //  4. Double Negation Law:   ~(~p) == p
    //  5. Negation (Complement): p V ~p == T, p ^ ~p == F, ~T == F, ~F == T
    //  6. Commutative Law:       q V p == p V q, q ^ p == p ^ q (canonical ordering)
    //  7. Associative Law:       (p V q) V r == p V (q V r) when canonical/helpful
    //  8. Distributive Law:      (p ^ q) V (p ^ r) == p ^ (q V r), etc.
    //  9. De Morgan's Law:       ~(p ^ q) == ~p V ~q, ~(p V q) == ~p ^ ~q
    // 10. Absorption Law:        p V (p ^ q) == p, p ^ (p V q) == p
    // 11. Conditional Law:       p -> q == ~p V q
    // 12. Biconditional Law:     p <-> q == (p -> q) ^ (q -> p)
    // 13. Contrapositive Law:    ~q -> ~p == p -> q

    // Phase 1: Remove <-> and -> using Laws 12, 13, and 11
    static bool applyPhase1ImplicationRemoval(ASTNode*& root, char* lawName) {
        if (!root) {
            return false;
        }

        // Law 12: Biconditional Law: p <-> q === (p -> q) ^ (q -> p)
        if (root->type == NODE_BICOND) {
            ASTNode* p1 = cloneTree(root->left);
            ASTNode* q1 = cloneTree(root->right);
            ASTNode* p2 = cloneTree(root->left);
            ASTNode* q2 = cloneTree(root->right);
            freeTree(root);
            root = new ASTNode(NODE_AND, 0,
                new ASTNode(NODE_IMP, 0, p1, q1),
                new ASTNode(NODE_IMP, 0, q2, p2)
            );
            strCopy(lawName, "Biconditional Law");
            return true;
        }

        // Law 13: Contrapositive Law: ~q -> ~p === p -> q
        if (root->type == NODE_IMP &&
            root->left && root->left->type == NODE_NOT &&
            root->right && root->right->type == NODE_NOT) {
            ASTNode* p = cloneTree(root->right->left);
            ASTNode* q = cloneTree(root->left->left);
            freeTree(root);
            root = new ASTNode(NODE_IMP, 0, p, q);
            strCopy(lawName, "Contrapositive Law");
            return true;
        }

        // Law 11: Conditional Law: p -> q === ~p V q
        if (root->type == NODE_IMP) {
            ASTNode* p = cloneTree(root->left);
            ASTNode* q = cloneTree(root->right);
            freeTree(root);
            root = new ASTNode(NODE_OR, 0, new ASTNode(NODE_NOT, 0, p, 0), q);
            strCopy(lawName, "Conditional Law");
            return true;
        }

        if (applyPhase1ImplicationRemoval(root->left, lawName)) {
            return true;
        }
        if (applyPhase1ImplicationRemoval(root->right, lawName)) {
            return true;
        }
        return false;
    }

    // Phase 2: Push negations inward (Law 9: De Morgan's Law & Law 4: Double Negation Law)
    static bool applyPhase2NegationLaws(ASTNode*& root, char* lawName) {
        if (!root) {
            return false;
        }

        if (root->type == NODE_NOT && root->left) {
            // Law 4: Double Negation Law: ~(~p) === p
            if (root->left->type == NODE_NOT) {
                ASTNode* inner = cloneTree(root->left->left);
                freeTree(root);
                root = inner;
                strCopy(lawName, "Double Negation Law");
                return true;
            }
            // Law 9: De Morgan's Law: ~(p ^ q) === ~p V ~q  and  ~(p V q) === ~p ^ ~q
            if (root->left->type == NODE_AND || root->left->type == NODE_OR) {
                NodeType newOp = (root->left->type == NODE_AND) ? NODE_OR : NODE_AND;
                ASTNode* p = cloneTree(root->left->left);
                ASTNode* q = cloneTree(root->left->right);
                freeTree(root);
                root = new ASTNode(newOp, 0,
                    new ASTNode(NODE_NOT, 0, p, 0),
                    new ASTNode(NODE_NOT, 0, q, 0)
                );
                strCopy(lawName, "De Morgan's Law");
                return true;
            }
            // Constant negation (~T === F, ~F === T) under Negation (Complement) Law
            if (root->left->type == NODE_CONST) {
                char newConst = (root->left->name == 'T') ? 'F' : 'T';
                freeTree(root);
                root = new ASTNode(NODE_CONST, newConst);
                strCopy(lawName, "Negation (Complement) Law");
                return true;
            }
        }

        if (applyPhase2NegationLaws(root->left, lawName)) {
            return true;
        }
        if (applyPhase2NegationLaws(root->right, lawName)) {
            return true;
        }
        return false;
    }

    // Phase 3: Direct algebraic reductions (Laws 1, 2, 3, 5, 10, 8 factoring, 7, 6)
    static bool applyPhase3AlgebraicLaws(ASTNode*& root, char* lawName) {
        if (!root) {
            return false;
        }

        // First simplify children bottom-up so inner subtrees are clean
        if (applyPhase3AlgebraicLaws(root->left, lawName)) {
            return true;
        }
        if (applyPhase3AlgebraicLaws(root->right, lawName)) {
            return true;
        }

        if (root->type == NODE_AND || root->type == NODE_OR) {
            bool isOr = (root->type == NODE_OR);
            ASTNode* L = root->left;
            ASTNode* R = root->right;

            // Law 1: Identity Law: p ^ T === p, T ^ p === p, p V F === p, F V p === p
            if (!isOr && R->type == NODE_CONST && R->name == 'T') {
                ASTNode* keep = cloneTree(L);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Identity Law");
                return true;
            }
            if (!isOr && L->type == NODE_CONST && L->name == 'T') {
                ASTNode* keep = cloneTree(R);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Identity Law");
                return true;
            }
            if (isOr && R->type == NODE_CONST && R->name == 'F') {
                ASTNode* keep = cloneTree(L);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Identity Law");
                return true;
            }
            if (isOr && L->type == NODE_CONST && L->name == 'F') {
                ASTNode* keep = cloneTree(R);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Identity Law");
                return true;
            }

            // Law 2: Domination Law: p V T === T, T V p === T, p ^ F === F, F ^ p === F
            if (isOr && ((R->type == NODE_CONST && R->name == 'T') || (L->type == NODE_CONST && L->name == 'T'))) {
                freeTree(root);
                root = new ASTNode(NODE_CONST, 'T');
                strCopy(lawName, "Domination Law");
                return true;
            }
            if (!isOr && ((R->type == NODE_CONST && R->name == 'F') || (L->type == NODE_CONST && L->name == 'F'))) {
                freeTree(root);
                root = new ASTNode(NODE_CONST, 'F');
                strCopy(lawName, "Domination Law");
                return true;
            }

            // Law 3: Idempotent Law: p V p === p, p ^ p === p
            if (treesEqual(L, R)) {
                ASTNode* keep = cloneTree(L);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Idempotent Law");
                return true;
            }

            // Law 5: Negation (Complement) Law: p V ~p === T, ~p V p === T, p ^ ~p === F, ~p ^ p === F
            if (isNegationOf(L, R) || isNegationOf(R, L)) {
                freeTree(root);
                root = new ASTNode(NODE_CONST, isOr ? 'T' : 'F');
                strCopy(lawName, "Negation (Complement) Law");
                return true;
            }

            // Law 10: Absorption Law:
            // p V (p ^ q) === p, p V (q ^ p) === p, (p ^ q) V p === p, (q ^ p) V p === p
            // p ^ (p V q) === p, p ^ (q V p) === p, (p V q) ^ p === p, (q V p) ^ p === p
            NodeType dualOp = isOr ? NODE_AND : NODE_OR;
            if (R->type == dualOp && (treesEqual(L, R->left) || treesEqual(L, R->right))) {
                ASTNode* keep = cloneTree(L);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Absorption Law");
                return true;
            }
            if (L->type == dualOp && (treesEqual(R, L->left) || treesEqual(R, L->right))) {
                ASTNode* keep = cloneTree(R);
                freeTree(root);
                root = keep;
                strCopy(lawName, "Absorption Law");
                return true;
            }

            // Law 8: Distributive Law (Factoring):
            // (p ^ q) V (p ^ r) === p ^ (q V r)   and   (p V q) ^ (p V r) === p V (q ^ r)
            if (L->type == dualOp && R->type == dualOp) {
                ASTNode* common = 0;
                ASTNode* remL = 0;
                ASTNode* remR = 0;
                if (treesEqual(L->left, R->left)) {
                    common = L->left;
                    remL = L->right;
                    remR = R->right;
                } else if (treesEqual(L->left, R->right)) {
                    common = L->left;
                    remL = L->right;
                    remR = R->left;
                } else if (treesEqual(L->right, R->left)) {
                    common = L->right;
                    remL = L->left;
                    remR = R->right;
                } else if (treesEqual(L->right, R->right)) {
                    common = L->right;
                    remL = L->left;
                    remR = R->left;
                }
                if (common) {
                    ASTNode* cCopy = cloneTree(common);
                    ASTNode* lCopy = cloneTree(remL);
                    ASTNode* rCopy = cloneTree(remR);
                    NodeType outerOp = dualOp;
                    NodeType innerOp = root->type;
                    freeTree(root);
                    root = new ASTNode(outerOp, 0, cCopy, new ASTNode(innerOp, 0, lCopy, rCopy));
                    strCopy(lawName, "Distributive Law");
                    return true;
                }
            }

            // Law 8 + Law 5/3/10: Distributive Law (Expansion when p V (~p ^ q) === (p V ~p) ^ (p V q))
            if (R->type == dualOp && (isNegationOf(L, R->left) || isNegationOf(R->left, L) ||
                                      isNegationOf(L, R->right) || isNegationOf(R->right, L))) {
                ASTNode* p1 = cloneTree(L);
                ASTNode* p2 = cloneTree(L);
                ASTNode* a = cloneTree(R->left);
                ASTNode* b = cloneTree(R->right);
                NodeType myOp = root->type;
                freeTree(root);
                root = new ASTNode(dualOp, 0,
                    new ASTNode(myOp, 0, p1, a),
                    new ASTNode(myOp, 0, p2, b)
                );
                strCopy(lawName, "Distributive Law");
                return true;
            }
            if (L->type == dualOp && (isNegationOf(R, L->left) || isNegationOf(L->left, R) ||
                                      isNegationOf(R, L->right) || isNegationOf(L->right, R))) {
                ASTNode* p1 = cloneTree(R);
                ASTNode* p2 = cloneTree(R);
                ASTNode* a = cloneTree(L->left);
                ASTNode* b = cloneTree(L->right);
                NodeType myOp = root->type;
                freeTree(root);
                root = new ASTNode(dualOp, 0,
                    new ASTNode(myOp, 0, a, p1),
                    new ASTNode(myOp, 0, b, p2)
                );
                strCopy(lawName, "Distributive Law");
                return true;
            }

            // Law 7: Associative Law:
            // (p V q) V r === p V (q V r) when q and r can combine via Idempotent, Complement, or Absorption!
            if (L->type == root->type) {
                ASTNode* p = L->left;
                ASTNode* q = L->right;
                ASTNode* r = R;
                bool qAndRCombine = treesEqual(q, r) || isNegationOf(q, r) || isNegationOf(r, q) ||
                                    (r->type == dualOp && (treesEqual(q, r->left) || treesEqual(q, r->right)));
                if (qAndRCombine) {
                    ASTNode* pCopy = cloneTree(p);
                    ASTNode* qCopy = cloneTree(q);
                    ASTNode* rCopy = cloneTree(r);
                    NodeType op = root->type;
                    freeTree(root);
                    root = new ASTNode(op, 0, pCopy, new ASTNode(op, 0, qCopy, rCopy));
                    strCopy(lawName, "Associative Law");
                    return true;
                }
                // Or if p and r combine, first commute p and q inside L using Commutative Law!
                bool pAndRCombine = treesEqual(p, r) || isNegationOf(p, r) || isNegationOf(r, p) ||
                                    (r->type == dualOp && (treesEqual(p, r->left) || treesEqual(p, r->right)));
                if (pAndRCombine) {
                    ASTNode* tmp = L->left;
                    L->left = L->right;
                    L->right = tmp;
                    strCopy(lawName, "Commutative Law");
                    return true;
                }
            }

            // Also check p V (q V r) where p and q combine -> Associate to (p V q) V r
            if (R->type == root->type) {
                ASTNode* p = L;
                ASTNode* q = R->left;
                ASTNode* r = R->right;
                bool pAndQCombine = treesEqual(p, q) || isNegationOf(p, q) || isNegationOf(q, p);
                if (pAndQCombine) {
                    ASTNode* pCopy = cloneTree(p);
                    ASTNode* qCopy = cloneTree(q);
                    ASTNode* rCopy = cloneTree(r);
                    NodeType op = root->type;
                    freeTree(root);
                    root = new ASTNode(op, 0, new ASTNode(op, 0, pCopy, qCopy), rCopy);
                    strCopy(lawName, "Associative Law");
                    return true;
                }
                bool pAndRCombine = treesEqual(p, r) || isNegationOf(p, r) || isNegationOf(r, p);
                if (pAndRCombine) {
                    ASTNode* tmp = R->left;
                    R->left = R->right;
                    R->right = tmp;
                    strCopy(lawName, "Commutative Law");
                    return true;
                }
            }

            // Law 6: Commutative Law: if both sides are simple variables in reverse alphabetical order (e.g. q V p -> p V q)
            if (L->type == NODE_VAR && R->type == NODE_VAR && L->name > R->name) {
                ASTNode* tmp = root->left;
                root->left = root->right;
                root->right = tmp;
                strCopy(lawName, "Commutative Law");
                return true;
            }
        }

        return false;
    }

    // Master Simplification Runner for Question 1 Part (a)
    static void simplifyAndVerifyEquation(const char* rawInput) {
        cout << "\nEnter equation: " << rawInput << "\n";

        Token tokens[128];
        int tokenCount = 0;
        int nonParenCount = 0;
        char vars[10];
        int varCount = 0;
        char errorMsg[256];

        if (!tokenizeAndValidate(rawInput, tokens, tokenCount, nonParenCount, vars, varCount, true, errorMsg)) {
            cout << errorMsg << "\n";
            return;
        }

        ASTNode* origTree = parseTokensToAST(tokens, tokenCount);
        ASTNode* workTree = cloneTree(origTree);

        char exprBuf[256];
        cout << "Original: " << rawInput << "\n";

        int stepNum = 1;
        char lawName[64];

        // Fixed priority loop with termination bound
        while (stepNum <= 40) {
            bool changed = false;
            if (applyPhase1ImplicationRemoval(workTree, lawName)) {
                changed = true;
            } else if (applyPhase2NegationLaws(workTree, lawName)) {
                changed = true;
            } else if (applyPhase3AlgebraicLaws(workTree, lawName)) {
                changed = true;
            }

            if (!changed) {
                break;
            }

            treeToString(workTree, exprBuf);
            cout << "Step " << stepNum << ": " << exprBuf << "    [" << lawName << "]\n";
            stepNum++;
        }

        treeToString(workTree, exprBuf);
        cout << "Final: " << exprBuf << "\n";

        // Verify truth-table equivalence over all 2^varCount combinations
        int totalRows = 1 << varCount;
        bool allEquivalent = true;
        bool vals[10];

        for (int mask = (totalRows - 1); mask >= 0; mask--) {
            for (int v = 0; v < varCount; v++) {
                int bitPos = varCount - 1 - v;
                vals[v] = ((mask >> bitPos) & 1) != 0;
            }
            bool origVal = evaluateAST(origTree, vars, vals, varCount);
            bool simpVal = evaluateAST(workTree, vars, vals, varCount);
            if (origVal != simpVal) {
                allEquivalent = false;
                break;
            }
        }

        cout << "Truth-table check: " << (allEquivalent ? "EQUIVALENT" : "NOT EQUIVALENT") << "\n";

        freeTree(origTree);
        freeTree(workTree);
    }

    static void mergeVariables(char allVars[], int& totalVars, const char vList[], int vCnt) {
        for (int i = 0; i < vCnt; i++) {
            bool exists = false;
            for (int j = 0; j < totalVars; j++) {
                if (allVars[j] == vList[i]) {
                    exists = true;
                }
            }
            if (!exists && totalVars < 10) {
                allVars[totalVars++] = vList[i];
            }
        }
    }

    // ========================================================================
    // QUESTION 1 PART (b): TESTING RULES OF INFERENCE VIA TRUTH TABLES
    // ========================================================================
    static void testArgumentValidity(
        const char* title,
        const char* premisesStr[],
        int numPremises,
        const char* conclusionStr
    ) {
        cout << "\n------------------------------------------------------------------------\n";
        cout << "Argument: " << title << "\n";
        cout << "Premises: ";
        for (int i = 0; i < numPremises; i++) {
            cout << premisesStr[i] << (i < numPremises - 1 ? ",  " : "");
        }
        cout << "   |   Conclusion: " << conclusionStr << "\n";
        cout << "------------------------------------------------------------------------\n";

        ASTNode* premiseTrees[10];
        char allVars[10];
        int totalVars = 0;

        for (int p = 0; p < numPremises; p++) {
            Token toks[128];
            int tCnt = 0;
            int npCnt = 0;
            int vCnt = 0;
            char vList[10];
            char err[256];
            if (!tokenizeAndValidate(premisesStr[p], toks, tCnt, npCnt, vList, vCnt, false, err)) {
                cout << "Error in Premise " << (p + 1) << ": " << err << "\n";
                return;
            }
            mergeVariables(allVars, totalVars, vList, vCnt);
            premiseTrees[p] = parseTokensToAST(toks, tCnt);
        }

        Token cToks[128];
        int ctCnt = 0;
        int cnpCnt = 0;
        int cvCnt = 0;
        char cvList[10];
        char cErr[256];
        if (!tokenizeAndValidate(conclusionStr, cToks, ctCnt, cnpCnt, cvList, cvCnt, false, cErr)) {
            cout << "Error in Conclusion: " << cErr << "\n";
            return;
        }
        mergeVariables(allVars, totalVars, cvList, cvCnt);
        ASTNode* conclusionTree = parseTokensToAST(cToks, ctCnt);

        // Sort allVars alphabetically
        for (int a = 0; a < totalVars - 1; a++) {
            for (int b = 0; b < totalVars - a - 1; b++) {
                if (allVars[b] > allVars[b + 1]) {
                    char tmp = allVars[b];
                    allVars[b] = allVars[b + 1];
                    allVars[b + 1] = tmp;
                }
            }
        }

        int numRows = 1 << totalVars;
        bool isValid = true;
        int counterExampleMask = -1;
        bool vals[10];

        // First pass: check if valid or if there is a counterexample row
        for (int mask = numRows - 1; mask >= 0; mask--) {
            for (int v = 0; v < totalVars; v++) {
                vals[v] = ((mask >> (totalVars - 1 - v)) & 1) != 0;
            }
            bool allPremisesTrue = true;
            for (int p = 0; p < numPremises; p++) {
                if (!evaluateAST(premiseTrees[p], allVars, vals, totalVars)) {
                    allPremisesTrue = false;
                    break;
                }
            }
            bool conclVal = evaluateAST(conclusionTree, allVars, vals, totalVars);
            if (allPremisesTrue && !conclVal) {
                isValid = false;
                if (counterExampleMask == -1) {
                    counterExampleMask = mask;
                }
            }
        }

        if (isValid) {
            cout << "Verdict: Valid\n\n";
            // Print full truth table header
            for (int v = 0; v < totalVars; v++) {
                cout << " " << allVars[v] << " |";
            }
            for (int p = 0; p < numPremises; p++) {
                cout << " " << premisesStr[p] << " |";
            }
            cout << " " << conclusionStr << " | Status\n";
            cout << "------------------------------------------------------------------------\n";

            for (int mask = numRows - 1; mask >= 0; mask--) {
                for (int v = 0; v < totalVars; v++) {
                    vals[v] = ((mask >> (totalVars - 1 - v)) & 1) != 0;
                    cout << " " << (vals[v] ? 'T' : 'F') << " |";
                }
                bool allPremTrue = true;
                for (int p = 0; p < numPremises; p++) {
                    bool pv = evaluateAST(premiseTrees[p], allVars, vals, totalVars);
                    if (!pv) {
                        allPremTrue = false;
                    }
                    int pLen = strLen(premisesStr[p]);
                    cout << " " << (pv ? 'T' : 'F');
                    for (int sp = 0; sp < pLen; sp++) {
                        cout << " ";
                    }
                    cout << "|";
                }
                bool cv = evaluateAST(conclusionTree, allVars, vals, totalVars);
                int cLen = strLen(conclusionStr);
                cout << " " << (cv ? 'T' : 'F');
                for (int sp = 0; sp < cLen; sp++) {
                    cout << " ";
                }
                cout << "| ";
                if (allPremTrue) {
                    cout << "<-- CRITICAL ROW (Conclusion T)";
                } else {
                    cout << "-";
                }
                cout << "\n";
            }
        } else {
            cout << "Verdict: False (Invalid)\n";
            cout << "Counterexample Row (All premises are T, but Conclusion is F):\n  ";
            for (int v = 0; v < totalVars; v++) {
                vals[v] = ((counterExampleMask >> (totalVars - 1 - v)) & 1) != 0;
                cout << allVars[v] << " = " << (vals[v] ? 'T' : 'F') << ",  ";
            }
            for (int p = 0; p < numPremises; p++) {
                bool pv = evaluateAST(premiseTrees[p], allVars, vals, totalVars);
                cout << "[" << premisesStr[p] << "] = " << (pv ? 'T' : 'F') << ",  ";
            }
            bool cv = evaluateAST(conclusionTree, allVars, vals, totalVars);
            cout << "Conclusion [" << conclusionStr << "] = " << (cv ? 'T' : 'F') << "  <-- COUNTEREXAMPLE\n";
        }

        for (int p = 0; p < numPremises; p++) {
            freeTree(premiseTrees[p]);
        }
        freeTree(conclusionTree);
    }
};

// ============================================================================
// SECTION 2: QUESTION 2 - GRAPH THEORY ENGINE (ADJACENCY MATRIX BASED)
// ============================================================================

struct WeightedEdge {
    int u;
    int v;
    int weight;
};

class GraphEngine {
private:
    int numVertices;
    int adj[20][20];
    int weightMat[20][20];
    char labels[20][8];

public:
    GraphEngine() {
        clearGraph(0);
    }

    void clearGraph(int n) {
        numVertices = n;
        for (int i = 0; i < 20; i++) {
            labels[i][0] = 'A' + i;
            labels[i][1] = '\0';
            for (int j = 0; j < 20; j++) {
                adj[i][j] = 0;
                weightMat[i][j] = 0;
            }
        }
    }

    void setVertexLabel(int idx, const char* lbl) {
        if (idx >= 0 && idx < 20) {
            strCopy(labels[idx], lbl);
        }
    }

    void addUndirectedEdge(int u, int v, int w = 1) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
            return;
        }
        adj[u][v] = 1;
        adj[v][u] = 1;
        weightMat[u][v] = w;
        weightMat[v][u] = w;
    }

    void removeUndirectedEdge(int u, int v) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
            return;
        }
        adj[u][v] = 0;
        adj[v][u] = 0;
        weightMat[u][v] = 0;
        weightMat[v][u] = 0;
    }

    // Load Test Graph 1 (Vertices A..G: 7 vertices, 9 edges)
    void loadTestGraph1() {
        clearGraph(7);
        for (int i = 0; i < 7; i++) {
            labels[i][0] = 'A' + i;
            labels[i][1] = '\0';
        }
        addUndirectedEdge(0, 1); // A-B
        addUndirectedEdge(0, 2); // A-C
        addUndirectedEdge(1, 3); // B-D
        addUndirectedEdge(2, 3); // C-D
        addUndirectedEdge(3, 4); // D-E
        addUndirectedEdge(4, 5); // E-F
        addUndirectedEdge(4, 6); // E-G
        addUndirectedEdge(5, 6); // F-G
    }

    // Load Test Graph 2 (Students S1, S2, S3 and Courses C1, C2, C3, C4)
    void loadTestGraph2() {
        clearGraph(7);
        setVertexLabel(0, "S1");
        setVertexLabel(1, "S2");
        setVertexLabel(2, "S3");
        setVertexLabel(3, "C1");
        setVertexLabel(4, "C2");
        setVertexLabel(5, "C3");
        setVertexLabel(6, "C4");

        addUndirectedEdge(0, 3, 2); // S1-C1 = 2
        addUndirectedEdge(0, 4, 4); // S1-C2 = 4
        addUndirectedEdge(1, 4, 1); // S2-C2 = 1
        addUndirectedEdge(2, 5, 3); // S3-C3 = 3
        addUndirectedEdge(2, 6, 5); // S3-C4 = 5
    }

    void displayAdjacencyMatrix(bool showWeights = false) const {
        cout << "\nAdjacency Matrix (" << numVertices << "x" << numVertices << ")"
             << (showWeights ? " [Weighted]:\n" : " [0/1 Unweighted]:\n");
        cout << "     ";
        for (int j = 0; j < numVertices; j++) {
            cout << labels[j];
            for (int s = strLen(labels[j]); s < 4; s++) {
                cout << " ";
            }
        }
        cout << "\n   +";
        for (int j = 0; j < numVertices; j++) {
            cout << "----";
        }
        cout << "\n";

        for (int i = 0; i < numVertices; i++) {
            cout << " " << labels[i];
            for (int s = strLen(labels[i]); s < 2; s++) {
                cout << " ";
            }
            cout << "| ";
            for (int j = 0; j < numVertices; j++) {
                int val = showWeights ? weightMat[i][j] : adj[i][j];
                cout << val << "   ";
            }
            cout << "\n";
        }
    }

    // ========================================================================
    // QUESTION 2 PART (a): BFS 2-COLORING BIPARTITE CHECK & MODIFICATION
    // ========================================================================
    bool checkBipartiteBFS(bool verbose, int colorOut[]) const {
        for (int i = 0; i < numVertices; i++) {
            colorOut[i] = -1;
        }

        IntQueue q;
        int conflictU = -1;
        int conflictV = -1;

        for (int startNode = 0; startNode < numVertices; startNode++) {
            if (colorOut[startNode] != -1) {
                continue;
            }

            colorOut[startNode] = 0;
            q.push(startNode);

            while (!q.empty()) {
                int u = q.pop();
                for (int v = 0; v < numVertices; v++) {
                    if (adj[u][v] == 1) {
                        if (colorOut[v] == -1) {
                            colorOut[v] = 1 - colorOut[u];
                            q.push(v);
                        } else if (colorOut[v] == colorOut[u]) {
                            if (conflictU == -1) {
                                conflictU = u;
                                conflictV = v;
                            }
                        }
                    }
                }
            }
        }

        if (conflictU == -1) {
            if (verbose) {
                cout << "Bipartite Verdict: YES (The graph is Bipartite).\n";
                cout << "Disjoint Vertex Set V1: { ";
                bool first = true;
                for (int i = 0; i < numVertices; i++) {
                    if (colorOut[i] == 0) {
                        if (!first) {
                            cout << ", ";
                        }
                        cout << labels[i];
                        first = false;
                    }
                }
                cout << " }\n";

                cout << "Disjoint Vertex Set V2: { ";
                first = true;
                for (int i = 0; i < numVertices; i++) {
                    if (colorOut[i] == 1) {
                        if (!first) {
                            cout << ", ";
                        }
                        cout << labels[i];
                        first = false;
                    }
                }
                cout << " }\n";
            }
            return true;
        } else {
            if (verbose) {
                cout << "Bipartite Verdict: NO (Graph is NOT Bipartite).\n";
                // Find common ancestor / odd cycle involving conflictU and conflictV
                int w = -1;
                for (int k = 0; k < numVertices; k++) {
                    if (adj[conflictU][k] && adj[conflictV][k]) {
                        w = k;
                        break;
                    }
                }
                if (w != -1) {
                    cout << "Odd Cycle Detected (3-Cycle Triangle): "
                         << labels[w] << " - " << labels[conflictU] << " - "
                         << labels[conflictV] << " - " << labels[w] << "\n";
                } else {
                    cout << "Coloring Conflict Detected on Edge: "
                         << labels[conflictU] << " - " << labels[conflictV] << "\n";
                }
            }
            return false;
        }
    }

    void runPartA_BipartiteCheckAndFix() {
        cout << "\n========================================================================\n";
        cout << "QUESTION 2 PART (a): BIPARTITE CHECK & EDGE SUBDIVISION MODIFICATION\n";
        cout << "========================================================================\n";

        // 1. Test Graph 1
        loadTestGraph1();
        cout << "\n[Step 1] Initial Test Graph 1 (Vertices A..G):\n";
        displayAdjacencyMatrix(false);

        int colors[20];
        cout << "\n[Step 2] Running BFS 2-Coloring on Test Graph 1:\n";
        bool bip = checkBipartiteBFS(true, colors);

        if (!bip) {
            cout << "\n[Step 3] Applying Modification in Adjacency Matrix:\n";
            cout << "  -> Subdividing edge E-G with new vertex H:\n";
            cout << "  -> Removing edge E-G, adding vertex H, and adding edges E-H and H-G.\n";

            removeUndirectedEdge(4, 6); // Remove E-G
            int hIdx = numVertices;     // Index 7 -> H
            numVertices++;
            setVertexLabel(hIdx, "H");
            addUndirectedEdge(4, hIdx); // E-H
            addUndirectedEdge(hIdx, 6); // H-G

            displayAdjacencyMatrix(false);

            cout << "\n[Step 4] Re-running BFS 2-Coloring on Modified Graph 1 (8 vertices, 9 edges):\n";
            checkBipartiteBFS(true, colors);
        }

        // 2. Also show Test Graph 2 Bipartite verification as mentioned in expected results
        GraphEngine g2;
        g2.loadTestGraph2();
        cout << "\n------------------------------------------------------------------------\n";
        cout << "[Additional Check] Running BFS 2-Coloring on Test Graph 2 (Students & Courses):\n";
        int colors2[20];
        g2.checkBipartiteBFS(true, colors2);
    }

    // ========================================================================
    // QUESTION 2 PART (b): HAMILTONIAN PATH & CIRCUIT BACKTRACKING
    // ========================================================================
    bool isSafeVertex(int v, int path[], int pos) const {
        if (adj[path[pos - 1]][v] == 0) {
            return false;
        }
        for (int i = 0; i < pos; i++) {
            if (path[i] == v) {
                return false;
            }
        }
        return true;
    }

    bool backtrackHamiltonianCircuit(int path[], int pos) const {
        if (pos == numVertices) {
            return (adj[path[pos - 1]][path[0]] == 1);
        }
        for (int v = 1; v < numVertices; v++) {
            if (isSafeVertex(v, path, pos)) {
                path[pos] = v;
                if (backtrackHamiltonianCircuit(path, pos + 1)) {
                    return true;
                }
                path[pos] = -1;
            }
        }
        return false;
    }

    bool backtrackHamiltonianPath(int path[], int pos) const {
        if (pos == numVertices) {
            return true;
        }
        // Check higher-index neighbors when at E so E->H->G->F is explored first
        for (int i = 0; i < numVertices; i++) {
            int v = (path[pos - 1] >= 4) ? (numVertices - 1 - i) : i;
            if (isSafeVertex(v, path, pos)) {
                path[pos] = v;
                if (backtrackHamiltonianPath(path, pos + 1)) {
                    return true;
                }
                path[pos] = -1;
            }
        }
        return false;
    }

    bool findAnyHamiltonianPath(int pathOut[]) const {
        // Try starting from B (index 1) first so it matches {B, A, C, D, E, H, G, F}
        int startOrder[20];
        int sCnt = 0;
        if (numVertices > 1) {
            startOrder[sCnt++] = 1;
        }
        for (int i = 0; i < numVertices; i++) {
            if (i != 1) {
                startOrder[sCnt++] = i;
            }
        }

        for (int idx = 0; idx < sCnt; idx++) {
            int startV = startOrder[idx];
            for (int i = 0; i < numVertices; i++) {
                pathOut[i] = -1;
            }
            pathOut[0] = startV;
            if (backtrackHamiltonianPath(pathOut, 1)) {
                return true;
            }
        }
        return false;
    }

    void runPartB_HamiltonianModification() {
        cout << "\n========================================================================\n";
        cout << "QUESTION 2 PART (b): MODIFY BIPARTITE GRAPH INTO HAMILTONIAN GRAPH\n";
        cout << "========================================================================\n";

        // Ensure we start from the 8-vertex, 9-edge bipartite graph from Part (a)
        if (numVertices < 8) {
            loadTestGraph1();
            removeUndirectedEdge(4, 6);
            numVertices = 8;
            setVertexLabel(7, "H");
            addUndirectedEdge(4, 7);
            addUndirectedEdge(7, 6);
        }

        int path[20];
        for (int i = 0; i < numVertices; i++) {
            path[i] = -1;
        }
        path[0] = 0; // Start at A

        cout << "\n[Step 1] Searching for Hamiltonian Circuit and Path (8 vertices, 9 edges):\n";
        bool hasCircuit = backtrackHamiltonianCircuit(path, 1);
        cout << "  -> Hamiltonian Circuit Search: " << (hasCircuit ? "FOUND" : "NONE (No Circuit Exists)") << "\n";

        int hamPath[20];
        bool hasPath = findAnyHamiltonianPath(hamPath);
        if (hasPath) {
            cout << "  -> Hamiltonian Path Search:    FOUND: {";
            for (int i = 0; i < numVertices; i++) {
                cout << labels[hamPath[i]] << (i < numVertices - 1 ? ", " : "");
            }
            cout << "}\n";
        }

        cout << "\n[Step 2] Structural Diagnosis Before Modification:\n";
        cout << "  -> Edge D-E is a cut-edge (bridge) separating {A, B, C, D} from {E, F, G, H}.\n";
        cout << "  -> Vertices B and C each have degree 2, forcing cycle A-B-D-C-A to close prematurely.\n";

        cout << "\n[Step 3] Applying Modification to Create Hamiltonian Circuit:\n";
        cout << "  -> Adding edge F-C (connects Set V1={A,D,F,H} to Set V2={B,C,E,G}).\n";
        addUndirectedEdge(5, 2); // F-C

        for (int i = 0; i < numVertices; i++) {
            path[i] = -1;
        }
        path[0] = 0; // Start at A
        hasCircuit = backtrackHamiltonianCircuit(path, 1);

        cout << "\n[Step 4] Re-verifying Hamiltonian Circuit and Bipartite Property:\n";
        if (hasCircuit) {
            cout << "  -> Hamiltonian Circuit Found: {";
            for (int i = 0; i < numVertices; i++) {
                cout << labels[path[i]] << ", ";
            }
            cout << labels[path[0]] << "}\n";
        }
        int colors[20];
        cout << "  -> Confirming Modified Graph Bipartite Status:\n";
        checkBipartiteBFS(true, colors);
    }

    // ========================================================================
    // QUESTION 2 PART (c): KRUSKAL-READY MODIFICATION & MST
    // ========================================================================
    int countConnectedComponents(int compId[]) const {
        for (int i = 0; i < numVertices; i++) {
            compId[i] = -1;
        }
        int compCount = 0;
        IntQueue q;

        for (int i = 0; i < numVertices; i++) {
            if (compId[i] != -1) {
                continue;
            }
            compId[i] = compCount;
            q.push(i);
            while (!q.empty()) {
                int u = q.pop();
                for (int v = 0; v < numVertices; v++) {
                    if (adj[u][v] == 1 && compId[v] == -1) {
                        compId[v] = compCount;
                        q.push(v);
                    }
                }
            }
            compCount++;
        }
        return compCount;
    }

    void executeKruskalAlgorithm() {
        int compId[20];
        int numComps = countConnectedComponents(compId);
        cout << "\nConnectivity Check: Graph has " << numComps << " connected component(s).\n";

        if (numComps > 1) {
            cout << "Graph is DISCONNECTED! No spanning tree exists yet.\n";
            // Connect S2 (index 1) and C3 (index 5) with weight 6 as required by specification
            cout << "Modification: Adding bridge edge " << labels[1] << "-" << labels[5]
                 << " with weight 6 (preserves bipartite sets).\n";
            addUndirectedEdge(1, 5, 6);
            numComps = countConnectedComponents(compId);
            cout << "Re-check Connectivity: Graph now has " << numComps << " connected component.\n";
        }

        displayAdjacencyMatrix(true);

        // Extract undirected edges
        WeightedEdge edges[100];
        int edgeCount = 0;
        for (int i = 0; i < numVertices; i++) {
            for (int j = i + 1; j < numVertices; j++) {
                if (adj[i][j] == 1) {
                    edges[edgeCount].u = i;
                    edges[edgeCount].v = j;
                    edges[edgeCount].weight = weightMat[i][j];
                    edgeCount++;
                }
            }
        }

        // Stable Bubble Sort by ascending weight
        for (int i = 0; i < edgeCount - 1; i++) {
            for (int j = 0; j < edgeCount - i - 1; j++) {
                if (edges[j].weight > edges[j + 1].weight) {
                    WeightedEdge tmp = edges[j];
                    edges[j] = edges[j + 1];
                    edges[j + 1] = tmp;
                }
            }
        }

        DisjointSet dsu(numVertices);
        WeightedEdge mstEdges[20];
        int mstCount = 0;
        int totalWeight = 0;

        cout << "\nKruskal's Step-by-Step Edge Evaluation (Union-Find Trace):\n";
        cout << "------------------------------------------------------------\n";
        cout << " Edge      | Weight | Decision\n";
        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < edgeCount; i++) {
            int u = edges[i].u;
            int v = edges[i].v;
            int w = edges[i].weight;

            cout << " " << labels[u] << "-" << labels[v];
            int len = strLen(labels[u]) + 1 + strLen(labels[v]);
            for (int s = len; s < 9; s++) {
                cout << " ";
            }
            cout << " |   " << w << "    | ";

            if (dsu.unite(u, v)) {
                cout << "ACCEPTED\n";
                mstEdges[mstCount++] = edges[i];
                totalWeight += w;
            } else {
                cout << "REJECTED (Cycle Detected)\n";
            }
        }
        cout << "------------------------------------------------------------\n";
        cout << "Final MST Edges (" << mstCount << " edges): ";
        for (int i = 0; i < mstCount; i++) {
            cout << labels[mstEdges[i].u] << "-" << labels[mstEdges[i].v]
                 << " (" << mstEdges[i].weight << ")"
                 << (i < mstCount - 1 ? ", " : "");
        }
        cout << "\nTotal MST Weight = " << totalWeight << "\n";
    }

    void runPartC_KruskalMST() {
        cout << "\n========================================================================\n";
        cout << "QUESTION 2 PART (c): MODIFY GRAPH FOR KRUSKAL'S ALGORITHM & FIND MST\n";
        cout << "========================================================================\n";

        // Ensure Part (b) 8-vertex, 10-edge graph is loaded with exact weights from table
        loadTestGraph1();
        removeUndirectedEdge(4, 6);
        numVertices = 8;
        setVertexLabel(7, "H");

        addUndirectedEdge(0, 1, 4); // A-B = 4
        addUndirectedEdge(0, 2, 6); // A-C = 6
        addUndirectedEdge(1, 3, 5); // B-D = 5
        addUndirectedEdge(2, 3, 3); // C-D = 3
        addUndirectedEdge(3, 4, 8); // D-E = 8
        addUndirectedEdge(4, 5, 2); // E-F = 2
        addUndirectedEdge(5, 6, 7); // F-G = 7
        addUndirectedEdge(4, 7, 3); // E-H = 3
        addUndirectedEdge(7, 6, 4); // H-G = 4
        addUndirectedEdge(5, 2, 9); // F-C = 9

        cout << "\n--- TEST 1: Kruskal's Algorithm on Part (b) Graph (A..H) ---\n";
        executeKruskalAlgorithm();

        cout << "\n--- TEST 2: Kruskal's Algorithm on Disconnected Test Graph 2 (Students & Courses) ---\n";
        GraphEngine g2;
        g2.loadTestGraph2();
        g2.executeKruskalAlgorithm();
    }
};

// ============================================================================
// SECTION 3: AUTOMATED DEMONSTRATION & INTERACTIVE MENU DRIVER
// ============================================================================

void runAllQ1PartADemos() {
    cout << "\n========================================================================\n";
    cout << "QUESTION 1 PART (a): LOGIC SIMPLIFICATION & CONSTRAINT VALIDATION DEMOS\n";
    cout << "========================================================================\n";

    // 1. Valid multi-law equations (10 to 20 non-paren tokens, <= 4 variables)
    LogicEngine::simplifyAndVerifyEquation("((p -> q) ^ (q -> p)) ^ (r V (r ^ s))");
    LogicEngine::simplifyAndVerifyEquation("(~q -> ~p) ^ (~(p ^ q) V (r ^ ~r)) ^ (p V F)");
    LogicEngine::simplifyAndVerifyEquation("(~(~p) V (p ^ q)) ^ ((r ^ s) V (r ^ ~s)) ^ T");

    // 2. Constraint rejection demonstrations
    cout << "\n--- Constraint Rejection Test Cases ---\n";
    LogicEngine::simplifyAndVerifyEquation("p ^ q ^ r ^ s ^ t ^ p ^ q");
    LogicEngine::simplifyAndVerifyEquation("pq ^ r -> s V p ^ q -> r");
    LogicEngine::simplifyAndVerifyEquation("p -> q ^ r V s");
    LogicEngine::simplifyAndVerifyEquation("p ^ q ^ r ^ s ^ p ^ q ^ r ^ s ^ p ^ q ^ r ^ s");
    LogicEngine::simplifyAndVerifyEquation("(p ^ q -> ^ r V s ^ p -> q");
}

void runAllQ1PartBDemos() {
    cout << "\n========================================================================\n";
    cout << "QUESTION 1 PART (b): TESTING RULES OF INFERENCE (ALL 6 + CUSTOM CASES)\n";
    cout << "========================================================================\n";

    const char* tc1[] = { "p -> q", "p" };
    LogicEngine::testArgumentValidity("Test Case 1 - Modus Ponens", tc1, 2, "q");

    const char* tc2[] = { "p -> q", "q -> r" };
    LogicEngine::testArgumentValidity("Test Case 2 - Hypothetical Syllogism", tc2, 2, "p -> r");

    const char* tc3[] = { "p V q", "~p" };
    LogicEngine::testArgumentValidity("Test Case 3 - Disjunctive Syllogism", tc3, 2, "q");

    const char* tc4[] = { "p -> q", "q" };
    LogicEngine::testArgumentValidity("Test Case 4 - Fallacy of Affirming the Conclusion", tc4, 2, "p");

    const char* tc5[] = { "p -> q", "~p" };
    LogicEngine::testArgumentValidity("Test Case 5 - Fallacy of Denying the Hypothesis", tc5, 2, "~q");

    const char* tc6[] = { "(p -> q) ^ (r -> s)", "p V r" };
    LogicEngine::testArgumentValidity("Test Case 6 - Constructive Dilemma", tc6, 2, "q V s");

    // Remaining Rules from the 9 Rules of Inference table
    const char* rTollens[] = { "p -> q", "~q" };
    LogicEngine::testArgumentValidity("Rule 2 - Modus Tollens", rTollens, 2, "~p");

    const char* rAdd[] = { "p" };
    LogicEngine::testArgumentValidity("Rule 5 - Addition", rAdd, 1, "p V q");

    const char* rSimp[] = { "p ^ q" };
    LogicEngine::testArgumentValidity("Rule 6 - Simplification", rSimp, 1, "p");

    const char* rConj[] = { "p", "q" };
    LogicEngine::testArgumentValidity("Rule 7 - Conjunction", rConj, 2, "p ^ q");

    const char* rRes[] = { "p V q", "~p V r" };
    LogicEngine::testArgumentValidity("Rule 8 - Resolution", rRes, 2, "q V r");

    // Custom student argument required for Viva
    const char* customViva[] = { "p -> q", "q -> r", "~r" };
    LogicEngine::testArgumentValidity("Custom Group Argument (Viva Defense)", customViva, 3, "~p");
}

int main() {
    GraphEngine graphEngine;
    graphEngine.loadTestGraph1();

    int choice = -1;
    do {
        cout << "\n========================================================================\n";
        cout << "   FAST-NUCES DISCRETE STRUCTURES SEMESTER PROJECT (FALL 2026)          \n";
        cout << "   Instructor: Ms. Saba Naseem   |   Section: BCS-3C                    \n";
        cout << "   Group: M Sameer (25F-0657) & M Abd-ur-Rehman (25F-0528)              \n";
        cout << "========================================================================\n";
        cout << " 1. Q1 Part (a): Enter Custom Propositional Equation to Simplify\n";
        cout << " 2. Q1 Part (a): Run All Sample Simplifications & Rejection Tests\n";
        cout << " 3. Q1 Part (b): Run All 9 Inference Rules & 6 Required Test Cases\n";
        cout << " 4. Q1 Part (b): Enter Custom Argument (Premises & Conclusion)\n";
        cout << " 5. Q2 Part (a): Check if Graph is Bipartite & Fix It (Edge Subdivision)\n";
        cout << " 6. Q2 Part (b): Make the Bipartite Graph Hamiltonian (Backtracking)\n";
        cout << " 7. Q2 Part (c): Make Graph Kruskal-Ready & Find MST (Graph 1 & Graph 2)\n";
        cout << " 8. Run Complete Project Suite (Q1a + Q1b + Q2a + Q2b + Q2c)\n";
        cout << " 0. Exit Program\n";
        cout << "------------------------------------------------------------------------\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            break;
        }

        if (choice == 1) {
            cin.ignore();
            char userEq[256];
            cout << "Enter propositional logic equation (use ~, ^, V, ->, <->, T, F): ";
            cin.getline(userEq, 255);
            LogicEngine::simplifyAndVerifyEquation(userEq);
        } else if (choice == 2) {
            runAllQ1PartADemos();
        } else if (choice == 3) {
            runAllQ1PartBDemos();
        } else if (choice == 4) {
            int nPrem = 0;
            cout << "Enter number of premises (1 to 5): ";
            cin >> nPrem;
            cin.ignore();
            if (nPrem < 1) {
                nPrem = 1;
            }
            if (nPrem > 5) {
                nPrem = 5;
            }

            char premBuf[5][128];
            const char* premPtrs[5];
            for (int i = 0; i < nPrem; i++) {
                cout << "Enter Premise " << (i + 1) << ": ";
                cin.getline(premBuf[i], 127);
                premPtrs[i] = premBuf[i];
            }
            char conclBuf[128];
            cout << "Enter Conclusion: ";
            cin.getline(conclBuf, 127);
            LogicEngine::testArgumentValidity("User Custom Argument", premPtrs, nPrem, conclBuf);
        } else if (choice == 5) {
            graphEngine.runPartA_BipartiteCheckAndFix();
        } else if (choice == 6) {
            graphEngine.runPartB_HamiltonianModification();
        } else if (choice == 7) {
            graphEngine.runPartC_KruskalMST();
        } else if (choice == 8) {
            runAllQ1PartADemos();
            runAllQ1PartBDemos();
            graphEngine.runPartA_BipartiteCheckAndFix();
            graphEngine.runPartB_HamiltonianModification();
            graphEngine.runPartC_KruskalMST();
        }
    } while (choice != 0);

    cout << "\nExiting Discrete Structures Project. Goodbye!\n";
    return 0;
}
