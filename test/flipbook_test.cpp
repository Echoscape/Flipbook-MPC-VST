// flipbook_test.cpp - loads the built Flipbook the way an MPC does: turns its values, plays its transport, taps its pages, saves and loads a project.
//   g++ -std=c++17 -O1 -I../mpc/framework flipbook_test.cpp -ldl -lpthread -o t && ./t flipbook.so out.json [folder for page states]
#include "mpc_vst2_abi.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
#include <map>
#include <string>
#include <thread>
#include <vector>
static VstTimeInfo now; static int bad = 0; static void check(bool ok, const char* w) { std::printf("%s  %s\n", ok ? "ok  " : "FAIL", w); bad += !ok; }
static VstIntPtr host(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) { if (op == audioMasterVersion) return 2400; if (op == audioMasterGetTime) return (VstIntPtr)&now; return 0; }
struct Plug {
    AEffect* e; std::map<std::string, int> at; std::vector<float> L = std::vector<float>(128), R = L; double level = 0; bool sane = true;
    explicit Plug(AEffect* (*entry)(audioMasterCallback)) { e = entry(host); e->dispatcher(e, effOpen, 0, 0, nullptr, 0); e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, 44100); e->dispatcher(e, effSetBlockSize, 0, 128, nullptr, 0); e->dispatcher(e, effMainsChanged, 0, 1, nullptr, 0);
        for (int i = 0; i < e->numParams; ++i) { char b[256] = {}; e->dispatcher(e, effGetParamName, i, 0, b, 0); at[b] = i; } }
    ~Plug() { e->dispatcher(e, effMainsChanged, 0, 0, nullptr, 0); e->dispatcher(e, effClose, 0, 0, nullptr, 0); }
    void run(double sec, bool play) { level = 0; for (int b = 0; b < sec * 44100 / 128; ++b) { now.sampleRate = 44100; now.tempo = 92; now.flags = kVstTempoValid | kVstPpqPosValid | (play ? kVstTransportPlaying : 0); float* o[2] = {L.data(), R.data()}; float* in[2] = {nullptr, nullptr};
        e->processReplacing(e, in, o, 128); for (float x : L) { sane &= std::isfinite(x); level += x * x; } if (play) now.ppqPos += 128 / 44100.0 * 92 / 60; std::this_thread::sleep_for(std::chrono::microseconds(2600)); } }
    float get(const std::string& n) { return e->getParameter(e, at.at(n)); }
    std::string text(const std::string& n) { char b[256] = {}; e->dispatcher(e, effGetParamDisplay, at.at(n), 0, b, 0); return b; }
    void set(const std::string& n, float v) { e->setParameter(e, at.at(n), v); }
    void tap(const std::string& n, int k, int count) { set(n, (float)k / (float)(count - 1)); run(.05, false); set(n, 0); run(.45, false); }
    std::string steps() { std::string s; for (int i = 1; i <= 16; ++i) s += std::to_string((int)std::lround(get("Step Chop " + std::to_string(i)) * 128)) + " "; return s; }
    void shot(const char* dir, const char* name) { if (!dir) return; FILE* f = std::fopen((std::string(dir) + "/" + name + ".json").c_str(), "w"); std::fprintf(f, "{\"params\": ["); for (int i = 0; i < e->numParams; ++i) { char a[256] = {}, d[256] = {}, l[256] = {}; e->dispatcher(e, effGetParamName, i, 0, a, 0); e->dispatcher(e, effGetParamDisplay, i, 0, d, 0); e->dispatcher(e, effGetParamLabel, i, 0, l, 0); std::fprintf(f, "%s{\"index\": %d, \"name\": \"%s\", \"display\": \"%s\", \"label\": \"%s\", \"default\": %.7f}", i ? ",\n" : "", i, a, d, l, e->getParameter(e, i)); } std::fprintf(f, "]}\n"); std::fclose(f); }
};
int main(int argc, char** argv)
{
    void* so = dlopen(argv[1], RTLD_NOW); if (!so) { std::puts(dlerror()); return 2; } auto entry = (AEffect * (*)(audioMasterCallback)) dlsym(so, "VSTPluginMain"); const char* dir = argc > 2 ? argv[2] : nullptr;
    std::vector<uint8_t> project; std::string kept, keptName;
    { Plug p(entry); char n[256] = {}; p.e->dispatcher(p.e, effGetEffectName, 0, 0, n, 0); check(!std::strcmp(n, "Flipbook") && p.e->uniqueID == (('E' << 24) | ('c' << 16) | ('F' << 8) | 'b'), "it has its own name and number"); p.run(1, false);
      check(p.level < 1e-6, "silent until the MPC plays"); check(p.text("Recipe") != "Off", "a new track starts with a recipe"); const std::string first = p.steps(); p.run(2.6, true); check(p.level > 1, "the recipe plays when the MPC plays"); p.shot(dir, "recipes"); p.run(.6, false); p.run(.3, false); check(p.level < 1e-3, "and stops when it stops");
      p.tap("Pack Tap", 7, 22); p.tap("Row Tap", 3, 6); check(p.steps() != first && std::lround(p.get("Row Lit") * 5) == 3 && std::lround(p.get("Pack Lit") * 21) == 7, "another pack and recipe rearrange the steps");
      const std::string before = p.steps(); p.tap("Do Tap", 4, 27); const std::string sur = p.text("Recipe"); p.tap("Do Tap", 5, 27); check(p.text("Recipe") != "Off" && (p.text("Recipe") != sur || p.steps() != before), "Surprise Me and Any Pack pick others"); p.tap("Do Tap", 2, 27); p.tap("Do Tap", 2, 27); check(p.steps() == before, "Back returns to the one before");
      p.set("Step Tool", 1.f / 3); p.run(.1, false); int s = 1; while (s < 16 && p.get("Step Chop " + std::to_string(s)) == 0) ++s; const int m = (int)std::lround(p.get("Step Mark " + std::to_string(s)) * 15); p.tap("Step Tap", s, 17); check((int)std::lround(p.get("Step Mark " + std::to_string(s)) * 15) != m, "a step can be changed by hand"); p.run(1.2, true); p.shot(dir, "steps"); p.run(.4, false);
      kept = p.steps(); keptName = p.text("Recipe"); void* d = nullptr; const VstIntPtr k = p.e->dispatcher(p.e, effGetChunk, 0, 0, &d, 0); project.assign((uint8_t*)d, (uint8_t*)d + k); check(k > 0, "a project can be saved"); check(p.sane, "the sound never breaks"); }
    { Plug p(entry); p.run(.3, false); p.e->dispatcher(p.e, effSetChunk, 0, (VstIntPtr)project.size(), project.data(), 0); p.run(1.5, false); check(p.steps() == kept && p.text("Recipe") == keptName, "and comes back as it was"); p.tap("Do Tap", 6, 27); check(p.text("Recipe") == "Off", "No Recipe switches it off"); }
    std::printf(bad ? "%d FAILED\n" : "all passed\n", bad); return bad != 0;
}
