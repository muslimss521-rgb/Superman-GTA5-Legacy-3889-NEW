// Звук: WAV-файлы из папки [Sound] Folder рядом с SuperHeroV.asi.
// Проигрываются через Windows MCI, поэтому несколько звуков могут звучать одновременно.
// Если файла нет — звук просто молчит.

#include "common.h"
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

static std::string g_dir;
static std::map<std::string, bool> g_opened;   // alias -> открыт
static std::map<std::string, bool> g_looping;  // alias -> играет по кругу
static int g_oneShotSlot = 0;

void SoundInit(HMODULE module)
{
    char path[MAX_PATH] = {};
    GetModuleFileNameA(module, path, MAX_PATH);
    std::string p = path;
    size_t s = p.find_last_of("\\/");
    g_dir = (s == std::string::npos) ? "" : p.substr(0, s + 1);
}

static std::string FilePath(const char* name)
{
    return g_dir + cfg.sndFolder + "\\" + name + ".wav";
}

static bool Exists(const std::string& f)
{
    DWORD a = GetFileAttributesA(f.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static void Mci(const std::string& cmd) { mciSendStringA(cmd.c_str(), nullptr, 0, nullptr); }

static bool OpenAlias(const std::string& alias, const char* name)
{
    if (g_opened[alias]) return true;
    std::string f = FilePath(name);
    if (!Exists(f)) return false;
    // mpegvideo умеет громкость и повтор
    Mci("open \"" + f + "\" type mpegvideo alias " + alias);
    g_opened[alias] = true;
    return true;
}

static std::map<std::string, int> g_vol;

static void SetVolume(const std::string& alias, float v)
{
    int vol = (int)(Clamp(v, 0.0f, 1.0f) * 1000.0f);
    auto it = g_vol.find(alias);
    if (it != g_vol.end() && abs(it->second - vol) < 20) return; // не дёргаем MCI каждый кадр
    g_vol[alias] = vol;
    Mci("setaudio " + alias + " volume to " + std::to_string(vol));
}

void Sfx(const char* name, float volume)
{
    if (!cfg.sndEnabled) return;
    // Несколько слотов, чтобы одинаковые звуки могли накладываться
    std::string alias = std::string("shv_") + name + "_" + std::to_string(g_oneShotSlot);
    g_oneShotSlot = (g_oneShotSlot + 1) % 3;
    if (!OpenAlias(alias, name)) return;
    SetVolume(alias, volume * cfg.sndEffect * cfg.sndMaster);
    Mci("play " + alias + " from 0");
}

void SfxLoop(const char* name, bool on, float volume)
{
    std::string alias = std::string("shvloop_") + name;
    if (!on || !cfg.sndEnabled)
    {
        if (g_looping[alias]) { Mci("stop " + alias); g_looping[alias] = false; }
        return;
    }
    if (!OpenAlias(alias, name)) return;
    SetVolume(alias, volume * cfg.sndMaster);
    if (!g_looping[alias])
    {
        Mci("play " + alias + " from 0 repeat");
        g_looping[alias] = true;
    }
}

void SoundStopAll()
{
    for (auto& kv : g_looping)
        if (kv.second) { Mci("stop " + kv.first); kv.second = false; }
}
