#pragma once
#include "tracer.hpp"
#include <cstdio>
#include <cstdint>
#include <vector>

namespace CaDiCaL {

class JSONLTracer : public Tracer {
  FILE *fp = nullptr;
  uint64_t t = 0;

  void emit_prefix (const char *kind) {
    std::fprintf(fp, "{\"t\":%llu,\"solver\":\"cadical\",\"kind\":\"%s\",\"data\":",
                 (unsigned long long) t++, kind);
  }

  static void emit_vec_int (FILE *fp, const std::vector<int> &v) {
    std::fputc('[', fp);
    for (size_t i = 0; i < v.size(); i++) {
      if (i) std::fputc(',', fp);
      std::fprintf(fp, "%d", v[i]);
    }
    std::fputc(']', fp);
  }

  static void emit_vec_i64 (FILE *fp, const std::vector<int64_t> &v) {
    std::fputc('[', fp);
    for (size_t i = 0; i < v.size(); i++) {
      if (i) std::fputc(',', fp);
      std::fprintf(fp, "%lld", (long long) v[i]);
    }
    std::fputc(']', fp);
  }

public:
  explicit JSONLTracer (const char *path) {
    fp = std::fopen(path, "w");
  }

  ~JSONLTracer () override {
    if (fp) std::fclose(fp);
  }

  bool ok () const { return fp != nullptr; }

  // --- Clause stream events (core of what you want) ---

  void add_original_clause (int64_t id, bool redundant,
                            const std::vector<int> &cl,
                            bool restored = false) override {
    if (!fp) return;
    emit_prefix("add_original_clause");
    std::fprintf(fp, "{\"id\":%lld,\"redundant\":%s,\"restored\":%s,\"cl\":",
                 (long long) id,
                 redundant ? "true" : "false",
                 restored ? "true" : "false");
    emit_vec_int(fp, cl);
    std::fprintf(fp, "}}\n");
  }

  void add_derived_clause (int64_t id, bool redundant, int witness,
                           const std::vector<int> &cl,
                           const std::vector<int64_t> &ants) override {
    if (!fp) return;
    emit_prefix("add_derived_clause");
    std::fprintf(fp, "{\"id\":%lld,\"redundant\":%s,\"witness\":%d,\"cl\":",
                 (long long) id, redundant ? "true" : "false", witness);
    emit_vec_int(fp, cl);
    std::fprintf(fp, ",\"ants\":");
    emit_vec_i64(fp, ants);
    std::fprintf(fp, "}}\n");
  }

  void delete_clause (int64_t id, bool redundant,
                      const std::vector<int> &cl) override {
    if (!fp) return;
    emit_prefix("delete_clause");
    std::fprintf(fp, "{\"id\":%lld,\"redundant\":%s,\"cl\":",
                 (long long) id, redundant ? "true" : "false");
    emit_vec_int(fp, cl);
    std::fprintf(fp, "}}\n");
  }

  void finalize_clause (int64_t id, const std::vector<int> &cl) override {
    if (!fp) return;
    emit_prefix("finalize_clause");
    std::fprintf(fp, "{\"id\":%lld,\"cl\":", (long long) id);
    emit_vec_int(fp, cl);
    std::fprintf(fp, "}}\n");
  }

  void begin_proof (int64_t first_derived_id) override {
    if (!fp) return;
    emit_prefix("begin_proof");
    std::fprintf(fp, "{\"first_derived_id\":%lld}}\n", (long long) first_derived_id);
  }

  void report_status (int status, int64_t empty_id) override {
    if (!fp) return;
    emit_prefix("report_status");
    std::fprintf(fp, "{\"status\":%d,\"empty_id\":%lld}}\n",
                 status, (long long) empty_id);
  }

  void conclude_sat (const std::vector<int> &model) override {
    if (!fp) return;
    emit_prefix("conclude_sat");
    std::fprintf(fp, "{\"model\":");
    emit_vec_int(fp, model);
    std::fprintf(fp, "}}\n");
  }

  void conclude_unsat (ConclusionType tpe,
                       const std::vector<int64_t> &ids) override {
    if (!fp) return;
    emit_prefix("conclude_unsat");
    std::fprintf(fp, "{\"type\":%d,\"ids\":", (int) tpe);
    emit_vec_i64(fp, ids);
    std::fprintf(fp, "}}\n");
  }

  void conclude_unknown (const std::vector<int> &trail) override {
    if (!fp) return;
    emit_prefix("conclude_unknown");
    std::fprintf(fp, "{\"trail\":");
    emit_vec_int(fp, trail);
    std::fprintf(fp, "}}\n");
  }
};

} // namespace CaDiCaL

