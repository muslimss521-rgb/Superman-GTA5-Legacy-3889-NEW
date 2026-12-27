#include "core/runtime.h"
#include "main.h"
#include "enums.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

// Вызовы проходят через настоящие inline-обёртки SDK и nativePush64.
// Подменяются только внешние точки входа ScriptHookV и Win32.
using namespace superman;
using S = FlightState;
namespace {
int checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expr); std::abort(); } } while (false)
bool near(float a, float b, float eps = 0.0005f) { return std::abs(a - b) < eps; }
Vector3 xyz(float x, float y, float z) { return {x, 0, y, 0, z, 0}; }

struct Probe {
    int status = 2;
    bool hit = false;
    Vector3 point{}, normal{};
    int reads = 0, target = 0, wait = 0;
    bool vision = false, consumed = false;
};
struct Fake {
    bool invincible = false, frozen = false;
    int flames = 0, engineOff = 0;
    bool keys[256]{};
    bool jumping = false;
    bool resetOnTurn = false, resetOnPose = false;
    bool air = true, gravity = true, ragdoll = true, focus = true, dead = false;
    bool vehicle = false, control = true, collision = true, invalid = false;
    bool freeFall = false, falling = false, wet = false, submerged = false, surface = false;
    bool duckEdge = false, duckBlocked = false;
    bool superReady = true, core = true, activated = false, playing = false, shaking = false;
    int player = 1, chute = -1, clears = 0, moves = 0, starts = 0, plays = 0, stops = 0;
    int freezeCalls = 0, disabled = 0, flags = 0, dust = 0, flashes = 0, booms = 0;
    int takeoffDust = 0, audioStarts = 0, windStarts = 0;
    std::string shakeName;
    Vector3 scripted{};
    std::array<BOOL,8> proofs{};
    bool blastGuard = false, proofRead = true, legIK = true, contact = false;
    int proofWrites = 0;
    float camLag = 0, lookX = 0, stickX = 0, stickY = 0;
    bool rawOnly = true, sprint = false, up = false, up268 = false, stuck = false;
    int headingWrites = 0, viewMode = 1;
    int bag = 0;
    int camera = 0, released = 0, stoppedTrail = 0;
    float height = 50.0f, phase = -1.0f, duration = 2.0f, fov = 0.0f, shake = 0.0f;
    float playback = 0.0f, blend = 0;
    DWORD ms = 0;
    std::wstring modulePath = L"C:\\Игры\\GTA V\\Superman.asi";
    std::map<std::wstring, std::wstring> values;
    std::string clip;
    Vector3 position = xyz(0, 0, 50), cameraRot{}, velocity{}, rotation{};
    std::vector<Probe> rays;
    std::vector<float> heights;
    std::vector<int> pushed;
    std::string order;
} sim;

struct LaserSim {
    bool active = false, armed = false, paused = false, swimming = false;
    bool eyeless = false, headless = false, sweep = false, sky = false, blockedWave = false;
    bool human = false, fatal = false;
    int hidden = 0;
    std::map<int,Vector3> joints;
    bool rifleReady = false;
    std::map<Hash,int> typed;
    int dents = 0;
    Hash weapon = 0;
    int tyres = 0;
    int bullets = 0, power = 0, requests = 0;
    int unsafeModelReads = 0, targetModelReads = 0;
    int target = 3, blocked = 0, menu = 0, delay = 0, status = 2, model = 42;
    int mission = -1, member = -1, passenger = -1, bones = 0, cameraReads = 0;
    int eyes = 0, looks = 0;
    int shots = 0, rays = 0, areas = 0, triangles = 0, lights = 0, enumeration = 0;
    int ignitions = 0, explosions = 0, ragdolls = 0, playing = 0, warnings = 0;
    float distance = 20, heading = 0;
    std::map<int,int> damage, actions;
    std::map<int,float> engine;
    std::vector<Vector3> samples, endpoints;
} hv;
UINT64 hash;
std::array<UINT64, 32> args;
std::size_t nArgs;
alignas(16) UINT64 answer[4];
template<class T> T arg(int i) {
    T v{};
    std::memcpy(&v, &args[i], sizeof(v));
    return v;
}
template<class T> PUINT64 ret(T v) {
    std::memcpy(answer, &v, sizeof(v));
    return answer;
}
float f(int i) { return arg<float>(i); }
int num(int i) { return arg<int>(i); }
std::string str(int i) { return arg<const char*>(i); }
Vector3 triple(int i) { return xyz(f(i), f(i+1), f(i+2)); }
} // namespace

