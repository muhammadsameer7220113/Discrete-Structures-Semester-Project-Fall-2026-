<div align="center">

# 🧠 Discrete Structures — Semester Project

### *Propositional Logic Engine + Graph Theory Suite*

[![C++](https://img.shields.io/badge/C++-17-blue?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)
[![Semester](https://img.shields.io/badge/Fall-2026-orange?style=for-the-badge)](.)
[![FAST-NUCES](https://img.shields.io/badge/FAST--NUCES-Chiniot--Faisalabad-red?style=for-the-badge)](https://www.nu.edu.pk/)
[![Section](https://img.shields.io/badge/Section-BCS--3C-purple?style=for-the-badge)](.)
[![Marks](https://img.shields.io/badge/Total%20Marks-120%20%2F%20120-success?style=for-the-badge)](.)

**Course:** Discrete Structures · **Instructor:** Ms. Saba Naseem
**Team:** M Sameer · M Abd-ur-Rehman

<a href="#-quick-start"><kbd>⚡ Quick Start</kbd></a> · 
<a href="#-architecture"><kbd>🏗 Architecture</kbd></a> · 
<a href="#-screenshots"><kbd>📸 Screenshots</kbd></a> · 
<a href="#-algorithms"><kbd>🧮 Algorithms</kbd></a>

</div>

---

## 📚 Table of Contents

| # | Section | Jump |
|---|---------|------|
| 1 | 📖 Overview | [Go](#-overview) |
| 2 | 👥 Team | [Go](#-team) |
| 3 | ⚡ Quick Start | [Go](#-quick-start) |
| 4 | 🏗 Architecture | [Go](#-architecture) |
| 5 | 🧩 Question 1 — Propositional Logic | [Go](#-question-1--propositional-logic) |
| 6 | 🕸 Question 2 — Graph Theory | [Go](#-question-2--graph-theory) |
| 7 | 🧮 Algorithms | [Go](#-algorithms) |
| 8 | 📸 Screenshots | [Go](#-screenshots) |
| 9 | 📊 Marks Distribution | [Go](#-marks-distribution) |
| 10 | 🗓 Project Timeline | [Go](#-project-timeline) |
| 11 | 📁 File Structure | [Go](#-file-structure) |
| 12 | ⚙️ Complexity Analysis | [Go](#-complexity-analysis) |
| 13 | 🛣 Roadmap | [Go](#-roadmap) |
| 14 | 📜 License | [Go](#-license) |

---

## 📖 Overview

> A single-file C++ project that **parses, simplifies, and verifies** propositional logic equations, tests the validity of logical arguments, and solves **three classic graph theory problems** — all through an interactive menu-driven console interface.

### ✨ What It Does

```mermaid
mindmap
  root((Discrete Structures<br/>Project))
    Q1 Propositional Logic
      (a) Simplification
        13 Logic Laws
        AST + Shunting-Yard
        Truth-Table Verify
        Input Validation
      (b) Inference Rules
        9 Rules
        Truth Tables
        Critical Rows
        Counterexamples
    Q2 Graph Theory
      (a) Bipartite
        BFS 2-Coloring
        Edge Subdivision
      (b) Hamiltonian
        Backtracking
        Path + Circuit
      (c) MST
        Kruskal
        Union-Find
        Weighted Graph
```

### 🎯 Key Highlights

| 🏆 | Feature | Why It Matters |
|----|---------|----------------|
| 🧠 | **13 logic laws** implemented with correct priority phases | Full simplification engine, not a toy |
| 🎯 | **Strict input validation** — 4 constraints enforced | Rejects malformed input with clear errors |
| 🔬 | **Truth-table verification** of every simplification | Proves correctness, not claims it |
| 📐 | **Custom data structures** — Queue, DSU, AST, Tokenizer | No `std::queue`, no `std::map` — pure from scratch |
| 🕸 | **Three graph algorithms** — BFS, backtracking, Kruskal | Covers connectivity, paths, and MST |
| 🖥 | **Single-file build** — one `.cpp`, zero dependencies | Just `g++` and go |

---

## 👥 Team

<div align="center">

| 🧑‍💻 Member | 🎓 Roll No | 📧 Role | 🏫 Campus |
|:---:|:---:|:---:|:---:|
| **M Sameer** | `25F-0657` | Logic Engine · Parser · Report | FAST-NUCES CFD |
| **M Abd-ur-Rehman** | `25F-0528` | Graph Engine · DSU · Testing | FAST-NUCES CFD |

</div>

> 📚 **Course:** Discrete Structures &nbsp;·&nbsp; **Section:** BCS-3C &nbsp;·&nbsp; **Semester:** Fall 2026 &nbsp;·&nbsp; **Instructor:** Ms. Saba Naseem

---

## ⚡ Quick Start

### 1️⃣ Clone the Repository

```bash
git clone https://github.com/your-username/Discrete-Structures-Semester-Project.git
cd Discrete-Structures-Semester-Project
```

### 2️⃣ Compile

```bash
g++ -std=c++17 -O2 -Wall Discrete_Structures_Project_Fall_2026.cpp -o ds_project
```

### 3️⃣ Run

```bash
./ds_project        # Linux / macOS
ds_project.exe      # Windows
```

### 4️⃣ Menu

```text
========================================================================
   FAST-NUCES DISCRETE STRUCTURES SEMESTER PROJECT (FALL 2026)          
   Instructor: Ms. Saba Naseem   |   Section: BCS-3C                    
   Group: M Sameer (25F-0657) & M Abd-ur-Rehman (25F-0528)              
========================================================================
 1. Q1 Part (a): Enter Custom Propositional Equation to Simplify
 2. Q1 Part (a): Run All Sample Simplifications & Rejection Tests
 3. Q1 Part (b): Run All 9 Inference Rules & 6 Required Test Cases
 4. Q1 Part (b): Enter Custom Argument (Premises & Conclusion)
 5. Q2 Part (a): Check if Graph is Bipartite & Fix It (Edge Subdivision)
 6. Q2 Part (b): Make the Bipartite Graph Hamiltonian (Backtracking)
 7. Q2 Part (c): Make Graph Kruskal-Ready & Find MST (Graph 1 & Graph 2)
 8. Run Complete Project Suite (Q1a + Q1b + Q2a + Q2b + Q2c)
 0. Exit Program
------------------------------------------------------------------------
```

### 🎮 Menu Flow

```mermaid
flowchart TD
    A([🚀 Start]) --> B{📋 Main Menu}
    B -->|1| C[✍ Enter Equation<br/>Simplify + Verify]
    B -->|2| D[🎬 Run Q1a Demos<br/>+ Rejection Tests]
    B -->|3| E[📜 Run 9 Rules +<br/>6 Test Cases]
    B -->|4| F[✍ Custom Argument<br/>Premises + Conclusion]
    B -->|5| G[🎨 Bipartite Check<br/>& Edge Subdivision]
    B -->|6| H[🔄 Hamiltonian<br/>Path/Circuit Search]
    B -->|7| I[⚖ Kruskal MST<br/>Union-Find Trace]
    B -->|8| J[🎯 Full Suite<br/>All 5 Parts]
    B -->|0| Z([👋 Exit])
    C --> B
    D --> B
    E --> B
    F --> B
    G --> B
    H --> B
    I --> B
    J --> B
```

---

## 🏗 Architecture

### 🏛 Class Structure

```mermaid
classDiagram
    class LogicEngine {
        +cloneTree(ASTNode*) ASTNode*
        +freeTree(ASTNode*)
        +treesEqual(ASTNode*, ASTNode*) bool
        +treeToString(ASTNode*, char*)
        +tokenizeAndValidate(...) bool
        +parseTokensToAST(Token[], int) ASTNode*
        +evaluateAST(ASTNode*, ...) bool
        +applyPhase1ImplicationRemoval(ASTNode*&, char*) bool
        +applyPhase2NegationLaws(ASTNode*&, char*) bool
        +applyPhase3AlgebraicLaws(ASTNode*&, char*) bool
        +simplifyAndVerifyEquation(const char*)
        +testArgumentValidity(const char*, const char**, int, const char*)
    }
    class GraphEngine {
        -int adj[20][20]
        -int weightMat[20][20]
        -char labels[20][8]
        +loadTestGraph1()
        +loadTestGraph2()
        +addUndirectedEdge(int, int, int)
        +checkBipartiteBFS(bool, int*) bool
        +runPartA_BipartiteCheckAndFix()
        +runPartB_HamiltonianModification()
        +runPartC_KruskalMST()
        +executeKruskalAlgorithm()
        +countConnectedComponents(int*) int
    }
    class IntQueue {
        -int data[100]
        -int frontIdx
        -int rearIdx
        -int count
        +push(int)
        +pop() int
        +empty() bool
    }
    class DisjointSet {
        -int parent[30]
        -int rankArr[30]
        +findRoot(int) int
        +unite(int, int) bool
    }
    class ASTNode {
        +NodeType type
        +char name
        +ASTNode* left
        +ASTNode* right
    }
    class Token {
        +TokenType type
        +char symbol
        +char text[16]
    }

    LogicEngine --> ASTNode
    LogicEngine --> Token
    GraphEngine --> IntQueue
    GraphEngine --> DisjointSet
```

### 🔀 Data Flow

```mermaid
flowchart LR
    A[📝 Raw String] --> B[🔍 Tokenizer<br/>+ Validator]
    B -->|✅ Valid| C[🌳 Shunting-Yard<br/>Parser → AST]
    B -->|❌ Invalid| X[🚫 Rejection<br/>Message]
    C --> D[⚙ Simplification<br/>3 Phases]
    D --> E[📊 Truth-Table<br/>Equivalence Check]
    E --> F[🎉 EQUIVALENT /<br/>NOT EQUIVALENT]
```

---

## 🧩 Question 1 — Propositional Logic

### Part (a) — Simplification Engine *(30 marks)*

> **Goal:** Take ANY valid propositional equation → simplify step-by-step with law names → verify via truth table.

#### 🎯 Input Constraints (All Enforced)

| Constraint | Rule | Rejection Message |
|:---:|:---|:---|
| **Variables** | Max **4** distinct | `Rejected: more than 4 distinct variables.` |
| **Var Length** | Each **1 character** | `Rejected: variable "pq" is longer than 1 character.` |
| **Min Tokens** | **≥ 10** (parens excluded) | `Rejected: equation has 7 tokens (minimum is 10).` |
| **Max Tokens** | **≤ 20** (parens excluded) | `Rejected: equation has 23 tokens (maximum is 20).` |
| **Syntax** | Balanced, no double ops | `Rejected: malformed input (...)` |

#### 📐 The 13 Logic Laws

<table>
<tr><th>#</th><th>Law</th><th>Form</th><th>Phase</th></tr>
<tr><td>1</td><td><b>Identity</b></td><td><code>p ∧ T ≡ p</code>, <code>p ∨ F ≡ p</code></td><td>3</td></tr>
<tr><td>2</td><td><b>Domination</b></td><td><code>p ∨ T ≡ T</code>, <code>p ∧ F ≡ F</code></td><td>3</td></tr>
<tr><td>3</td><td><b>Idempotent</b></td><td><code>p ∨ p ≡ p</code>, <code>p ∧ p ≡ p</code></td><td>3</td></tr>
<tr><td>4</td><td><b>Double Negation</b></td><td><code>¬(¬p) ≡ p</code></td><td>2</td></tr>
<tr><td>5</td><td><b>Negation (Complement)</b></td><td><code>p ∨ ¬p ≡ T</code>, <code>p ∧ ¬p ≡ F</code></td><td>2 & 3</td></tr>
<tr><td>6</td><td><b>Commutative</b></td><td><code>p ∨ q ≡ q ∨ p</code></td><td>3</td></tr>
<tr><td>7</td><td><b>Associative</b></td><td><code>(p ∨ q) ∨ r ≡ p ∨ (q ∨ r)</code></td><td>3</td></tr>
<tr><td>8</td><td><b>Distributive</b></td><td><code>p ∨ (q ∧ r) ≡ (p∨q) ∧ (p∨r)</code></td><td>3</td></tr>
<tr><td>9</td><td><b>De Morgan's</b></td><td><code>¬(p ∧ q) ≡ ¬p ∨ ¬q</code></td><td>2</td></tr>
<tr><td>10</td><td><b>Absorption</b></td><td><code>p ∨ (p ∧ q) ≡ p</code></td><td>3</td></tr>
<tr><td>11</td><td><b>Conditional</b></td><td><code>p → q ≡ ¬p ∨ q</code></td><td>1</td></tr>
<tr><td>12</td><td><b>Biconditional</b></td><td><code>p ↔ q ≡ (p→q) ∧ (q→p)</code></td><td>1</td></tr>
<tr><td>13</td><td><b>Contrapositive</b></td><td><code>¬q → ¬p ≡ p → q</code></td><td>1</td></tr>
</table>

#### 🔄 Simplification Priority Pipeline

```mermaid
flowchart TD
    A([🌳 Input AST]) --> B{Phase 1<br/>Implications?}
    B -->|Yes| C[🔁 Rewrite<br/>Biconditional<br/>Conditional<br/>Contrapositive]
    C --> B
    B -->|No| D{Phase 2<br/>Negations?}
    D -->|Yes| E[🔁 Rewrite<br/>Double Negation<br/>De Morgan's<br/>Complement]
    E --> D
    D -->|No| F{Phase 3<br/>Algebraic?}
    F -->|Yes| G[🔁 Rewrite<br/>Identity, Domination<br/>Idempotent, Commutative<br/>Associative, Distributive<br/>Absorption]
    G --> F
    F -->|No| H([✅ Final Form])
    H --> I[📊 Truth-Table<br/>Verify]
    I --> J([🎉 EQUIVALENT])
```

#### 🖥 Sample Terminal Output

```text
Enter equation: ((p -> q) ^ (q -> p)) ^ (r V (r ^ s))
Original: ((p -> q) ^ (q -> p)) ^ (r V (r ^ s))
Step 1: (~p V q) ^ (q -> p) ^ (r V (r ^ s))    [Conditional Law]
Step 2: (~p V q) ^ (~q V p) ^ (r V (r ^ s))    [Conditional Law]
Step 3: (~p V q) ^ (~q V p) ^ r    [Absorption Law]
Final: (~p V q) ^ (~q V p) ^ r
Truth-table check: EQUIVALENT
```

<details>
<summary><b>🚫 Rejection Test Cases (click to expand)</b></summary>

```text
Enter equation: p ^ q ^ r ^ s ^ t ^ p ^ q
Rejected: more than 4 distinct variables.

Enter equation: pq ^ r -> s V p ^ q -> r
Rejected: variable "pq" is longer than 1 character.

Enter equation: p -> q ^ r V s
Rejected: equation has 7 tokens (minimum is 10).

Enter equation: p ^ q ^ r ^ s ^ p ^ q ^ r ^ s ^ p ^ q ^ r ^ s
Rejected: equation has 23 tokens (maximum is 20).

Enter equation: (p ^ q -> ^ r V s ^ p -> q
Rejected: malformed input (two operators in a row or missing left operand).
```

</details>

---

### Part (b) — Rules of Inference *(30 marks)*

> **Goal:** Test whether an argument `(P₁ ∧ P₂ ∧ ... ∧ Pₙ) → C` is a tautology.

#### 🔬 Validity Algorithm

```mermaid
sequenceDiagram
    participant U as 👤 User
    participant P as 🔍 Parser
    participant T as 📊 Truth Evaluator
    participant V as ⚖ Verdict
    U->>P: Premises + Conclusion
    P->>P: Parse into ASTs
    P->>P: Collect distinct vars
    P->>T: Evaluate all 2ⁿ rows
    loop Every truth assignment
        T->>T: Check if all premises = T
        alt All premises TRUE
            T->>T: Check conclusion value
            alt Conclusion = T
                T-->>V: ✔ Critical row OK
            else Conclusion = F
                T-->>V: ✘ COUNTEREXAMPLE
            end
        end
    end
    V-->>U: Valid / False (Invalid)
```

#### 📋 All 9 Rules + Test Cases

| # | Rule | Premises | Conclusion | Verdict |
|:---:|:---|:---|:---|:---:|
| 1 | **Modus Ponens** | `p → q`, `p` | `q` | ✅ **Valid** |
| 2 | **Modus Tollens** | `p → q`, `¬q` | `¬p` | ✅ **Valid** |
| 3 | **Hypothetical Syllogism** | `p → q`, `q → r` | `p → r` | ✅ **Valid** |
| 4 | **Disjunctive Syllogism** | `p ∨ q`, `¬p` | `q` | ✅ **Valid** |
| 5 | **Addition** | `p` | `p ∨ q` | ✅ **Valid** |
| 6 | **Simplification** | `p ∧ q` | `p` | ✅ **Valid** |
| 7 | **Conjunction** | `p`, `q` | `p ∧ q` | ✅ **Valid** |
| 8 | **Resolution** | `p ∨ q`, `¬p ∨ r` | `q ∨ r` | ✅ **Valid** |
| 9 | **Constructive Dilemma** | `(p→q) ∧ (r→s)`, `p ∨ r` | `q ∨ s` | ✅ **Valid** |
| ❌ | *Fallacy of Consequent* | `p → q`, `q` | `p` | ❌ **Invalid** |
| ❌ | *Fallacy of Antecedent* | `p → q`, `¬p` | `¬q` | ❌ **Invalid** |
| 🎓 | *Custom (Viva)* | `p→q`, `q→r`, `¬r` | `¬p` | ✅ **Valid** |

#### 🖥 Valid Argument Output

```text
Argument: Test Case 1 - Modus Ponens
Premises: p -> q,  p   |   Conclusion: q
------------------------------------------------------------------------
 p | q | p -> q | p | q | Status
------------------------------------------------------------------------
 T | T |   T    | T | T | <-- CRITICAL ROW (Conclusion T)
 T | F |   F    | T | F | -
 F | T |   T    | F | T | -
 F | F |   T    | F | F | -
Verdict: Valid
```

#### 🖥 Invalid Argument Output

```text
Argument: Test Case 4 - Fallacy of Affirming the Conclusion
Premises: p -> q,  q   |   Conclusion: p
------------------------------------------------------------------------
Verdict: False (Invalid)
Counterexample Row (All premises are T, but Conclusion is F):
  p = F,  q = T,  [p -> q] = T,  [q] = T,  Conclusion [p] = F  <-- COUNTEREXAMPLE
```

---

## 🕸 Question 2 — Graph Theory

### Part (a) — Bipartite Check & Fix *(20 marks)*

> **Goal:** Use BFS 2-colouring to check if Test Graph 1 is bipartite. If not, subdivide the odd-cycle edge.

#### 🔍 BFS 2-Colouring Flow

```mermaid
flowchart TD
    A([🎨 Start BFS]) --> B[Set all colors = -1]
    B --> C{Unvisited<br/>vertex?}
    C -->|No| Z([✅ BIPARTITE])
    C -->|Yes| D[Color start = 0<br/>Enqueue]
    D --> E{Queue<br/>empty?}
    E -->|Yes| C
    E -->|No| F[Pop u]
    F --> G{Neighbor v?}
    G -->|Unvisited| H[color[v] = 1 - color[u]<br/>Enqueue v]
    H --> G
    G -->|Same color| I([❌ NOT BIPARTITE<br/>odd cycle found])
    G -->|No more| E
```

#### 📊 Test Graph 1 — Before & After

<table>
<tr><th>❌ Before (Not Bipartite)</th><th>✅ After (Bipartite)</th></tr>
<tr><td>

```text
    A
   / \
  B   C
   \ /
    D
    |
    E
   / \
  F---G    ← TRIANGLE!
```

</td><td>

```text
    A
   / \
  B   C
   \ /
    D
    |
    E
   / \
  F   G
   \ /
    H     ← 4-cycle
```

</td></tr>
</table>

#### 🎯 Result Table

| Graph | Verdict | V₁ | V₂ |
|:---:|:---:|:---|:---|
| **Test Graph 1** | ❌ **NOT Bipartite** | *(triangle E–F–G)* | — |
| **Test Graph 1 (fixed)** | ✅ **Bipartite** | `{A, D, F, H}` | `{B, C, E, G}` |
| **Test Graph 2** | ✅ **Bipartite** | `{S1, S2, S3}` | `{C1, C2, C3, C4}` |

#### 🛠 Modification Applied

```cpp
removeUndirectedEdge(4, 6);        // Remove E-G
int hIdx = numVertices++;          // Add H (index 7)
setVertexLabel(hIdx, "H");
addUndirectedEdge(4, hIdx);        // Add E-H
addUndirectedEdge(hIdx, 6);        // Add H-G
```

---

### Part (b) — Hamiltonian Modification *(20 marks)*

> **Goal:** Find any Hamiltonian circuit/path. If no circuit exists, modify the graph (add F–C) so one exists.

#### 🔄 Backtracking Search

```mermaid
flowchart TD
    A([🚀 Start at vertex 0]) --> B{pos == n?}
    B -->|Yes| C{Edge back to<br/>start exists?}
    C -->|Yes| D([✅ CIRCUIT FOUND])
    C -->|No| E([❌ Try next])
    B -->|No| F{Try neighbor v}
    F --> G{Safe?<br/>adjacent + unused}
    G -->|No| F
    G -->|Yes| H[Add v to path]
    H --> I[Recurse pos+1]
    I -->|Success| D
    I -->|Fail| J[Backtrack]
    J --> F
```

#### 🎯 Result Table

| Check | Before Fix | After Fix (add F–C) |
|:---|:---:|:---:|
| **Hamiltonian Circuit** | ❌ NONE | ✅ `{A, B, D, E, H, G, F, C, A}` |
| **Hamiltonian Path** | ✅ `{B, A, C, D, E, H, G, F}` | ✅ (still exists) |
| **Bipartite** | ✅ Yes | ✅ **Still yes** |

#### 🩺 Why No Circuit Initially?

> 💡 **Diagnosis:** Edge **D–E** is a **bridge** — removing it disconnects `{A,B,C,D}` from `{E,F,G,H}`. Any Hamiltonian circuit must cross a bridge an even number of times, but a bridge can only be traversed twice in a cycle, which is impossible here. Additionally, **B** and **C** have degree 2, forcing the cycle `A–B–D–C–A` to close before reaching E, F, G, H.

> ✅ **Fix:** Adding **F–C** gives an escape route, breaking the premature closure. F is in V₁ and C is in V₂ → **bipartiteness preserved**.

---

### Part (c) — Kruskal's MST *(20 marks)*

> **Goal:** Assign weights, check connectivity, run Kruskal's algorithm with Union-Find.

#### 🔄 Kruskal Pipeline

```mermaid
flowchart TD
    A([📊 Weighted Graph]) --> B[Check connectivity<br/>via BFS]
    B -->|Disconnected| C[➕ Add bridge edge]
    C --> D
    B -->|Connected| D[📋 Extract all edges]
    D --> E[🔀 Sort by weight<br/>Bubble Sort]
    E --> F{More edges?}
    F -->|No| Z([✅ MST Done])
    F -->|Yes| G[Pop lightest edge u-v]
    G --> H{find u == find v?}
    H -->|Yes| I[❌ REJECT<br/>cycle]
    I --> F
    H -->|No| J[✅ ACCEPT<br/>union u,v]
    J --> K[Add to MST<br/>total += weight]
    K --> F
```

#### 📊 Test 1 — Graph 1 MST (Total Weight = **29**)

| Step | Edge | Weight | Decision |
|:---:|:---:|:---:|:---:|
| 1 | E–F | 2 | ✅ ACCEPTED |
| 2 | C–D | 3 | ✅ ACCEPTED |
| 3 | E–H | 3 | ✅ ACCEPTED |
| 4 | A–B | 4 | ✅ ACCEPTED |
| 5 | H–G | 4 | ✅ ACCEPTED |
| 6 | B–D | 5 | ✅ ACCEPTED |
| 7 | A–C | 6 | ❌ REJECTED *(cycle)* |
| 8 | F–G | 7 | ❌ REJECTED *(cycle)* |
| 9 | D–E | 8 | ✅ ACCEPTED |
| 10 | F–C | 9 | ❌ REJECTED *(cycle)* |

> 🏆 **Total MST Weight = 2 + 3 + 3 + 4 + 4 + 5 + 8 = 29**

#### 📊 Test 2 — Graph 2 MST (Total Weight = **21**)

```text
Connectivity Check: Graph has 2 connected component(s).
Modification: Adding bridge edge S2-C3 with weight 6 (preserves bipartite sets).
Re-check Connectivity: Graph now has 1 connected component.

Accepted: S2-C2 (1), S1-C1 (2), S3-C3 (3), S1-C2 (4), S3-C4 (5), S2-C3 (6)
Total MST Weight = 21
```

---

## 🧮 Algorithms

| Algorithm | Location | Time Complexity | Space |
|:---|:---:|:---:|:---:|
| **Shunting-Yard Parser** | Q1(a) | `O(n)` | `O(n)` |
| **AST Simplification** | Q1(a) | `O(n² · steps)` | `O(n)` |
| **Truth-Table Verify** | Q1(a) | `O(2ⁿ · n)` | `O(n)` |
| **BFS 2-Coloring** | Q2(a) | `O(V + E)` | `O(V)` |
| **Hamiltonian Backtracking** | Q2(b) | `O(n!)` | `O(n)` |
| **Kruskal + DSU** | Q2(c) | `O(E log E)` | `O(V)` |
| **Union-Find (α)** | Q2(c) | `O(α(n))` amortized | `O(V)` |

---

## 📸 Screenshots

> 📁 Place these images in `screenshots/` folder in the repo.

<table>
<tr>
<td align="center" width="50%">

**📐 Q1(a) — Simplification**

![Q1a Simplification](screenshots/q1a-simplify.png)

</td>
<td align="center" width="50%">

**🚫 Q1(a) — Rejection Tests**

![Q1a Rejections](screenshots/q1a-reject.png)

</td>
</tr>
<tr>
<td align="center">

**✅ Q1(b) — Valid Argument**

![Q1b Valid](screenshots/q1b-valid.png)

</td>
<td align="center">

**❌ Q1(b) — Invalid Argument**

![Q1b Invalid](screenshots/q1b-invalid.png)

</td>
</tr>
<tr>
<td align="center">

**🎨 Q2(a) — Bipartite Fix**

![Q2a Bipartite](screenshots/q2a-bipartite.png)

</td>
<td align="center">

**🔄 Q2(b) — Hamiltonian**

![Q2b Hamiltonian](screenshots/q2b-hamiltonian.png)

</td>
</tr>
<tr>
<td align="center" colspan="2">

**⚖ Q2(c) — Kruskal MST Trace**

![Q2c Kruskal](screenshots/q2c-kruskal.png)

</td>
</tr>
</table>

---

## 📊 Marks Distribution

```mermaid
pie title Total Marks Breakdown (120)
    "Q1(a) Simplification" : 30
    "Q1(b) Inference Rules" : 30
    "Q2(a) Bipartite" : 20
    "Q2(b) Hamiltonian" : 20
    "Q2(c) Kruskal MST" : 20
```

---

## 🗓 Project Timeline

```mermaid
gantt
    title Discrete Structures Project Schedule
    dateFormat  YYYY-MM-DD
    section Q1 Propositional Logic
    Input Validation & Tokenizer       :done, q1a1, 2026-09-15, 3d
    AST Parser (Shunting-Yard)         :done, q1a2, after q1a1, 4d
    13 Laws Implementation             :done, q1a3, after q1a2, 5d
    Truth-Table Verification           :done, q1a4, after q1a3, 2d
    9 Inference Rules + Tests          :done, q1b1, after q1a4, 4d
    section Q2 Graph Theory
    BFS Bipartite + Edge Fix           :done, q2a, 2026-10-10, 4d
    Hamiltonian Backtracking           :done, q2b, after q2a, 4d
    Kruskal + Union-Find               :done, q2c, after q2b, 4d
    section Wrap-Up
    Report + Screenshots               :done, rep, after q2c, 3d
    Viva Preparation                   :active, viva, after rep, 2d
```

---

## 📁 File Structure

```text
Discrete-Structures-Semester-Project/
│
├── 📄 Discrete_Structures_Project_Fall_2026.cpp    ← Main source (single file)
├── 📄 README.md                                    ← You are here
├── 📄 LICENSE                                      ← MIT
│
├── 📁 screenshots/
│   ├── 🖼 q1a-simplify.png
│   ├── 🖼 q1a-reject.png
│   ├── 🖼 q1b-valid.png
│   ├── 🖼 q1b-invalid.png
│   ├── 🖼 q2a-bipartite.png
│   ├── 🖼 q2b-hamiltonian.png
│   └── 🖼 q2c-kruskal.png
│
├── 📁 docs/
│   ├── 📄 Discrete_Structures_Semester_Project_Fall_2026.pdf   ← Problem spec
│   └── 📄 Discrete_Structures_Semester_Project_Report_Fall_2026.docx
│
└── 📁 demo/
    └── 🎞 demo.gif                                 ← Optional screen recording
```

---

## ⚙️ Complexity Analysis

### 🧮 Q1(a) — Logic Simplification

| Operation | Best | Average | Worst |
|:---|:---:|:---:|:---:|
| Tokenize | `O(n)` | `O(n)` | `O(n)` |
| Parse to AST | `O(n)` | `O(n)` | `O(n)` |
| Simplify (per law) | `O(1)` | `O(k)` | `O(n)` |
| **Full pipeline** | `O(n)` | `O(n·k)` | `O(n²)` |

### 🕸 Q2 — Graph Algorithms

| Algorithm | Time | Space | Notes |
|:---|:---:|:---:|:---|
| **BFS 2-color** | `O(V + E)` | `O(V)` | Full graph traversal |
| **Hamiltonian (backtrack)** | `O(V!)` | `O(V)` | NP-hard — exponential |
| **Kruskal** | `O(E log E)` | `O(V)` | Dominated by sort |

---

## 🛣 Roadmap

- [x] ✅ Q1(a) — Simplification engine (13 laws, truth-table verify)
- [x] ✅ Q1(b) — 9 inference rules + 6 test cases + custom argument
- [x] ✅ Q2(a) — BFS bipartite + edge subdivision fix
- [x] ✅ Q2(b) — Hamiltonian backtracking + F–C fix
- [x] ✅ Q2(c) — Kruskal MST on both graphs
- [x] ✅ Full report with screenshots
- [ ] 🚧 *(Future)* Add GUI using Qt / ImGui
- [ ] 🚧 *(Future)* Support for `xor (⊕)` operator
- [ ] 🚧 *(Future)* Minimal-form detection via Quine-McCluskey

---

## 🌟 Star History

<a href="https://star-history.com/#your-username/Discrete-Structures-Semester-Project&Date">
  <img src="https://api.star-history.com/svg?repos=your-username/Discrete-Structures-Semester-Project&type=Date" alt="Star History" />
</a>

> 🔧 Replace `your-username` with your actual GitHub username.

---

## 👨‍💻 Contributors

<a href="https://github.com/your-username/Discrete-Structures-Semester-Project/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=your-username/Discrete-Structures-Semester-Project" alt="Contributors" />
</a>

---

## 📜 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

```text
MIT License

Copyright (c) 2026 M Sameer & M Abd-ur-Rehman
FAST-NUCES Chiniot-Faisalabad

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software...
```

---

## 🙏 Acknowledgments

- **Ms. Saba Naseem** — Instructor, for the project spec and guidance
- **FAST-NUCES Chiniot-Faisalabad** — Course administration
- **Discrete Mathematics and Its Applications** (Rosen) — Reference textbook
- **Shields.io** — Badges · **Mermaid.js** — Diagrams · **GitHub** — Hosting

---

<div align="center">

### ⭐ If this project helped you, drop a star!

**Made with ❤️ in Pakistan** 🇵🇰

<sub>© 2026 M Sameer (25F-0657) & M Abd-ur-Rehman (25F-0528)</sub>

<a href="#-table-of-contents"><kbd>⬆ Back to Top</kbd></a>

</div>
