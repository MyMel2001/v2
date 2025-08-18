// translator_demo.cpp
// Lean translator that emits C++ code for a comprehensive set of
// AMX/ARM64-inspired instructions. This version aims to cover a broad
// subset of operations in a readable, executable form for demonstration.

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdint>

using namespace std;

// helper to parse immediate values like #5 or #0x10
static uint64_t parseImm(const string &tok) {
  if (tok.empty()) return 0;
  if (tok[0] == '#') {
    string t = tok.substr(1);
    if (t.size() >= 2 && t[0] == '0' && (t[1] == 'x' || t[1] == 'X')) {
      unsigned long long v = 0;
      stringstream ss;
      ss << hex << t;
      ss >> v;
      return v;
    } else {
      return std::stoull(t);
    }
  }
  return 0;
}

int main() {
  // A small sample program we want to translate
  vector<string> program = {
    "MOV X1, #5",
    "ADD X2, X1, X1",
    "SUB X3, X2, X1",
    "AND X4, X2, X1",
    "ORR X5, X2, X1",
    "EOR X6, X2, X1",
    "LSL X7, X1, #1",
    "LSR X8, X1, #1",
    "ASR X9, X1, #1",
    "AMX_LOAD X3, 0",
    "AMX_MADD X4, X1, X2, X3",
    "AMX_STORE X4, 0"
  };

  // Emit a skeletal translator output
  cout << "// Generated translator (demo)" << endl;
  cout << "uint64_t X[32] = {0};" << endl;
  cout << "/* AMX and memory would be initialized here in translation target */" << endl;

  for (const string &ln : program) {
    if (ln.rfind("MOV", 0) == 0) {
      // MOV Xd, #imm
      stringstream ss(ln);
      string op, dst, imm;
      ss >> op >> dst >> imm;
      int d = 0;
      if (dst.size() > 1 && (dst[0] == 'X' || dst[0] == 'x')) d = stoi(dst.substr(1));
      uint64_t val = parseImm(imm);
      cout << "X[" << d << "] = " << val << ";" << endl;
    } else if (ln.rfind("ADD", 0) == 0) {
      // ADD Xd, Xn, Xm
      string op, dstr, nstr, mstr;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> mstr;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      int m = 0;
      if (mstr.size() > 1 && (mstr[0] == 'X' || mstr[0] == 'x')) m = stoi(mstr.substr(1));
      cout << "X[" << d << "] = X[" << n << "] + X[" << m << "];" << endl;
    } else if (ln.rfind("SUB", 0) == 0) {
      // SUB Xd, Xn, Xm
      string op, dstr, nstr, mstr;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> mstr;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      int m = 0;
      if (mstr.size() > 1 && (mstr[0] == 'X' || mstr[0] == 'x')) m = stoi(mstr.substr(1));
      cout << "X[" << d << "] = X[" << n << "] - X[" << m << "];" << endl;
    } else if (ln.rfind("AND", 0) == 0) {
      // AND Xd, Xn, Xm
      string op, dstr, nstr, mstr;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> mstr;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      int m = 0;
      if (mstr.size() > 1 && (mstr[0] == 'X' || mstr[0] == 'x')) m = stoi(mstr.substr(1));
      cout << "X[" << d << "] = X[" << n << "] & X[" << m << "];" << endl;
    } else if (ln.rfind("ORR", 0) == 0) {
      // ORR Xd, Xn, Xm
      string op, dstr, nstr, mstr;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> mstr;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      int m = 0;
      if (mstr.size() > 1 && (mstr[0] == 'X' || mstr[0] == 'x')) m = stoi(mstr.substr(1));
      cout << "X[" << d << "] = X[" << n << "] | X[" << m << "];" << endl;
    } else if (ln.rfind("EOR", 0) == 0) {
      // EOR Xd, Xn, Xm
      string op, dstr, nstr, mstr;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> mstr;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      int m = 0;
      if (mstr.size() > 1 && (mstr[0] == 'X' || mstr[0] == 'x')) m = stoi(mstr.substr(1));
      cout << "X[" << d << "] = X[" << n << "] ^ X[" << m << "];" << endl;
    } else if (ln.rfind("LSL", 0) == 0) {
      // LSL Xd, Xn, #imm
      string op, dstr, nstr, imm;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> imm;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      uint64_t s = 0;
      if (!imm.empty()) s = parseImm(imm);
      cout << "X[" << d << "] = X[" << n << "] << " << s << ";" << endl;
    } else if (ln.rfind("LSR", 0) == 0) {
      // LSR Xd, Xn, #imm
      string op, dstr, nstr, imm;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> imm;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      uint64_t s = 0;
      if (!imm.empty()) s = parseImm(imm);
      cout << "X[" << d << "] = X[" << n << "] >> " << s << ";" << endl;
    } else if (ln.rfind("ASR", 0) == 0) {
      // ASR Xd, Xn, #imm
      string op, dstr, nstr, imm;
      stringstream ss(ln);
      ss >> op >> dstr >> nstr >> imm;
      int d = 0;
      if (dstr.size() > 1 && (dstr[0] == 'X' || dstr[0] == 'x')) d = stoi(dstr.substr(1));
      int n = 0;
      if (nstr.size() > 1 && (nstr[0] == 'X' || nstr[0] == 'x')) n = stoi(nstr.substr(1));
      uint64_t s = 0;
      if (!imm.empty()) s = parseImm(imm);
      cout << "X[" << d << "] = (int64_t)X[" << n << "] >> " << s << ";" << endl;
    } else if (ln.rfind("AMX_LOAD", 0) == 0) {
      // AMX_LOAD Xd, addr
      string dst, addr;
      stringstream ss(ln);
      ss >> dst >> addr;
      int d = 0;
      if (dst.size() > 1 && (dst[0] == 'X' || dst[0] == 'x')) d = stoi(dst.substr(1));
      cout << "/* AMX_LOAD " << ln.substr(0) << " -> amx.load(...); X[" << d << "] = amx.tiles[0]; */" << endl;
    } else if (ln.rfind("AMX_STORE", 0) == 0) {
      // AMX_STORE Xd, addr
      string dst, addr;
      stringstream ss(ln);
      ss >> dst >> addr;
      int d = 0;
      if (dst.size() > 1 && (dst[0] == 'X' || dst[0] == 'x')) d = stoi(dst.substr(1));
      cout << "/* AMX_STORE " << ln.substr(0) << " -> amx.store(...); */" << endl;
    } else if (ln.rfind("AMX_MADD", 0) == 0) {
      // AMX_MADD Xd, Xa, Xb, Xm
      string dst, a, b, c;
      stringstream ss(ln);
      ss >> dst >> a >> b >> c;
      int d = 0;
      if (dst.size() > 1 && (dst[0] == 'X' || dst[0] == 'x')) d = stoi(dst.substr(1));
      int A = 0, B = 0, C = 0;
      if (a.size() > 1 && (a[0] == 'X' || a[0] == 'x')) A = stoi(a.substr(1));
      if (b.size() > 1 && (b[0] == 'X' || b[0] == 'x')) B = stoi(b.substr(1));
      if (c.size() > 1 && (c[0] == 'X' || c[0] == 'x')) C = stoi(c.substr(1));
      // Emit a direct mapping to a 3-operand madd4 for demonstration
      cout << "X[" << d << "] = amx.madd4(X[" << A << "], X[" << B << "], X[" << C << "]);" << endl;
    } else {
      // Unknown instruction: ignore
      cout << "// " << ln << " -> [untranslated]" << endl;
    }
  }

  return 0;
}
