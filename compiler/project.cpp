#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ---------- Structures ----------
struct Quadruple {
    string op, arg1, arg2, res;
};

// ---------- Lexical Analysis ----------
vector<pair<string,int>> lexicalAnalyzer(const string &expr) {
    vector<pair<string,int>> tokens;
    string token;
    int count = 1;

    for (int i = 0; i < expr.size(); i++) {
        char c = expr[i];
        if (c == ' ') continue;

        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
            token += c;
        else {
            if (!token.empty()) {
                tokens.push_back({token, count++});
                token.clear();
            }
            tokens.push_back({string(1, c), count++});
        }
    }

    if (!token.empty()) tokens.push_back({token, count++});
    return tokens;
}

// ---------- Syntax Analysis ----------
void syntaxAnalyzer(const vector<pair<string,int>> &tokens) {
    cout << "\n[Syntax Analyzer] Parse Tree Simulation:\n";
    cout << tokens[0].first << " = ";
    for (int i = 2; i < tokens.size(); i++)
        cout << tokens[i].first << " ";
    cout << "\n";
}

// ---------- Semantic Analysis ----------
vector<string> semanticAnalyzer(const vector<pair<string,int>> &tokens) {
    cout << "\n[Semantic Analyzer] Type Checking / Conversion:\n";
    vector<string> semTokens;
    for (int i = 0; i < tokens.size(); i++) {
        string val = tokens[i].first;
        if (val[0] >= '0' && val[0] <= '9') val = "inttofloat(" + val + ")";
        semTokens.push_back(val);
        cout << val << " ";
    }
    cout << "\n";
    return semTokens;
}

// ---------- Intermediate Code ----------
vector<Quadruple> intermediateCode(const vector<pair<string,int>> &tokens) {
    cout << "\n[Intermediate Code Generator] 3-Address Code:\n";
    vector<Quadruple> quads;
    int tempCount = 1;

    string t1 = "t" + to_string(tempCount++);
    string t2 = "t" + to_string(tempCount++);
    string t3 = "t" + to_string(tempCount++);

    // assumes input: a = b + c * d
    quads.push_back({ "*", tokens[4].first, tokens[5].first, t1 });
    quads.push_back({ "+", tokens[2].first, t1, t2 });
    quads.push_back({ "=", t2, "-", tokens[0].first });

    for (int i = 0; i < quads.size(); i++) {
        Quadruple q = quads[i];
        cout << q.res << " = ";
        if (q.op != "=") cout << q.arg1 << " " << q.op << " " << q.arg2 << "\n";
        else cout << q.arg1 << "\n";
    }
    return quads;
}

// ---------- Code Optimizer ----------
vector<Quadruple> codeOptimizer(const vector<Quadruple>& quads) {
    cout << "\n[Code Optimizer] Optimized 3-Address Code:\n";
    vector<Quadruple> opt = quads;
    for (int i = 0; i < opt.size(); i++) {
        if (opt[i].arg2.find("inttofloat") != string::npos)
            opt[i].arg2 = "60.0";
    }
    for (int i = 0; i < opt.size(); i++)
        cout << opt[i].res << " = " << opt[i].arg1 << " " << opt[i].op << " " << opt[i].arg2 << "\n";
    return opt;
}

// ---------- Code Generator ----------
void codeGenerator(const vector<Quadruple>& quads) {
    cout << "\n[Code Generator] Assembly-like Output:\n";
    for (int i = 0; i < quads.size(); i++) {
        Quadruple q = quads[i];
        if (q.op == "*") cout << "MULF R2, R2, #" << q.arg2 << "\n";
        else if (q.op == "+") cout << "ADDF R1, R1, R2\n";
        else if (q.op == "=") cout << "STF " << q.res << ", R1\n";
    }
}

// ---------- Main ----------
int main() {
    cout << "=== Mini Compiler Simulation (C++) ===\n";
    cout << "Enter an arithmetic expression (e.g., position = initial + rate * 60): ";
    string expr;
    getline(cin, expr);

    // Phase 1: Lexical Analysis
    vector<pair<string,int>> tokens = lexicalAnalyzer(expr);
    cout << "\n[Lexical Analyzer] Tokens:\n";
    for (int i = 0; i < tokens.size(); i++)
        cout << "<" << tokens[i].first << "," << tokens[i].second << "> ";
    cout << "\n";

    // Phase 2: Syntax Analysis
    syntaxAnalyzer(tokens);

    // Phase 3: Semantic Analysis
    vector<string> semTokens = semanticAnalyzer(tokens);

    // Phase 4: Intermediate Code
    vector<Quadruple> quads = intermediateCode(tokens);

    // Phase 5: Code Optimizer
    vector<Quadruple> optimized = codeOptimizer(quads);

    // Phase 6: Code Generator
    codeGenerator(optimized);

    cout << "\n=== Compilation Simulation Finished ===\n";
    return 0;
}