short GetAsyncKeyState(int key) { return sim.keys[key] ? static_cast<short>(-32768) : 0; }
DWORD GetCurrentProcessId() { return 77; }
HWND GetForegroundWindow() { return nullptr; }
DWORD GetWindowThreadProcessId(HWND, DWORD* process) { *process = sim.focus ? 77 : 78; return 1; }
DWORD GetModuleFileNameW(HMODULE, wchar_t* dst, DWORD size) {
    return static_cast<DWORD>(sim.modulePath.copy(dst, size));
}
DWORD GetPrivateProfileStringW(const wchar_t* section, const wchar_t* key,
                              const wchar_t*, wchar_t* dst, DWORD size, const wchar_t* path) {
    CHECK(std::wstring(path) == L"C:\\Игры\\GTA V\\Superman.ini");
    const auto& value = sim.values[std::wstring(section) + L"." + key];
    return static_cast<DWORD>(value.copy(dst, size - 1));
}
void OutputDebugStringW(const wchar_t*) { ++hv.warnings; }
DWORD GetPrivateProfileSectionNamesW(wchar_t* out, DWORD size, const wchar_t*) {
    const std::wstring name = L"HeatVision.Eyes.0x0000002A";
    return static_cast<DWORD>(name.copy(out,size-2)+1);
}
void scriptWait(DWORD) { std::abort(); }
int worldGetAllVehicles(int* a, int) { ++hv.enumeration; a[0] = 2; a[1] = 20; return 2; }
int worldGetAllPeds(int* a, int) { ++hv.enumeration; if (hv.active) { a[0]=1; a[1]=3; a[2]=5; a[3]=6; return 4; } a[0] = 1; a[1] = 3; return 2; }
int worldGetAllObjects(int* a, int) { ++hv.enumeration; a[0] = 4; return 1; }
void nativeInit(UINT64 h) { hash = h; nArgs = 0; }
void nativePush64(UINT64 v) { args.at(nArgs++) = v; }
PUINT64 nativeCall() {
    std::memset(answer, 0, sizeof(answer));
    switch (hash) {
    case 0xB721981B2B939E07ULL: return ret(int(sim.invincible));
    case 0x239528EACDC3E7DEULL: sim.invincible = num(1) != 0; break;
    case 0xFCDFF7B72D23A1ACULL: return ret(int(!hv.blockedWave));
    case 0x428CA6DBD1094446ULL: CHECK(num(0)!=sim.player); sim.frozen = num(1)!=0; break;
    case 0x2497C4717C8B881EULL: CHECK(!num(1)); ++sim.engineOff; break;
    case 0xD80958FC74E988A6ULL: /* PLAYER_PED_ID */ return ret(sim.player);
    case 0x9F47B058362C84B5ULL: /* GET_ENTITY_MODEL */
        if (hv.active && num(0) != sim.player) {
            ++hv.targetModelReads;
            if (num(0) == 4 || num(0) >= 70) ++hv.unsafeModelReads;
        }
        return ret(hv.model);
    case 0x7239B21A38F536BAULL: /* DOES_ENTITY_EXIST */ return ret(int(num(0) > 0));
    case 0x49C32D60007AFA47ULL: /* IS_PLAYER_CONTROL_ON */ return ret(int(sim.control));
    case 0x997ABD671D25CA0BULL: /* IS_PED_IN_ANY_VEHICLE */ return ret(int(sim.vehicle || num(0) == hv.passenger));
    case 0x5F9532F3B5CC2551ULL: /* IS_ENTITY_DEAD */ return ret(int(sim.dead || (hv.fatal && num(0)==3)));
    case 0xB980061DA992779DULL: return ret(int(hv.human));
    case 0x47D6F43D77935C75ULL: return ret(1);
    case 0x12534C348C6CB68BULL: return ret(int(num(0)==sim.player));
    case 0xE135A9FF3F5D05D8ULL: CHECK(num(0)==3 && hv.fatal); ++hv.hidden; break;
    case 0x01FEE67DB37F59B2ULL: /* IS_PED_ON_FOOT */ return ret(int(!hv.swimming && !sim.submerged));
    case 0xCEDABC5900A0BF97ULL: return ret(int(sim.jumping));
    case 0xFB92A102F1C4DFA3ULL: return ret(int(sim.falling));
    case 0xCFB0A0D8EDD145A3ULL: return ret(int(sim.wet));
    case 0xC024869A53992F34ULL: return ret(int(sim.submerged));
    case 0xF6829842C06AE524ULL:
        *arg<float*>(3) = sim.position.z - 1.f;
        return ret(int(sim.surface));
    case 0x886E37EC497200B6ULL: /* IS_ENTITY_IN_AIR */ return ret(int(sim.air));
    case 0x128F79EDCECE4FD5ULL: /* CAN_PED_RAGDOLL */ return ret(int(sim.ragdoll));
    case 0xB128377056A54E2AULL: /* SET_PED_CAN_RAGDOLL */ sim.ragdoll = num(1); break;
    case 0x1DD55701034110E5ULL: /* GET_ENTITY_HEIGHT_ABOVE_GROUND */ return ret(sim.height);
    case 0x15C40837039FFAF7ULL: /* GET_FRAME_TIME */ return ret(0.016f);
    case 0x9CD27B0045628463ULL: /* GET_GAME_TIMER */ return ret(sim.ms);
    case 0x7EE53118C892B513ULL: return ret(int(num(1)==108 && sim.blastGuard));
    case 0x1913FE4CBF41C463ULL:
        if (num(1)==108) sim.blastGuard = num(2) != 0;
        break;
    case 0x73518ECE2485412BULL: sim.legIK = num(1) != 0; if (sim.resetOnPose) sim.velocity = {}; break;
    case 0x8BAD02F0368D9E14ULL: return ret(int(sim.contact));
    case 0xE465D4AB7CA6AE72ULL: return ret(xyz(-1,0,0));
    case 0xBE8CD9BE829BBEBFULL:
        CHECK(nArgs == 9);
        for (int i=0;i<8;++i) *arg<BOOL*>(i+1) = sim.proofs[i];
        return ret(int(sim.proofRead));
    case 0xFAEE099C6F890BB8ULL:
        CHECK(nArgs == 9);
        ++sim.proofWrites;
        for (int i=0;i<8;++i) sim.proofs[i] = num(i+1);
        break;
    case 0xC6D3D26810C8E0F9ULL: return ret(1);
    case 0x8D4D46230B2C353AULL: return ret(sim.viewMode);
    case 0xEC3C9B8D5327B563ULL:
        if (num(1) == 1) return ret(sim.lookX);
        if (sim.rawOnly) return ret(0.f);
        [[fallthrough]];
    case 0x11E65974A982637CULL:
        return ret(num(1)==30 ? sim.stickX : num(1)==31 ? sim.stickY : 0.f);
    case 0xF3A21BCD95725A4AULL:
        if (sim.rawOnly) return ret(0);
        [[fallthrough]];
    case 0xE2587F8CBBD87B1DULL:
        return ret(int((num(1)==21 && sim.sprint) || (num(1)==32 && sim.up) || (num(1)==268 && sim.up268)));
    case 0xB4EC2312F4E5B1F1ULL:
        CHECK(std::isfinite(f(0)));
        sim.cameraRot.z = std::remainder(sim.rotation.z+f(0),360.f);
        ++sim.headingWrites;
        break;
    case 0x837765A25378F0BBULL: /* GET_GAMEPLAY_CAM_ROT */ CHECK(num(0) == 2); return ret(sim.cameraRot);
    case 0xAFBD61CC738D9EB9ULL: /* GET_ENTITY_ROTATION */ return ret(sim.rotation);
    case 0x8524A8B0171D5E07ULL: /* SET_ENTITY_ROTATION */ CHECK(num(4) == 2 && num(5)); sim.rotation = triple(1); if (sim.resetOnTurn) sim.velocity = {}; break;
    case 0x4A4722448F18EEF5ULL: /* SET_ENTITY_HAS_GRAVITY */ sim.gravity = num(1); break;
    case 0x4805D2B1D8CF94A9ULL: /* GET_ENTITY_VELOCITY */ return ret(sim.velocity);
    case 0x1C99BB7B6E96D16FULL: /* SET_ENTITY_VELOCITY */ sim.velocity = triple(1); sim.order += 'V'; break;
    case 0x3FEF770D40960D5AULL: /* GET_ENTITY_COORDS */
        if (hv.active && num(0) != sim.player) {
            const int id = num(0);
            const float dx = id == 3 ? 0.f : id == 5 ? 2.f : id == 6 ? 4.5f : float(id);
            return ret(xyz(dx,sim.position.y+hv.distance,sim.position.z+.75f));
        }
        return ret(num(0) == 1 ? sim.position : xyz(static_cast<float>(num(0)), 0, sim.position.z));
    case 0x239A3351AC1DA385ULL: /* SET_ENTITY_COORDS_NO_OFFSET */ ++sim.moves; sim.position = triple(1); break;
    case 0xE9676F61BC0B3321ULL: /* HAS_COLLISION_LOADED_AROUND_ENTITY */ return ret(int(sim.collision));
    case 0x28579D1B8F8AAC80ULL:
        CHECK(nArgs == 10 && (near(f(6), 0.65f) || near(f(6), .35f)) && num(8) == sim.player);
        CHECK(num(7) == (511 & ~128));
        if (sim.invalid) return ret(0);
        sim.heights.push_back(f(2));
        sim.rays.emplace_back();
        return ret(++sim.starts);
    case 0x65287525D951F6BEULL:
    case 0x3D87450E15D98694ULL: {
        auto& p = sim.rays.at(num(0) - 1);
        if (p.vision) {
            CHECK(!p.consumed);
            if (p.reads++ < p.wait) return ret(1);
            p.consumed = true;
            CHECK(hash == 0x65287525D951F6BEULL && nArgs == 6);
            *arg<Hash*>(4) = 0x46CA81E8u;
            *arg<Entity*>(5) = p.target;
        } else ++p.reads;
        *arg<BOOL*>(1) = p.hit;
        *arg<Vector3*>(2) = p.point;
        *arg<Vector3*>(3) = p.normal;
        return ret(p.status);
    }
    case 0x7DCE8BDA0F1C1200ULL: return ret(int(sim.freeFall));
    case 0x79CFD9827CC979B6ULL: /* GET_PED_PARACHUTE_STATE */ return ret(sim.chute);
    case 0xAAA34F8A7CB32098ULL: /* CLEAR_PED_TASKS_IMMEDIATELY */
        ++sim.clears; sim.playing = false; sim.velocity = {}; break;
    case 0xFE99B66D079CF6BCULL: /* DISABLE_CONTROL_ACTION */
        if (num(0) == 0 && num(1) == 36) sim.duckBlocked = num(2) != 0;
        ++hv.actions[num(1)];
        ++sim.disabled;
        break;
    case 0x91AEF906BCA88877ULL: /* IS_DISABLED_CONTROL_JUST_PRESSED */
        if (num(1) == 16 || num(1) == 17) {
            CHECK(hv.actions[num(1)] > 0);
            return ret(int(num(1) == hv.menu));
        }
        CHECK(num(0) == 0 && num(1) == 36 && sim.duckBlocked);
        return ret(int(sim.duckEdge));
    case 0xD031A9162D01088CULL: /* HAS_ANIM_DICT_LOADED */ return ret(int(str(0) != "gtaxdev@superboost_anim" || sim.superReady));
    case 0x1F0B79228E461EC9ULL: /* IS_ENTITY_PLAYING_ANIM */ return ret(int(sim.playing));
    case 0xEA47FE3719165B94ULL: /* TASK_PLAY_ANIM */
        ++sim.plays; sim.playing = true; sim.clip = str(2); sim.flags = num(6);
        sim.blend = f(3); sim.playback = f(7); sim.order += 'A'; break;
    case 0x97FF36A1D40EA00AULL: /* STOP_ANIM_TASK */ ++sim.stops; sim.playing = false; break;
    case 0x50BD2730B191E360ULL: /* GET_ENTITY_ANIM_TOTAL_TIME */ return ret(sim.duration);
    case 0x4487C259F0F70977ULL: /* SET_ENTITY_ANIM_CURRENT_TIME */ ++sim.freezeCalls; sim.phase = f(3); break;
    case 0x28D1A16553C51776ULL: /* SET_ENTITY_ANIM_SPEED */ CHECK(f(3) == 0.0f); break;
    case 0x8702416E512EC454ULL: /* HAS_NAMED_PTFX_ASSET_LOADED */ return ret(int(sim.core));
    case 0x6C38AF3693A69A91ULL: /* _SET_PTFX_ASSET_NEXT_CALL */ CHECK(str(0) == "core"); sim.activated = true; break;
    case 0x25129531F77B9ED3ULL: /* START_PARTICLE_FX_NON_LOOPED_AT_COORD */
        CHECK(sim.core && sim.activated); sim.activated = false;
        if (str(0) == "ent_dst_concrete_large") ++sim.dust;
        else if (str(0) == "ent_dst_dust") ++sim.takeoffDust;
        else if (str(0) == "ent_sht_flame") ++sim.flames;
        else ++sim.flashes;
        sim.order += 'P'; break;
    case 0x1AE42C1660FD6517ULL: /* START_PARTICLE_FX_LOOPED_ON_ENTITY */
        CHECK(sim.core && sim.activated); sim.activated = false; return ret(42);
    case 0x74AFEF0D2E1E409BULL: /* DOES_PARTICLE_FX_LOOPED_EXIST */ return ret(1);
    case 0x8F75998877616996ULL: /* STOP_PARTICLE_FX_LOOPED */ ++sim.stoppedTrail; break;
    case 0xC5F68BE9613E2D18ULL: /* APPLY_FORCE_TO_ENTITY */ CHECK(f(4) > 0.0f); sim.pushed.push_back(num(0)); break;
    case 0x67C540AA08E4A6F5ULL: /* PLAY_SOUND_FRONTEND */
        ++sim.audioStarts;
        if (str(1) == "FocusIn") ++sim.booms;
        if (str(1) == "WIND") ++sim.windStarts;
        break;
    case 0x430386FE9BF80B45ULL: /* GET_SOUND_ID */ return ret(17);
    case 0x353FC880830B88FAULL: /* RELEASE_SOUND_ID */ ++sim.released; break;
    case 0x65019750A0324133ULL: /* GET_GAMEPLAY_CAM_FOV */ return ret(60.0f);
    case 0x39B5D1B10383F0C8ULL: /* IS_GAMEPLAY_CAM_RENDERING */ return ret(int(!sim.camera));
    case 0xC3981DCE61D9E13FULL: /* CREATE_CAM */ sim.camera = 12; return ret(12);
    case 0x5234F9F10919EABAULL: /* GET_RENDERING_CAM */ return ret(sim.camera);
    case 0xA7A932170592B50EULL: /* DOES_CAM_EXIST */ return ret(int(num(0) == 12));
    case 0xB13C14F66A00D047ULL: /* SET_CAM_FOV */ CHECK(num(0) == 12); sim.fov = f(1); break;
    case 0x865908C81A2C22E9ULL: /* DESTROY_CAM */ CHECK(num(0) == 12); sim.camera = 0; break;
    case 0xFD55E49555E017CFULL: /* SHAKE_GAMEPLAY_CAM */
        sim.shaking = true; sim.shakeName = str(0); break;
    case 0xD93DB43B82BC0D00ULL: sim.shake = f(1); break;
    case 0xA87E00932DB4D85DULL: /* SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE */ sim.shake = f(0); break;
    case 0x016C090630DF1F89ULL: /* IS_GAMEPLAY_CAM_SHAKING */ return ret(int(sim.shaking));
    case 0x0EF93E9F3D08C178ULL: /* STOP_GAMEPLAY_CAM_SHAKING */ sim.shaking = false; break;
    case 0x7EE9F5D83DD4F90EULL: /* _0x7EE9F5D83DD4F90E */ {
        CHECK(nArgs == 9 && num(6) == 95 && num(7) == sim.player && num(8) == 4);
        const auto start = triple(0), end = triple(3);
        Probe p;
        p.vision = true;
        p.wait = hv.delay;
        p.status = hv.status;
        const auto actor = sim.position;
        const bool camera = near(start.y,actor.y-2-sim.camLag);
        const bool area = start.y > actor.y+1;
        p.hit = !hv.sky;
        p.target = hv.target;
        p.normal = xyz(0,-1,0);
        const auto delta = heat::vec(end)-heat::vec(start);
        const auto distance = std::min(delta.length(),hv.distance + (camera ? 2.f : -.09f));
        auto point = heat::vec(start)+heat::unit(delta)*distance;
        if (camera) ++hv.shots;
        else if (area) {
            ++hv.areas;
            p.hit = hv.blockedWave;
            p.target = 0;
            point = heat::vec(start)+delta*.5f;
        } else {
            hv.samples.push_back(start);
            hv.endpoints.push_back(end);
            ++hv.rays;
            if (hv.sweep) {
                if (std::abs(point.x) < .45f) p.target = 0;
                else if (point.x < -.95f) p.target = 3;
                else if (point.x > .95f) p.target = 6;
                else p.target = 5;
            }
            if ((start.x < actor.x && (hv.blocked&1)) || (start.x >= actor.x && (hv.blocked&2))) {
                p.target = 0;
                point = heat::vec(start)+heat::unit(delta)*.15f;
            }
        }
        p.point = xyz(point.x,point.y,point.z);
        sim.rays.push_back(p);
        return ret(++sim.starts);
    }
    case 0x8ACD366038D14505ULL: /* GET_ENTITY_TYPE */
        if (num(0) == 70) return ret(0);
        if (num(0) == 71) return ret(3);
        if (num(0) == 72) return ret(7);
        if (num(0) == 73) return ret(2);
        return ret(num(0) == 2 || num(0) == 20 ? 2 : num(0) == 4 ? 3 : 1);
    case 0x524AC5ECEA15343EULL: return ret(int(num(0) < 70 && num(0) != 4 && num(0) != 2 && num(0) != 20));
    case 0x6AC7003FA6E5575EULL: return ret(int(num(0) == 2 || num(0) == 20));
    case 0x8D68C8FD0FACA94EULL: return ret(int(num(0) == 4 || num(0) == 71));
    case 0x1218E6886D3D8327ULL: return ret(int(num(0) == 71));
    case 0xB0034A223497FFCBULL: /* IS_PAUSE_MENU_ACTIVE */ return ret(int(hv.paused));
    case 0x9DE327631295B4C2ULL: /* IS_PED_SWIMMING */ return ret(int(hv.swimming));
    case 0x0A6DB4965674D243ULL: /* GET_SELECTED_PED_WEAPON */ return ret(hv.armed ? 1u : 0xA2719263u);
    case 0x0A7B270912999B3CULL: /* IS_ENTITY_A_MISSION_ENTITY */ return ret(int(num(0) == hv.mission));
    case 0x9BB01E3834671191ULL: /* IS_PED_GROUP_MEMBER */ return ret(int(num(0) == hv.member));
    case 0xBB40DD2270B65366ULL: /* GET_PED_IN_VEHICLE_SEAT */ CHECK(nArgs == 3 && !num(2)); return ret(std::max(0,hv.passenger));
    case 0xE83D4F9BA2A38914ULL: /* GET_ENTITY_HEADING */ return ret(hv.heading);
    case 0x8E2530AA8ADA980EULL: /* SET_ENTITY_HEADING */ hv.heading = f(1); break;
    case 0x14D6F5678D8F1B37ULL: /* GET_GAMEPLAY_CAM_COORD */
    case 0xA200EB1EE790F448ULL: /* _GET_GAMEPLAY_CAM_COORDS */
        return ret(xyz(sim.position.x,sim.position.y-2-sim.camLag,sim.position.z+.755f));
    case 0x5B4E4C817FCC2DFBULL: /* _GET_GAMEPLAY_CAM_ROT */ CHECK(num(0) == 2); ++hv.cameraReads; return ret(sim.cameraRot);
    case 0x3F428D08BE5AAE31ULL: /* GET_PED_BONE_INDEX */
        if (num(0)==3) return ret(hv.joints.count(num(1)) ? 1 : -1);
        ++hv.bones;
        if (num(1) == 0x796E) return ret(hv.headless ? -1 : 7);
        CHECK(num(1) == 0x62AC || num(1) == 0x6B52);
        return ret(hv.eyeless ? -1 : num(1) == 0x62AC ? 8 : 9);
    case 0x678B9BB8C3F58FEBULL: return ret(1);
    case 0xFB71170B7E76ACBAULL: return ret(str(1)=="wheel_rr" ? 9 : -1);
    case 0x44A8FCB8ED227738ULL: CHECK(num(0)==2 || num(0)==20); return ret(xyz(0,hv.distance,sim.position.z+.75f));
    case 0xBA291848A0815CA9ULL: return ret(hv.tyres);
    case 0xEC6A202EE4960385ULL: CHECK(num(1)==5 && !num(2)); ++hv.tyres; break;
    case 0x17C07FC640E86B4EULL: /* GET_PED_BONE_COORDS */
        if (num(0)==3) return ret(hv.joints.at(num(1)));
        CHECK(nArgs == 5);
        if (num(1) == 0x62AC || num(1) == 0x6B52) {
            CHECK(!hv.eyeless);
            return ret(xyz(sim.position.x+(num(1) == 0x62AC ? -.032f : .032f),
                sim.position.y+.095f,sim.position.z+.755f));
        }
        CHECK(num(1) == 0x796E);
        return ret(xyz(sim.position.x+f(2),sim.position.y+f(3),sim.position.z+.7f+f(4)));
    case 0x1899F328B0E12848ULL: /* GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS */
        return ret(xyz(sim.position.x+f(1),sim.position.y+f(2),sim.position.z+f(3)));
    case 0x0A794A5A57F8DF91ULL: /* GET_ENTITY_FORWARD_VECTOR */ return ret(xyz(0,1,0));
    case 0x5443438F033E29C3ULL: CHECK(arg<Hash>(0) == heat::kCarbine || arg<Hash>(0) == heat::kSniper); ++hv.requests; break;
    case 0xAA08EF13F341C8FCULL: CHECK(arg<Hash>(0) == heat::kCarbine || arg<Hash>(0) == heat::kSniper); --hv.requests; break;
    case 0x36E353271F0E90EEULL: return ret(int(hv.rifleReady));
    case 0x867654CBC7606F2CULL:
        CHECK(nArgs == 13 && num(6)>0 && num(7) && (arg<Hash>(8)==heat::kCarbine || arg<Hash>(8)==heat::kSniper));
        CHECK(num(9)==sim.player && !num(10) && num(11) && f(12)>0);
        CHECK((heat::vec(triple(0))-heat::vec(triple(3))).length()<.66f);
        hv.weapon = arg<Hash>(8); ++hv.bullets; hv.power += num(6); break;
    case 0x697157CED63F18D4ULL: /* APPLY_DAMAGE_TO_PED */ CHECK(nArgs == 5 && !num(3) && num(0) != sim.player);
        hv.typed[arg<Hash>(4)] += num(1);
        hv.damage[num(0)] += num(1); break;
    case 0x2274BC1C4885E333ULL: return ret(xyz(0,1,0));
    case 0xF271147EB7B40F12ULL: return ret(1000.f);
    case 0xB77D05AC8C78AADBULL: CHECK(f(1)<1000.f); break;
    case 0xA1DD317EA8FD4F29ULL: ++hv.dents; break;
    case 0xC45D23BAF168AAB8ULL: /* GET_VEHICLE_ENGINE_HEALTH */ return ret(1000.f-hv.engine[num(0)]);
    case 0x45F6D8EEF34ABEF1ULL: /* SET_VEHICLE_ENGINE_HEALTH */ hv.engine[num(0)] = 1000.f-f(1); break;
    case 0xF6A9D9708F6F23DFULL: /* START_ENTITY_FIRE */ ++hv.ignitions; break;
    case 0xBA71116ADF5B514CULL: /* EXPLODE_VEHICLE */ ++hv.explosions; break;
    case 0xAE99FB955581844AULL: /* SET_PED_TO_RAGDOLL */ ++hv.ragdolls; break;
    case 0xAC26716048436851ULL: /* DRAW_POLY */
        CHECK(nArgs == 13 && std::isfinite(f(0)) && std::isfinite(f(8)));
        if ((heat::vec(triple(0))-heat::vec(triple(6))).length() < .05f) ++hv.eyes;
        else ++hv.triangles;
        break;
    case 0x4D41783FB745E42EULL: sim.scripted = triple(1); break;
    case 0x67F3780DD425D4FCULL: return ret(sim.bag);
    case 0x262B14F48D29DE80ULL: sim.bag = num(2); break;
    case 0x6FA46612594F7973ULL:
        CHECK(num(4) == 180 && num(5) == 2 && num(6) == 3 && std::isfinite(f(1)));
        ++hv.looks; break;
    case 0xF2A1B2771A01DBD4ULL: /* DRAW_LIGHT_WITH_RANGE */ ++hv.lights; break;
    case 0xE65F427EB70AB1EDULL: /* PLAY_SOUND_FROM_ENTITY */ ++hv.playing; break;
    default: break;
    }
    return answer;
}
namespace {
void power(Runtime& runtime) {
    sim.keys[VK_F1+9] = true;
    runtime.update();
    sim.keys[VK_F1+9] = false;
    runtime.update();
}
void firstSpace(Runtime& runtime) {
    sim.keys[VK_SPACE] = true;
    runtime.update();
    sim.keys[VK_SPACE] = false;
    sim.ms += 100;
    runtime.update();
}
void prepareFlight(Runtime& runtime) {
    runtime.initialize(&sim);
    power(runtime);
    firstSpace(runtime);
}
struct Scenario {
    FlightController flight;
    FlightFrame frame;
    explicit Scenario(FlightConfig config = {}) {
        sim = Fake{};
        flight.initialize(config);
    }
    FlightFrame tick(float dt = 0.02f) {
        sim.ms += static_cast<DWORD>(std::lround(1000 * dt));
        sim.duckBlocked = false;
        // Моделируем горизонтальный шаг физики, отдельно от SET_ENTITY_COORDS.
        if (!sim.stuck && std::hypot(sim.velocity.x,sim.velocity.y) > .11f) {
            sim.position.x += sim.velocity.x * dt;
            sim.position.y += sim.velocity.y * dt;
        }
        frame = flight.update(dt);
        sim.duckEdge = false;
        return frame;
    }
    FlightFrame start() {
        sim.keys[VK_SPACE] = true;
        tick();
        sim.keys[VK_SPACE] = false;
        tick();
        sim.keys[VK_SPACE] = true;
        tick();
        sim.keys[VK_SPACE] = false;
        return frame;
    }
    void boost() {
        start();
        sim.keys['W'] = sim.keys[VK_SHIFT] = true;
        for (int i = 0; i < 10; ++i) tick();
        CHECK(frame.state == S::Boost);
    }
    void super() {
        boost();
        sim.keys[VK_SHIFT] = false;
        tick();
        sim.keys[VK_SHIFT] = true;
        tick();
        CHECK(frame.sonicBoom && frame.state == S::Superboost);
    }
};

void configTest() {
    sim = Fake{};
    sim.values = {{L"Flight.HoverSpeed", L"NaN"}, {L"Flight.BoostSpeed", L"42junk"},
                  {L"Flight.SuperboostSpeed", L"12"}, {L"Flight.ToggleKey", L"f12"},
                  {L"Flight.BoostKey", L"rshift"}, {L"Flight.SuperboostFrozenTimeSec", L"0.0"},
                  {L"Flight.ExitFlightOnSuperboostRelease", L"off"},
                  {L"Flight.DoubleTapWindowMs", L"12000"}, {L"Effects.WindEnabled", L"no"}};
    const auto c = FlightConfig::load(&sim);
    CHECK(c.hoverSpeed == 15 && c.boostSpeed == 100 && c.superboostSpeed == 100);
    CHECK(c.doubleTapWindowMs == 2000 && !c.windEnabled);
    CHECK(c.toggleKey == VK_F1 + 11 && c.boostKey == VK_RSHIFT && c.superboostFreezeSeconds == 0);
    sim.values.clear();
    sim.values[L"Flight.ExitFlightOnSuperboostRelease"] = L"true";
    Scenario legacy(FlightConfig::load(&sim));
    legacy.super();
    sim.keys[VK_SHIFT] = false;
    CHECK(legacy.tick().active() && !sim.gravity);
}

void movementTest() {
    FlightConfig legacy;
    legacy.safeToggleLanding = false;
    Scenario s(legacy);
    sim.air = false;
    s.start();
    CHECK(s.frame.state == S::Takeoff && s.frame.tookOff && sim.velocity.z == 11.0f);
    CHECK(!sim.gravity && !sim.ragdoll);
    for (int i = 0; i < 13; ++i) CHECK(s.tick().state == S::Takeoff && !s.frame.tookOff);
    CHECK(s.tick().state == S::Hover && sim.velocity.z == 0.0f);
    float dz = 0.0f;
    for (int i = 0; i < 1440; ++i) {
        s.tick(1.0f / 144);
        dz += sim.velocity.z / 144;
        CHECK(std::abs(dz) <= 0.046f);
    }
    sim.keys['D'] = true;
    for (int i = 0; i < 150; ++i) s.tick();
    CHECK(near(sim.velocity.x, 15.0f, 0.01f) && sim.velocity.y == 0);
    CHECK(sim.rotation.y > 0 && sim.rotation.y <= 22);
    sim.keys['W'] = true;
    for (int i = 0; i < 200; ++i) s.tick();
    CHECK(near(s.frame.speed, 15.0f, 0.01f) && near(sim.velocity.x, sim.velocity.y, 0.01f));
    sim.keys['D'] = sim.keys['W'] = false;
    CHECK(s.tick().state == S::Braking && s.frame.speed > 9.0f);
    for (int i = 0; i < 150; ++i) s.tick();
    CHECK(s.frame.state == S::Hover && near(sim.rotation.x, 0.0f));
    CHECK(s.start().state == S::Grounded && sim.gravity && sim.ragdoll);
    CHECK(sim.rotation.x == 0 && sim.rotation.y == 0);

    Scenario a;
    sim.velocity.z = -60.0f;
    sim.cameraRot.z = 179;
    a.start();
    CHECK(a.frame.state == S::Hover && !a.frame.tookOff && sim.velocity.z == 0);
    sim.cameraRot.z = -179;
    sim.cameraRot.x = 95;
    sim.keys['W'] = sim.keys[VK_SHIFT] = true;
    a.tick();
    CHECK(std::abs(sim.rotation.y) < 1.0f && sim.velocity.z > 0.0f);
    for (int i = 0; i < 100; ++i) a.tick();
    CHECK(sim.rotation.x <= 80 && sim.rotation.x > 79 && sim.velocity.z > 99.0f);
    sim.cameraRot.x = -95;
    a.tick();
    CHECK(sim.velocity.z > 0); // Поворот с инерцией, а не мгновенная смена направления.
    for (int i = 0; i < 120; ++i) a.tick();
    CHECK(sim.velocity.z < -99.0f);
    sim.height = 1.2f;
    CHECK(a.tick().state == S::Boost && !sim.gravity && !sim.ragdoll);
    CHECK(sim.velocity.z > -2.f);
}

void ratesTest() {
    for (int fps : {30, 60, 144}) {
        Scenario s;
        const float dt = 1.0f / fps;
        s.start();
        sim.keys['W'] = true;
        for (int i = 0; i < fps; ++i) s.tick(dt);
        const float speed = 15.0f * (1.0f - std::exp(-3.5f));
        CHECK(near(s.frame.speed, speed));
        sim.keys['W'] = false;
        for (int i = 0; i < fps; ++i) s.tick(dt);
        CHECK(near(s.frame.speed, speed * std::exp(-2.8f)));
        Scenario t;
        t.super();
        for (int i = 0; i < 4 * fps; ++i) {
            t.tick(dt);
            CHECK(!t.frame.sonicBoom && t.frame.state == S::Superboost);
        }
        const float y = sim.position.y;
        for (int i = 0; i < fps; ++i) t.tick(dt);
        CHECK(near(sim.position.y - y, 333.3333f, 0.03f));
    }
}

void inputTest() {
    for (DWORD delay : {800u, 801u}) {
        Scenario s;
        s.start();
        sim.ms = 0xfffffff0u;
        sim.keys['W'] = sim.keys[VK_SHIFT] = true;
        s.tick(0.01f);
        const DWORD first = sim.ms;
        sim.keys[VK_SHIFT] = false;
        s.tick(0.01f);
        sim.ms = first + delay - 10;
        sim.keys[VK_SHIFT] = true;
        CHECK(s.tick(0.01f).sonicBoom == (delay == 800));
        sim.keys[VK_SHIFT] = false;
        CHECK(s.tick().active() && !sim.gravity);
    }
    FlightConfig c;
    c.superboostDoubleTap = false;
    Scenario noTap(c);
    noTap.boost();
    sim.keys[VK_SHIFT] = false;
    noTap.tick();
    sim.keys[VK_SHIFT] = true;
    CHECK(noTap.tick().state == S::Boost);
    for (int fps : {30,60,120}) {
        Scenario s;
        s.boost();
        sim.keys[VK_SHIFT] = false;
        for (int i=0; i<fps*4; ++i)
            CHECK(s.tick(1.f/fps).state == S::Hover && !sim.gravity && !sim.ragdoll);
        CHECK(near(s.frame.speed,15.f,.05f));
    }
    {
        Scenario s;
        s.start();
        sim.cameraRot.z = 140;
        for (int key : {0, int('W')}) {
            sim.keys[key] = true;
            for (int i=0;i<50;++i) {
                s.tick();
                CHECK(near(sim.rotation.z,140.f));
            }
            sim.keys[key] = false;
        }
    }
    // По умолчанию остаёмся в воздухе при любом порядке отпускания клавиш.
    // Проверяем быстрый второй тап и отпускание после разгона на полной скорости.
    for (int heldFrames : {0, 130}) {
        for (int released : {1, 2, 3}) {
            Scenario b;
            b.super();
            for (int i = 0; i < heldFrames; ++i) b.tick();
            const int moves = sim.moves;
            const float speed = b.frame.speed;
            if (released & 1) sim.keys['W'] = false;
            if (released & 2) sim.keys[VK_SHIFT] = false;
            CHECK(b.tick().state == S::Braking && !sim.gravity && !sim.ragdoll);
            CHECK(sim.moves == moves && near(sim.velocity.y, 0.1f) && b.frame.speed < speed);
            for (int i = 0; i < 300; ++i) {
                CHECK(b.tick().active() && !sim.gravity && !sim.ragdoll && !b.frame.sonicBoom);
                if (b.frame.state == S::Hover) break;
            }
            CHECK(b.frame.state == S::Hover);
            if (released == 2) {
                for (int i=0;i<90;++i) b.tick();
                CHECK(near(b.frame.speed,15.f,.05f));
            } else CHECK(near(b.frame.speed,0.f));
            sim.keys['W'] = sim.keys[VK_SHIFT] = false;
            sim.duckEdge = true;
            CHECK(b.tick().state == S::Braking && sim.velocity.z < 0);
            sim.height = 1.1f;
            CHECK(b.tick().state == S::Landing && sim.gravity);
        }
    }
}

void stickTest() {
    for (int fps : {30,60,120}) for (bool raw : {true,false}) {
        Scenario s;
        s.start();
        sim.rawOnly = raw;
        sim.stickY = -.08f;
        CHECK(s.tick().speed == 0.f);
        sim.stickY = -.5f;
        for (int i=0; i<fps*2; ++i) s.tick(1.f/fps);
        CHECK(near(sim.velocity.y,7.5f,.01f));
        sim.stickY = -1.f;
        sim.stickX = 1.f;
        for (int i=0; i<fps*2; ++i) s.tick(1.f/fps);
        CHECK(sim.velocity.y > 7 && sim.velocity.x > 7 && s.frame.speed <= 15.001f);
        sim.stickX = sim.stickY = 0;
        sim.up = sim.sprint = true;
        CHECK(s.tick().state == S::Boost);
        sim.sprint = false;
        CHECK(s.tick().state == S::Hover);
        sim.sprint = true;
        CHECK(s.tick().state == S::Superboost);
        sim.sprint = false;
        CHECK(s.tick().active() && !sim.gravity);
    }
    Scenario wall;
    wall.start();
    sim.contact = true;
    sim.stickX = 1.f;
    wall.tick();
    CHECK(sim.velocity.x == 0);
    wall.tick();
    CHECK(sim.velocity.x > 0 && sim.moves == 0);
    FlightConfig config;
    config.forwardKey = 'I';
    config.boostKey = 'K';
    Scenario custom(config);
    custom.start();
    sim.stickY = -1.f;
    sim.sprint = true;
    CHECK(custom.tick().speed == 0.f);
    sim.keys['I'] = true;
    CHECK(custom.tick().state == S::Hover && sim.velocity.y > 0);
}
void jumpEntryTest() {
    // Если земля ушла из-под ног между нажатиями, гасим падение.
    Scenario cliff;
    sim.air = false;
    sim.keys[VK_SPACE] = true;
    cliff.tick();
    sim.keys[VK_SPACE] = false;
    cliff.tick();
    sim.air = sim.keys[VK_SPACE] = true;
    CHECK(cliff.tick().state == S::Hover && sim.velocity.z == 0.f);
    cliff.flight.shutdown();
    for (bool jump : {false,true}) for (bool hold : {false,true})
        for (int key : {'W','A','S','D'}) {
            sim = Fake{};
            sim.air = false;
            sim.values[L"HeatVision.Enabled"] = L"false";
            Runtime r;
            prepareFlight(r);
            CHECK(sim.gravity && !sim.playing && !sim.clears);
            sim.jumping = sim.air = jump;
            sim.height = 1.05f;
            sim.keys[VK_SPACE] = sim.keys[key] = true;
            r.update();
            CHECK(sim.playing && !sim.gravity && sim.clears == int(jump));
            CHECK(near(sim.velocity.z,11.f));
            sim.keys[VK_SPACE] = hold;
            // Имитируем подавление обычной скорости игрой после старта.
            // Координаты меняются только проверенными капсулами шагами.
            for (int i=0;i<42;++i) {
                r.update();
                CHECK(!sim.gravity && sim.playing && sim.clears == int(jump));
            }
            CHECK(sim.moves > 0 && near(sim.heights.front(),49.6f) && sim.position.z > 50.f);
            const float dx = float(key=='D')-float(key=='A');
            const float dy = float(key=='W')-float(key=='S');
            CHECK(sim.position.x*dx+sim.position.y*dy > .25f);
            r.shutdown();
        }
}
void motionAuditTest() {
    // Малые боковые смещения камеры/корня не дают продвижения вдоль Y.
    Scenario drift;
    drift.start();
    sim.stuck = sim.keys['W'] = true;
    for (int i=0; i<20; ++i) {
        sim.position.x = i%2 ? .01f : 0.f;
        drift.tick(.02f);
    }
    CHECK(sim.position.y > .5f && sim.moves > 0);
    // Воспроизводим возможную потерю скорости после команды движения.
    for (int reset : {0,1,2}) {
        sim = Fake{};
        Runtime r;
        prepareFlight(r);
        firstSpace(r);
        sim.keys['W'] = true;
        sim.resetOnTurn = reset == 1;
        sim.resetOnPose = reset == 2;
        for (int i=0; i<60; ++i) {
            r.update();
            sim.position.y += sim.velocity.y * .016f;
        }
        CHECK(sim.position.y > 6.f && !sim.moves && sim.playing);
        r.shutdown();
    }
}
void shortMovementTest() {
    // Семь кадров при dt=0.0321 дают 8.17 м/с при разгоне с места.
    for (int direction : {-1,1}) {
        Scenario s;
        s.start();
        sim.stuck = true;
        sim.stickY = -float(direction);
        for (int i=0; i<7; ++i) s.tick(.0321f);
        CHECK(near(s.frame.speed,8.17f,.02f));
        CHECK(s.frame.forward == float(direction));
        CHECK(sim.position.y*direction > .1f && s.frame.horizontal > 0);
        const float y = sim.position.y;
        for (int i=0; i<35; ++i) s.tick(.0321f);
        CHECK((sim.position.y-y)*direction > 9.f);
        sim.stickY = 0.f;
        const int steps = sim.moves;
        s.tick(.0321f);
        CHECK(sim.moves == steps);
    }
}
void forwardTest() {
    for (int fps : {30,60,120}) {
        const float dt = 1.f/fps;
        for (int mode=0; mode<5; ++mode) {
            Scenario s;
            sim.air = false;
            s.start();
            sim.keys['W'] = mode == 0;
            sim.up268 = mode == 1;
            sim.stickY = mode == 2 ? -1.f : 0.f;
            if (mode == 3) { sim.stickY = .04f; sim.up268 = true; }
            if (mode == 4) FlightController::keyboard('W',1,0,0,0,0,FALSE);
            for (int i=0;i<2*fps;++i) s.tick(dt);
            CHECK(sim.position.y > 12.f && sim.moves == 0 && sim.starts == 0);
            CHECK(s.frame.forward == 1.f && s.frame.horizontal > 9.f);
            if (mode == 4) {
                FlightController::keyboard('W',1,0,0,0,1,TRUE);
                CHECK(s.tick(dt).forward == 0.f && s.frame.state == S::Braking);
                FlightController::keyboard('W',1,0,0,0,0,FALSE);
                sim.focus = false;
                CHECK(std::string(s.tick(dt).motion) == "focus");
                sim.focus = true;
                s.tick(dt);
                CHECK(s.tick(dt).forward == 0.f);
            }
        }
        Scenario stalled;
        stalled.start();
        sim.stuck = sim.keys['W'] = true;
        for (int i=0;i<fps/2;++i) stalled.tick(dt);
        CHECK(sim.position.y > .5f && sim.moves > 0 && sim.starts >= 3);
        const float stopped = sim.position.y;
        sim.keys['W'] = false;
        stalled.tick(dt);
        CHECK(sim.position.y == stopped);
    }
    Scenario wall;
    wall.start();
    sim.stuck = sim.keys['W'] = true;
    for (int i=0; i<30 && !sim.starts; ++i) wall.tick();
    CHECK(sim.starts == 3);
    sim.rays[0] = {2,true,xyz(0,.15f,49.3f),xyz(0,-1,0)};
    wall.tick();
    CHECK(sim.position.y == 0 && sim.velocity.y == 0);
    Scenario stopped;
    stopped.super();
    sim.rays[0].status = 0;
    for (int i=0;i<50;++i) stopped.tick();
    CHECK(stopped.frame.state == S::Hover && sim.velocity.y > 5 && sim.starts == 3);
}
void collisionTest() {
    Scenario s;
    s.super();
    CHECK(sim.starts == 3 && sim.moves == 0 && near(sim.velocity.y, 0.1f));
    CHECK(near(sim.heights[0], 49.3f) && near(sim.heights[1], 50.0f) && near(sim.heights[2], 50.7f));
    sim.rays[1].status = 1;
    s.tick();
    CHECK(sim.moves == 0 && sim.starts == 3);
    sim.rays[1].status = 2;
    s.tick();
    CHECK(sim.moves == 1 && sim.starts == 6 && sim.rays[0].reads == 1 && sim.rays[1].reads == 2);
    const float y = sim.position.y;
    sim.height = 1.1f;
    sim.rays[3] = {2, true, xyz(0, y + 3.2f, 49.3f), xyz(0, 0, 1)};
    sim.rays[4] = {2, true, xyz(0, y + 2.4f, 50.0f), xyz(0, -1, 0)};
    CHECK(s.tick().state == S::Superboost && sim.moves == 2 && sim.starts == 6);
    CHECK(near(sim.position.y, y + 0.55f) && sim.velocity.y == 0.0f);
    CHECK(s.tick().state == S::Superboost && sim.moves == 2 && sim.starts == 9);
    CHECK(sim.velocity.z > 0);
    sim.height = 30.f;
    CHECK(s.tick().state == S::Superboost && sim.position.z > 50.f);
    Scenario side;
    side.super();
    sim.rays[0] = {2,true,xyz(0,1,50),xyz(.7071f,-.7071f,0)};
    CHECK(side.tick().state == S::Superboost);
    side.tick();
    side.tick();
    CHECK(sim.position.x > 0 && sim.velocity.y > 0 && side.frame.state == S::Superboost);

    Scenario floor;
    floor.super();
    sim.height = 1.2f;
    sim.rays[0] = {2, true, xyz(0, 1, 49), xyz(0, 0, 1)};
    CHECK(floor.tick().state == S::Landing && sim.starts == 3 && sim.moves == 1);
    CHECK(sim.gravity && sim.ragdoll && sim.rotation.x == 0 && sim.rotation.y == 0);
    CHECK(floor.tick().state == S::Grounded);

    Scenario approach;
    sim.cameraRot.x = -80;
    approach.super();
    sim.height = 2.7f;
    sim.rays[0] = {2, true, xyz(0, 0, 47.4f), xyz(0, 0, 1)};
    approach.tick();
    CHECK(sim.moves == 1 && sim.velocity.z == 0.0f);
    approach.tick();
    CHECK(sim.starts == 3 && sim.velocity.z < 0);
    sim.height = 1.2f;
    CHECK(approach.tick().state == S::Landing && sim.gravity);

    for (int error = 0; error < 5; ++error) {
        Scenario t;
        t.super();
        if (error == 0) sim.rays[0].status = 0;
        if (error == 1) sim.rays[0].status = 1;
        if (error == 2) sim.position.y += 15;
        if (error == 3) sim.collision = false;
        if (error == 4) sim.rays[1] = {2, true, xyz(NAN, 1, 20), xyz(0, 0, 1)};
        for (int i = 0; i < 18; ++i) t.tick();
        CHECK(t.frame.state == S::Hover && sim.moves == 0 && sim.velocity.y == 0);
    }
    Scenario invalid;
    invalid.boost();
    sim.keys[VK_SHIFT] = false;
    invalid.tick();
    sim.keys[VK_SHIFT] = sim.invalid = true;
    CHECK(invalid.tick().state == S::Hover && !invalid.frame.sonicBoom && sim.moves == 0);
}

void manualLandingTest() {
    Scenario ground;
    sim.duckEdge = true;
    CHECK(ground.tick().state == S::Grounded && !sim.duckBlocked && sim.gravity);

    // Одного нажатия достаточно. Имитируем интегрирование скорости двигателем.
    for (int fps : {10, 30, 60, 144}) {
        Scenario s;
        s.start();
        sim.duckEdge = true;
        const float dt = 1.0f / fps;
        for (int i = 0; i < fps * 3; ++i) {
            if (s.tick(dt).state == S::Landing) break;
            CHECK(s.frame.state == S::Braking && !sim.gravity && !sim.ragdoll);
            CHECK(sim.velocity.z < 0 && sim.velocity.z >= -40.0f && sim.moves == 0);
            sim.height += sim.velocity.z * dt;
            CHECK(sim.height >= 0.999f);
        }
        CHECK(s.frame.state == S::Landing && sim.height <= 1.25f);
        CHECK(sim.gravity && sim.ragdoll && sim.velocity.z == 0);
        CHECK(s.tick().state == S::Grounded && !sim.duckBlocked);
    }

    for (int phase = 0; phase < 4; ++phase) {
        Scenario s;
        if (phase == 0) { sim.air = false; s.start(); }
        if (phase == 1) {
            s.boost();
            sim.duckEdge = true;
            CHECK(s.tick().state == S::Boost && !s.frame.landingRequested);
            continue;
        }
        if (phase == 2) { s.boost(); sim.keys['W'] = false; s.tick(); }
        if (phase == 3) {
            s.super();
            sim.rays[0].status = 1;
            // Посадка должна иметь приоритет над отключением при отпускании Shift.
            sim.keys[VK_SHIFT] = false;
        }
        sim.duckEdge = true;
        CHECK(s.tick().state == S::Braking && sim.velocity.z < 0);
        CHECK(sim.velocity.x == 0 && sim.velocity.y == 0 && sim.moves == 0);
        if (phase == 3) sim.rays[0].status = 2;
        CHECK(s.tick().state == S::Braking && sim.moves == 0);
        sim.height = 1.25f;
        CHECK(s.tick().state == S::Landing && sim.moves == 0 && !s.frame.sonicBoom);
        CHECK(sim.rotation.x == 0 && sim.rotation.y == 0 && sim.gravity);
    }

    for (bool fast : {false,true}) {
        Scenario dive;
        if (fast) dive.super(); else dive.boost();
        for (int i=0; i<100; ++i) dive.tick();
        const float initial = dive.frame.speed;
        sim.height = 150.f;
        sim.duckEdge = true;
        dive.tick();
        if (fast) {
            CHECK(near(initial,dive.frame.speed));
            const float z = sim.position.z;
            dive.tick();
            CHECK(near(z-sim.position.z,initial*.02f,.01f));
            sim.height = 5.f;
            const auto idx = sim.starts-3;
            sim.rays[idx] = {2,true,xyz(0,sim.position.y,sim.position.z-5.f),xyz(0,0,1)};
            sim.height = 2.55f;
            CHECK(dive.tick().state == S::Braking && sim.velocity.z < 0.f);
            sim.height = 1.f;
            AnimationController pose;
            pose.initialize({});
            pose.update(dive.frame);
            CHECK(dive.tick().state == S::Landing && sim.gravity && dive.frame.superLanding);
            pose.update(dive.frame);
            CHECK(sim.clip == "enter" && sim.flags == 0 && sim.legIK);
        } else CHECK(dive.frame.state == S::Boost && !dive.frame.landingRequested && dive.frame.speed >= initial);
    }
    Scenario interrupted;
    interrupted.start();
    sim.duckEdge = true;
    interrupted.tick();
    CHECK(interrupted.start().state == S::Hover && !sim.gravity && sim.velocity.z == 0);
    sim.keys[VK_SPACE] = false;
    interrupted.tick();
    CHECK(interrupted.start().landingRequested && !sim.gravity && sim.velocity.z < 0);
    sim.height = 1.1f;
    CHECK(interrupted.tick().state == S::Landing && sim.gravity);

    for (int fault = 0; fault < 3; ++fault) {
        Scenario s;
        s.start();
        sim.duckEdge = true;
        if (fault == 0) sim.height = NAN;
        if (fault == 1) sim.height = -1;
        if (fault == 2) { sim.height = 0; sim.collision = false; }
        CHECK(s.tick().state == S::Hover && sim.velocity.z == 0 && !sim.gravity);
    }

    // Проверяем всю цепочку до эффектов. Волна должна сработать ровно один раз.
    sim = Fake{};
    Runtime runtime;
    sim.values[L"HeatVision.Enabled"] = L"false";
    prepareFlight(runtime);
    sim.keys[VK_SPACE] = true;
    runtime.update();
    CHECK(sim.disabled == 19);
    sim.keys[VK_SPACE] = false;
    sim.duckEdge = true;
    runtime.update();
    CHECK(sim.velocity.z < 0 && sim.pushed.empty() && sim.dust == 0);
    sim.duckEdge = false;
    sim.height = 1.1f;
    runtime.update();
    runtime.update();
    CHECK(sim.dust == 1 && sim.pushed == std::vector<int>({2, 3, 4}));
    CHECK(sim.gravity && !sim.playing);
    runtime.shutdown();
}

void bankTest() {
    for (float sign : {-1.f,1.f}) {
        Scenario view;
        view.start();
        sim.cameraRot.x = 60.f*sign;
        for (int i=0;i<80;++i) view.tick();
        CHECK(near(sim.rotation.x,39.f*sign,.02f));
        sim.keys['W'] = sim.keys[VK_SHIFT] = true;
        for (int i=0;i<80;++i) view.tick();
        CHECK(near(sim.rotation.x,60.f*sign,.02f));
    }
    for (int fps : {30,60,120}) {
        for (float sign : {-1.f,1.f}) {
            Scenario s;
            s.boost();
            const float dt = 1.f/fps;
            for (int i=0; i<fps; ++i) s.tick(dt);
            for (int i=1; i<=fps/2; ++i) {
                sim.cameraRot.z = -sign*180.f*i/fps;
                CHECK(s.tick(dt).state == S::Boost);
                CHECK(near(sim.rotation.z,sim.cameraRot.z));
                CHECK(std::abs(sim.rotation.y) <= 45.f);
            }
            CHECK(sign*sim.velocity.x > 90.f && std::abs(sim.velocity.y) < 20.f);
            CHECK(sign*sim.rotation.y > 32.f);
            for (int i=0; i<fps; ++i) s.tick(dt);
            CHECK(std::abs(sim.rotation.y) < .1f);
            Scenario idle;
            idle.start();
            for (int i=1; i<=fps/2; ++i) {
                sim.cameraRot.z = sign*150.f*i/fps;
                idle.tick(dt);
            }
            CHECK(sign*sim.rotation.y < -12.f);
        }
    }
}
void hoverViewTest() {
    for (int fps : {30,60,120}) {
        for (int key : {'A','D','S'}) {
            Scenario s;
            s.start();
            sim.keys[key] = true;
            sim.cameraRot.z = 90;
            for (int i=0; i<fps*2; ++i) {
                sim.cameraRot.z = i < fps ? 90.f : 92.f;
                CHECK(s.tick(1.f/fps).state == S::Hover);
                CHECK(near(sim.rotation.z,sim.cameraRot.z));
                CHECK(near(sim.cameraRot.z,i < fps ? 90.f : 92.f));
                if (!i) CHECK(std::hypot(sim.rotation.x,sim.rotation.y) < 8.f);
            }
            if (key == 'S') CHECK(near(sim.rotation.x,18.f,.03f) && sim.velocity.x > 9.9f);
            else {
                const float sign = key == 'A' ? -1.f : 1.f;
                CHECK(near(sim.rotation.y,22.f*sign,.03f) && sim.velocity.y*sign > 9.9f);
            }
            const int writes = sim.headingWrites;
            sim.lookX = .2f;
            for (float angle : {179.f,-179.f,53.f}) {
                sim.cameraRot.z = angle;
                s.tick(1.f/fps);
                CHECK(near(sim.cameraRot.z,angle) && sim.headingWrites == writes);
            }
            for (int i=0;i<fps;++i) s.tick(1.f/fps);
            CHECK(near(sim.rotation.z,53.f,.01f));
            CHECK(sim.headingWrites == 0);
            sim.lookX = 0;
            sim.keys[key] = false;
            sim.cameraRot.z = -20;
            for (int i=0; i<fps*2; ++i) s.tick(1.f/fps);
            CHECK(near(sim.rotation.x,0.f,.01f) && near(sim.rotation.y,0.f,.01f));
            CHECK(near(sim.rotation.z,-20.f) && sim.headingWrites == writes);
        }
    }
    Scenario turn;
    sim.air = false;
    sim.cameraRot.z = 75.f;
    CHECK(turn.start().state == S::Takeoff && near(sim.rotation.z,75.f));
    for (int i=0;i<16;++i) turn.tick();
    sim.keys['W'] = sim.keys['D'] = sim.keys[VK_SHIFT] = true;
    sim.cameraRot.z = -150.f;
    CHECK(turn.tick().state == S::Boost && near(sim.rotation.z,-150.f));
    sim.keys[VK_SHIFT] = false;
    turn.tick();
    sim.keys[VK_SHIFT] = true;
    sim.cameraRot.z = 179.f;
    CHECK(turn.tick().state == S::Superboost && near(sim.rotation.z,179.f));
    sim.keys[VK_SHIFT] = sim.keys['W'] = sim.keys['D'] = false;
    sim.cameraRot.z = -179.f;
    CHECK(turn.tick().state == S::Braking && near(sim.rotation.z,-179.f));
    sim.duckEdge = true;
    sim.cameraRot.z = 41.f;
    CHECK(turn.tick().landingRequested && near(sim.rotation.z,41.f));
    Scenario diagonal;
    diagonal.start();
    sim.viewMode = 4;
    sim.keys['S'] = sim.keys['A'] = true;
    sim.cameraRot.z = -45;
    for (int i=0; i<100; ++i) diagonal.tick();
    CHECK(sim.headingWrites == 0 && near(sim.rotation.z,-45.f));
    CHECK(sim.rotation.x > 11 && sim.rotation.y < -12 && std::hypot(sim.rotation.x,sim.rotation.y) <= 22.f);
}
void waterTest() {
    for (int mode = 0; mode < 3; ++mode) {
        Scenario s;
        sim.air = false;
        sim.height = 0;
        hv.swimming = mode == 0;
        sim.submerged = mode == 1;
        sim.wet = mode == 2;
        s.start();
        CHECK(s.frame.state == S::Hover && !s.frame.tookOff && !sim.gravity);
        AnimationController anim;
        anim.initialize({});
        anim.update(s.frame);
        sim.keys['W'] = true;
        sim.cameraRot.x = 40;
        const float initial = sim.position.z;
        for (int i=0; i<10; ++i) anim.update(s.tick());
        CHECK(sim.position.z > initial && sim.playing && sim.clears == (mode == 2 ? 0 : 1));
        sim.keys[VK_SHIFT] = true;
        for (int i=0; i<10; ++i) anim.update(s.tick());
        CHECK(s.frame.state == S::Boost && !sim.gravity);
        sim.keys[VK_SHIFT] = false;
        anim.update(s.tick());
        sim.keys[VK_SHIFT] = true;
        anim.update(s.tick());
        CHECK(s.frame.state == S::Superboost && sim.stops == 0);
        sim.duckEdge = true;
        anim.update(s.tick());
        CHECK(s.frame.state == S::Grounded && sim.gravity && sim.ragdoll && !sim.playing);
        hv.swimming = false;
    }
    Scenario s;
    s.boost();
    sim.surface = true;
    sim.height = 1;
    CHECK(s.tick().state == S::Boost);
    sim.wet = true;
    CHECK(s.tick().state == S::Boost);
    CHECK(s.tick().state == S::Boost);
    sim.wet = sim.surface = false;
    sim.height = 10;
    CHECK(s.tick().state == S::Boost && !sim.gravity);
    sim.wet = true;
    CHECK(!s.start().active() && sim.gravity);
}
void handoffTest() {
    for (float dt : {1.f/30,1.f/60,1.f/120}) {
        sim = Fake{};
        AnimationController anim;
        anim.initialize({});
        FlightFrame f{1,S::Hover,0,dt};
        anim.update(f);
        for (auto next : {S::Boost,S::Hover,S::Boost,S::Superboost,S::Braking}) {
            f.state = next;
            sim.falling = true;
            anim.update(f);
            CHECK(sim.stops == 0 && sim.clears == 0 && sim.playing && sim.blend == (next == S::Superboost ? 9.f : next == S::Boost ? 6.f : 4.5f));
            sim.falling = false;
        }
        sim.playing = false;
        anim.update(f);
        CHECK(sim.playing && sim.clip == "hover_anim" && sim.stops == 0 && sim.blend == 1000.f);
        sim.falling = true;
        sim.playing = false;
        anim.update(f);
        CHECK(sim.playing && sim.clears == 1 && sim.stops == 0);
        anim.shutdown();
        CHECK(sim.stops == 1);
    }
}
void animationTest() {
    sim = Fake{};
    AnimationController anim;
    anim.initialize({});
    FlightFrame frame{1, S::Takeoff, 11, 0.02f};
    sim.velocity.z = 11;
    sim.chute = 0;
    anim.update(frame);
    frame.state = S::Hover;
    anim.update(frame);
    CHECK(sim.plays == 1 && sim.clears == 1 && sim.velocity.z == 11 && sim.disabled == 16);
    sim.chute = -1;
    frame.state = S::Boost;
    anim.update(frame);
    frame.state = S::Superboost;
    sim.superReady = false;
    anim.update(frame);
    CHECK(sim.clip == "boost_anim" && sim.plays == 2 && sim.flags == 9);
    sim.superReady = true;
    sim.duration = 0;
    anim.update(frame);
    CHECK(sim.flags == 10 && sim.playback == 0 && sim.phase == 0);
    sim.duration = 2;
    anim.update(frame);
    CHECK(near(sim.phase, 0.5f));
    sim.duration = 0.2f;
    anim.update(frame);
    CHECK(near(sim.phase, 0.999f) && sim.freezeCalls == 3 && sim.plays == 3);
    sim.chute = 1;
    anim.update(frame);
    CHECK(sim.clears == 2 && sim.plays == 4);
    sim.bag = 7;
    for (int i = 0; i < 16; ++i) anim.update(frame);
    CHECK(sim.clears == 3 && sim.bag == 0 && sim.playing);
    sim.chute = 2;
    anim.update(frame);
    CHECK(sim.clears == 4);
    sim.chute = -1;
    sim.freeFall = true;
    for (int i=0; i<16; ++i) anim.update(frame);
    CHECK(sim.clears == 5 && sim.playing && !sim.gravity);
    sim.freeFall = false;
    anim.update({});
    CHECK(!sim.playing);
    FlightConfig c;
    c.superboostFreezeSeconds = 0;
    anim.initialize(c);
    anim.update(frame);
    CHECK(sim.phase == 0);
    anim.shutdown();
}

void silentStartTest() {
    // Проверяем настоящий порядок Runtime при старте с земли и из свободного падения.
    for (bool air : {false, true}) {
        sim = Fake{};
        sim.air = air;
        Runtime runtime;
        sim.values[L"HeatVision.Enabled"] = L"false";
        prepareFlight(runtime);
        sim.keys[VK_SPACE] = true;
        runtime.update();
        sim.keys[VK_SPACE] = false;
        if (!air) CHECK(sim.shakeName == "DAMPED_HAND_SHAKE");
        for (int i = 0; i < 60; ++i) runtime.update();
        CHECK(sim.audioStarts == 0 && sim.dust == 0 && sim.flashes == 0);
        CHECK(sim.takeoffDust == (air ? 0 : 1));
        sim.keys['W'] = sim.keys[VK_SHIFT] = true;
        for (int i = 0; i < 6; ++i) runtime.update();
        CHECK(sim.audioStarts == 0);
        sim.keys[VK_SHIFT] = false;
        runtime.update();
        sim.keys[VK_SHIFT] = true;
        runtime.update();
        CHECK(sim.booms == 1 && sim.windStarts == 0);
        for (int i = 0; i < 30; ++i) runtime.update();
        CHECK(sim.audioStarts == 2 && sim.windStarts == 1 && sim.booms == 1);
        sim.keys[VK_SHIFT] = sim.keys['W'] = false;
        runtime.update();
        CHECK(!sim.gravity && sim.released == 1 && sim.playing);
        runtime.shutdown();
    }
}

void effectsTest() {
    {
        sim = Fake{};
        FlightEffectsController camera;
        camera.initialize({});
        FlightFrame f{1,S::Superboost,333.f,.02f};
        for (int i=0;i<30;++i) camera.update(f);
        f.state = S::Braking;
        sim.camLag = 33.f;
        for (int i=0;i<80;++i) {
            const float previous = sim.fov;
            camera.update(f);
            CHECK(sim.camera && sim.fov <= previous && sim.position.y-sim.scripted.y <= 2.01f);
        }
        f.state = S::Hover;
        sim.camLag = f.speed = 0;
        for (int i=0;i<45;++i) camera.update(f);
        CHECK(!sim.camera);
        camera.shutdown();
    }
    sim = Fake{};
    FlightEffectsController fx;
    fx.initialize({});
    sim.core = false;
    FlightFrame frame{1, S::Superboost, 333.3333f, 0.02f, false, true};
    fx.update(frame);
    CHECK(!sim.shaking);
    CHECK(sim.booms == 1 && !sim.flashes && sim.fov > 60 && near(sim.shake, 0.35f));
    frame.sonicBoom = false;
    // Меняем сторону отставания за один кадр и пересекаем старый порог 5,5 м.
    for (int i=0; i<12; ++i) {
        sim.cameraRot.z = i%2 ? 20.f : -20.f;
        sim.camLag = i%2 ? 3.6f : 3.4f;
        fx.update(frame);
        const float yaw = sim.cameraRot.z*.01745329252f;
        const float offset = (sim.position.x-sim.scripted.x)*std::cos(yaw) +
                             (sim.position.y-sim.scripted.y)*std::sin(yaw);
        CHECK(std::abs(offset) < .19f);
    }
    sim.cameraRot.z = 0.f;
    sim.camLag = 33.f;
    fx.update(frame);
    CHECK(sim.position.y-sim.scripted.y <= 5.26f && sim.position.y > sim.scripted.y);
    sim.camLag = 0;
    sim.core = true;
    fx.update(frame);
    fx.update(frame);
    CHECK(sim.booms == 1 && sim.flashes == 1);
    for (int i = 0; i < 18; ++i) fx.update(frame);
    CHECK(sim.windStarts == 1);
    frame.state = S::Landing;
    fx.update(frame);
    CHECK(sim.dust == 1 && near(sim.shake, 0.65f) && sim.camera == 0);
    CHECK(sim.shakeName == "SMALL_EXPLOSION_SHAKE");
    CHECK(sim.released == 1 && sim.stoppedTrail == 1);
    CHECK(sim.pushed == std::vector<int>({2, 3, 4}));
    frame.state = S::Grounded;
    for (int i = 0; i < 15; ++i) fx.update(frame);
    CHECK(!sim.shaking && sim.dust == 1 && sim.pushed.size() == 3);
    fx.shutdown();
    sim = Fake{};
    FlightConfig c;
    c.sonicBoomEnabled = c.landingShockwaveEnabled = c.cameraShakeEnabled = false;
    c.airTrailEnabled = c.dynamicFovEnabled = c.windEnabled = false;
    fx.initialize(c);
    fx.update({1, S::Superboost, 100, 0.02f, false, true});
    fx.update({1, S::Landing, 0, 0.02f});
    CHECK(!sim.booms && !sim.shaking && !sim.camera && sim.pushed.empty() && !sim.dust);
    fx.shutdown();
}

void protectionTest() {
    for (int mode : {0,1,2,3}) {
        sim = Fake{};
        Runtime runtime;
        sim.values[L"HeatVision.Enabled"] = L"false";
        if (mode == 1) sim.values[L"Protection.Enabled"] = L"false";
        if (mode == 2) sim.proofRead = false;
        if (mode == 3) sim.values[L"Protection.Explosion"] = L"false";
        sim.proofs[1] = sim.proofs[6] = TRUE;
        const auto initial = sim.proofs;
        prepareFlight(runtime);
        sim.keys[VK_SPACE] = true;
        runtime.update();
        CHECK(!sim.legIK && sim.blastGuard == (mode != 1));
        if (mode == 0 || mode == 3) {
            CHECK(sim.proofs[2] == (mode == 0) && sim.proofs[3] && !sim.proofs[0]);
            CHECK(sim.proofs[1] && sim.proofs[6] && sim.proofWrites == 1);
        } else CHECK(sim.proofs == initial && !sim.proofWrites);
        sim.keys[VK_SPACE] = false;
        sim.height = 1.f;
        sim.duckEdge = true;
        runtime.update();
        sim.duckEdge = false;
        CHECK(sim.legIK);
        if (!mode) {
            CHECK(sim.proofs[2]);
            for (int i=0;i<130;++i) runtime.update();
            CHECK(sim.proofs == initial);
        }
        runtime.shutdown();
        CHECK(sim.proofs == initial && !sim.blastGuard);
    }
    sim = Fake{};
    FlightEffectsController camera;
    camera.initialize({});
    sim.camLag = -1.f;
    FlightFrame hover{1,S::Hover,0,.02f};
    camera.update(hover);
    CHECK(sim.camera && sim.fov > 60 && sim.fov < 72 && near(sim.scripted.y,-1.f));
    sim.camLag = 0;
    for (int i=0; i<70; ++i) camera.update(hover);
    CHECK(!sim.camera);
    camera.shutdown();
    Scenario s;
    s.start();
    sim.height = 1.f;
    sim.contact = true;
    sim.keys['W'] = sim.keys['D'] = true;
    s.tick();
    CHECK(sim.velocity.z > 0 && sim.velocity.x == 0 && sim.velocity.y > 0);
    sim.keys['D'] = false;
    sim.keys['A'] = true;
    s.tick();
    CHECK(sim.velocity.x < 0);
}
void runtimeTest() {
    {
        sim = Fake{};
        Runtime gate;
        sim.values[L"Flight.ToggleKey"] = L"H";
        gate.initialize(&sim);
        firstSpace(gate);
        firstSpace(gate);
        CHECK(sim.gravity && !sim.disabled && !sim.playing && !sim.starts);
        power(gate);
        sim.keys['H'] = true;
        gate.update();
        CHECK(sim.gravity);
        sim.keys['H'] = false;
        firstSpace(gate);
        sim.ms += 301;
        sim.keys[VK_SPACE] = true;
        gate.update();
        CHECK(sim.gravity);
        for (int i=0;i<5;++i) gate.update();
        CHECK(sim.gravity);
        sim.keys[VK_SPACE] = false;
        gate.update();
        sim.ms += 400;
        sim.keys[VK_SPACE] = true;
        gate.update();
        CHECK(!sim.gravity && sim.playing);
        sim.keys[VK_SPACE] = false;
        sim.keys[VK_F1+9] = true;
        gate.update();
        CHECK(sim.gravity && sim.ragdoll && !sim.playing && !sim.blastGuard);
        const int disabled = sim.disabled;
        firstSpace(gate);
        firstSpace(gate);
        CHECK(sim.gravity && sim.disabled == disabled);
        sim.keys[VK_F1+9] = false;
        gate.update();
        power(gate);
        firstSpace(gate);
        firstSpace(gate);
        CHECK(!sim.gravity);
        gate.shutdown();
    }
    sim = Fake{};
    sim.air = false;
    Runtime runtime;
    sim.values[L"HeatVision.Enabled"] = L"false";
    prepareFlight(runtime);
    sim.keys[VK_SPACE] = true;
    runtime.update();
    CHECK(sim.order == "VAP");
    runtime.shutdown();
    CHECK(sim.gravity && !sim.playing && !sim.shaking);
    for (int i = 0; i < 5; ++i) {
        Scenario s;
        s.start();
        if (i == 0) sim.focus = false;
        if (i == 1) sim.player = 2;
        if (i == 2) sim.dead = true;
        if (i == 3) sim.vehicle = true;
        if (i == 4) sim.control = false;
        if (i == 0 || i == 4) {
            CHECK(s.tick().state == S::Hover && !sim.gravity && !sim.ragdoll);
            sim.focus = sim.control = true;
            sim.keys[VK_SPACE] = true;
            CHECK(s.tick().state == S::Hover && !sim.gravity);
            s.flight.shutdown();
            CHECK(sim.gravity && sim.ragdoll);
        } else CHECK(s.tick().state == S::Grounded && sim.gravity && sim.ragdoll);
    }
}
} // namespace

#include "heat_tests.inl"

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "heat") {
        heatTests();
        std::printf("PASS: Heat Vision, %d checks\n", checks);
        return 0;
    }
    configTest();
    movementTest();
    ratesTest();
    inputTest();
    stickTest();
    jumpEntryTest();
    motionAuditTest();
    shortMovementTest();
    forwardTest();
    collisionTest();
    manualLandingTest();
    hoverViewTest();
    bankTest();
    waterTest();
    handoffTest();
    animationTest();
    silentStartTest();
    effectsTest();
    protectionTest();
    runtimeTest();
    std::printf("PASS: 19 groups, %d checks\n", checks);
}
