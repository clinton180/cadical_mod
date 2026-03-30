#pragma once
#include <cstdio>
#include <cstdint>
#include <vector>

namespace CaDiCaL {

struct exec_trace {
  FILE* fp = nullptr;
  uint64_t t = 0;

  void open(const char* path) {
    fp = std::fopen(path, "w");
  }
  void close() {
    if (fp) std::fclose(fp);
    fp = nullptr;
  }
  bool enabled() const { return fp != nullptr; }

  void emit_lit(const char* kind, int lit);
  void emit_clause(const char* kind, const std::vector<int>& cl);
  void emit_simple(const char* kind);
};

} // namespace CaDiCaL

