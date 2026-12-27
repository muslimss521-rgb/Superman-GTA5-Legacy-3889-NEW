// Этот файл входит только в flight_tests. В ASI нет имитации нативов.
namespace {
using heat::Config;
using heat::Phase;
using heat::Mode;
void resetHeat() {
    hv = LaserSim{};
    hv.active = true;
    sim = Fake{};
    sim.air = false;
}
struct EyeTest {
    HeatVisionController c;
    FlightFrame frame{};
    explicit EyeTest(Mode mode = Mode::Laser, Config config = {}) {
        resetHeat();
        config.mode = mode;
        c.initialize(config,false);
    }
    void tick(float dt = .01f) {
        frame.dt = dt;
        c.update(frame);
    }
    void run(int n, float dt = .01f) { while (n-- > 0) tick(dt); }
    void press() { sim.keys['R'] = true; tick(); }
    void release() { sim.keys['R'] = false; tick(); }
    void blast(int ms) {
        press();
        CHECK(hv.shots == 1);
        run(ms/10);
        release();
        run(15);
    }
    ~EyeTest() { c.shutdown(); }
};

void heatConfigTest() {
    resetHeat();
    sim.values = {{L"HeatVision.FireKey",L"SHIFT"}, {L"HeatVision.MaxProbeAgeMs",L"NaN"},
        {L"HeatVision.Blast.MinChargeMs",L"850"}, {L"HeatVision.Blast.FullChargeMs",L"70"},
        {L"HeatVision.FX.CoreRGB",L"-1,2,3"}, {L"HeatVision.FX.ShellRGB",L"8, 1, 33"},
        {L"HeatVision.Eyes.0x0000002A.LeftOffsetX",L"0.014"}, {L"HeatVision.Laser.RangeM",L"Infinity"},
        {L"HeatVision.FX.SparksEffect",L"AaaBb"}, {L"HeatVision.Slice.MaxSamplesPerFrame",L"99"}};
    const auto cfg = Config::load(L"C:\\Игры\\GTA V\\Superman.ini",{});
    CHECK(!cfg.fire && hv.warnings >= 1 && near(cfg.age,.12f) && cfg.laser.range == 180);
    CHECK(cfg.fx.core.r == 255 && cfg.fx.shell.b == 33);
    CHECK(cfg.fx.sparks == "AaaBb" && cfg.slice.samples == 6);
    CHECK(near(cfg.overrides.at(42).left.x,.014f));
    resetHeat();
    sim.values[L"General.Enabled"] = L"false";
    Runtime rt;
    rt.initialize(&sim);
    power(rt);
    sim.keys[VK_SPACE] = sim.keys['R'] = true;
    rt.update();
    CHECK(!sim.disabled && !sim.starts && !hv.bones);
    rt.shutdown();
    resetHeat();
    sim.values[L"Flight.Enabled"] = L"false";
    sim.values[L"HeatVision.FireKey"] = L"J";
    rt.initialize(&sim);
    power(rt);
    sim.keys[VK_SPACE] = sim.keys['R'] = true;
    rt.update();
    CHECK(!sim.starts && !sim.disabled);
    sim.keys['J'] = true;
    for (int i = 0; i < 50; ++i) rt.update();
    CHECK(hv.damage[3] > 0 && !hv.actions[45] && !hv.actions[140] && sim.gravity);
    rt.shutdown();
    rt.shutdown();
}
void heatTimingTest() {
    Config cfg;
    cfg.laser.ignite = false;
    for (int fps : {30,60,144}) {
        const float dt = 1.f/fps;
        heat::Hits h;
        resetHeat();
        heat::Ray r;
        r.hit = true;
        r.point = {0,20,0};
        r.target = {3,1,42};
        for (int n = 0; n <= fps; ++n) h.continuous(cfg,r,1,n*double(dt));
        CHECK(std::abs(hv.damage[3]-292.5) <= 1);
        CHECK(std::abs(heat::integral(1,cfg.laser)-292.5) < 1.e-6);
        EyeTest t(Mode::Laser,cfg);
        t.press();
        while (t.c.phase() != Phase::Firing) t.tick(dt);
        t.run(fps+1,dt);
        CHECK(hv.damage[3] == 292 && !hv.ignitions);
        CHECK(hv.triangles && hv.lights && hv.bones == 3 && hv.rays == 2*(hv.shots-1));
        const int before = hv.damage[3], polygons = hv.triangles;
        t.release();
        t.run(15);
        CHECK(hv.damage[3] == before && hv.triangles == polygons && !t.c.pending());
        std::printf("DPS %d fps: %.1f integrated, %d applied\n",fps,heat::integral(1,cfg.laser),before);
    }
    EyeTest t;
    t.press();
    CHECK(hv.eyes > 0 && hv.looks == 1 && hv.lights == 2 && !hv.triangles && hv.actions[45] && hv.actions[140]);
    t.run(130);
    CHECK(hv.ignitions == 1 && !hv.enumeration);
    hv.target = 2;
    t.run(102);
    CHECK(near(hv.engine[2],240,1) && hv.dents > 0 && hv.tyres == 1);
    CHECK(hv.endpoints.size() >= 2);
    CHECK(std::abs(hv.endpoints.back().x-hv.endpoints[hv.endpoints.size()-2].x) > .035f);
    hv.target = 20;
    t.run(27);
    CHECK(near(hv.engine[20],60,1) && !hv.explosions);
    hv.target = 0;
    const int flames = sim.flashes;
    t.run(30);
    CHECK(sim.flashes > flames);
    const auto sparks = sim.flashes;
    CHECK(sparks > 0);
    hv.sky = true;
    t.run(60);
    CHECK(sim.flashes <= sparks+1 && !hv.enumeration);
}

void coverTest() {
    for (int mask : {0,1,2,3}) {
        EyeTest t;
        hv.blocked = mask;
        t.press();
        t.run(60);
        CHECK((hv.damage[3] > 0) == (mask != 3));
        if (mask != 3) CHECK(hv.damage[3] == 120);
    }
    for (int tilt : {-90,90}) {
        EyeTest t;
        sim.cameraRot.x = float(tilt);
        hv.eyeless = true;
        t.press();
        t.run(50);
        CHECK(hv.damage[3] && hv.triangles && near(hv.samples.front().x,-.032f));
        CHECK(near(hv.samples.front().y,.095f) && near(hv.samples.front().z,50.755f));
    }
    {
        EyeTest t;
        hv.distance = .24f;
        t.press();
        t.run(30);
        CHECK(hv.damage[3]);
    }
    {
        EyeTest t;
        hv.headless = true;
        t.press();
        t.run(40);
        CHECK(!hv.shots && !hv.triangles && !hv.lights);
    }
    {
        EyeTest t;
        hv.mission = 3;
        t.press();
        t.run(40);
        hv.member = 3;
        hv.mission = -1;
        t.run(40);
        hv.target = 2;
        hv.passenger = 3;
        t.run(40);
        CHECK(hv.damage.empty() && !hv.engine[2] && !hv.ignitions);
    }
}
void sweepTest() {
    {
        resetHeat();
        Config cfg;
        heat::Hits h;
        heat::Ray hit{};
        hit.hit = true;
        hit.target = {2,2,42};
        for (int i=0;i<15;++i) h.continuous(cfg,hit,1,.05*i);
        CHECK(!hv.dents && near(hv.engine[2],168,.1f));
        h.continuous(cfg,hit,1,.75);
        CHECK(hv.dents==1 && near(hv.engine[2],180,.1f));
        hit.target = {3,1,42};
        cfg.slice.split = false;
        for (int i=0;i<12;++i) h.slice(cfg,hit,1);
        CHECK(hv.damage[3]==450);
    }
    EyeTest t(Mode::Slice);
    hv.sweep = true;
    t.press();
    t.run(100);
    CHECK(hv.shots == 1 && hv.damage[3] == 450 && hv.damage[5] == 450 && hv.damage[6] == 450);
    CHECK(sim.flashes && hv.damage.size() == 3 && sim.pushed.size() == 3 && hv.endpoints.front().x < 0);
    CHECK(hv.rays >= 44 && !hv.enumeration);
    t.release();
    hv.endpoints.clear();
    t.press();
    t.release();
    t.run(60);
    CHECK(hv.endpoints.front().x > 0 && hv.damage[5] == 900);
    t.run(10);
    hv.blocked = 3;
    t.press();
    t.run(70);
    CHECK(hv.damage[5] == 900 && hv.shots == 3);
    Config cfg;
    cfg.slice.vertical = true;
    EyeTest vertical(Mode::Slice,cfg);
    hv.target = 2;
    vertical.press();
    vertical.run(40);
    CHECK(near(hv.engine[2],350) && hv.endpoints.front().z < 50 && hv.endpoints.back().z > 51);
    CHECK(near(heat::sweepOffset(.14f,2.2f,1,cfg.slice),0));
}
void blastTest() {
    for (int fps : {30,60,144}) {
        resetHeat();
        heat::Hits h;
        Config cfg;
        heat::Ray hit{};
        hit.hit = true;
        hit.target = {3,1,42};
        hit.point = {0,20,0};
        for (int i=0;i<fps;++i) h.continuous(cfg,hit,1,double(i)/fps,Mode::Blast);
        CHECK(hv.enumeration == 12);
        h.continuous(cfg,hit,1,1.,Mode::Blast);
        CHECK(hv.damage[3]==720 && !hv.bullets);
    }
    {
        EyeTest t(Mode::Blast);
        t.press();
        CHECK(t.c.phase()==Phase::Firing && hv.shots==1);
        t.run(102);
        CHECK(hv.damage[3]==720 && !hv.bullets && hv.enumeration==15);
        const auto before = hv.damage;
        t.release();
        t.run(20);
        CHECK(hv.damage == before && !t.c.pending());
        t.press();
        CHECK(t.c.phase()==Phase::Firing);
    }
    {
        EyeTest t(Mode::Blast);
        hv.blockedWave = true;
        t.blast(100);
        CHECK(hv.areas > 0 && !hv.damage[5] && sim.pushed.size() == 1);
    }
    {
        EyeTest t(Mode::Blast);
        hv.sky = true;
        t.blast(300);
        CHECK(hv.damage.empty() && !hv.enumeration && sim.pushed.empty() && !sim.flashes);
    }
    Config cfg;
    cfg.blast.explode = true;
    EyeTest t(Mode::Blast,cfg);
    hv.target = 2;
    t.blast(500);
    CHECK(hv.explosions == 1 && !hv.engine[2] && !hv.enumeration);
}
void asynchronousTest() {
    {
        resetHeat();
        heat::Probes queue;
        heat::Request r;
        r.owner = 1;
        r.a.start = {0,0,50};
        r.a.end = {0,25,50};
        hv.delay = 2;
        for (int i=0;i<48;++i) CHECK(queue.send(r));
        CHECK(!queue.send(r) && queue.active()==48);
        queue.cancel();
        for (int i=0;i<3;++i) queue.poll(.01*i,.12f);
        CHECK(!queue.active() && !queue.pop(heat::Stage::Camera,r));
    }
    {
        resetHeat();
        heat::Hits h;
        Config cfg;
        hv.distance = 10.f;
        heat::Ray hit{};
        hit.hit = true;
        hit.target = {3,1,42};
        hit.point = {.5f,10.f,sim.position.z+.75f};
        h.continuous(cfg,hit,1,0.,Mode::Blast);
        heat::Request wave{};
        wave.owner = 1;
        wave.waveId = 1;
        wave.intended = {5,1,42};
        wave.a.end = {2,10.f,sim.position.z+.75f};
        h.resolve(cfg,wave,.01);
        CHECK(hv.damage[5]==25);
        h.continuous(cfg,hit,1,.8,Mode::Blast);
        CHECK(hv.enumeration==6);
        h.resolve(cfg,wave,.81);
        CHECK(hv.damage[5]==25);
        h.reset();
        wave.waveId = 2;
        h.resolve(cfg,wave,.82);
        CHECK(hv.damage[5]==25);
    }
    for (int delay : {2,20,-1}) {
        EyeTest t;
        hv.status = delay < 0 ? 0 : 2;
        hv.delay = std::max(delay,0);
        t.press();
        t.run(80);
        CHECK((hv.damage[3] > 0) == (delay == 2));
        if (delay == 2) CHECK(sim.rays[0].reads == 3);
        CHECK(t.c.pending() <= 48);
        const auto count = hv.damage[3];
        t.release();
        t.run(40);
        CHECK(!t.c.pending() && count == hv.damage[3]);
    }
    EyeTest t;
    hv.delay = 3;
    t.press();
    t.run(7);
    hv.target = 5;
    t.release();
    t.press();
    t.run(50);
    CHECK(!hv.damage[3] && hv.damage[5] > 0);
}
void interruptionTest() {
    {
        EyeTest arrows;
        sim.keys['E'] = true;
        arrows.tick();
        sim.keys[VK_LEFT] = true;
        arrows.run(5);
        sim.keys['E'] = false;
        arrows.tick();
        CHECK(arrows.c.mode() == Mode::Electric && hv.actions[37] == 7);
        sim.keys[VK_LEFT] = false;
        sim.keys['E'] = true;
        arrows.tick();
        sim.keys[VK_RIGHT] = true;
        hv.menu = 16;
        arrows.tick();
        sim.keys['E'] = false;
        arrows.tick();
        CHECK(arrows.c.mode() == Mode::Laser);
    }
    for (int i = 0; i < 8; ++i) {
        EyeTest t(Mode::Blast);
        t.press();
        if (i == 0) hv.paused = true;
        if (i == 1) sim.focus = false;
        if (i == 2) sim.dead = true;
        if (i == 3) sim.vehicle = true;
        if (i == 4) hv.swimming = true;
        if (i == 5) ++sim.player;
        if (i == 6) ++hv.model;
        if (i == 7) t.frame.landingRequested = true;
        t.tick();
        CHECK(t.c.phase() == Phase::Idle);
        hv.paused = hv.swimming = sim.dead = sim.vehicle = t.frame.landingRequested = false;
        sim.focus = true;
        t.tick();
        t.release();
        t.run(10);
        CHECK(hv.shots == 1 && hv.damage.empty());
    }
    EyeTest t;
    sim.keys['G'] = true;
    t.run(15);
    CHECK(hv.lights && !hv.shots);
    t.press();
    t.run(10);
    sim.keys['E'] = true;
    hv.menu = 16;
    t.tick();
    hv.menu = 0;
    t.tick();
    sim.keys['E'] = false;
    t.tick();
    CHECK(t.c.mode() == Mode::Slice && t.c.phase() == Phase::Idle && hv.actions[14] && hv.actions[17]);
    t.release();
    t.press();
    sim.keys['E'] = true;
    hv.menu = 17;
    t.tick();
    hv.menu = 0;
    sim.keys['E'] = false;
    t.release();
    t.press();
    CHECK(t.c.mode() == Mode::Laser && t.c.phase() == Phase::Idle);
    t.run(80);
    CHECK(t.c.phase() == Phase::Idle);
}
void energyTest() {
    Config cfg;
    cfg.unlimited = false;
    {
        EyeTest t(Mode::Slice,cfg);
        t.press();
        CHECK(near(t.c.energy(),82));
        t.release();
        t.run(129);
        CHECK(near(t.c.energy(),90));
    }
    cfg.energy.capacity = 32.5f;
    {
        EyeTest t(Mode::Blast,cfg);
        t.press();
        t.run(100);
        CHECK(near(t.c.energy(),.5f));
        t.run(3);
        CHECK(t.c.phase()==Phase::Idle && near(t.c.energy(),0));
    }
    cfg.energy.capacity = 12;
    EyeTest t(Mode::Laser,cfg);
    t.press();
    t.run(57);
    CHECK(near(t.c.energy(),6));
    t.run(60);
    CHECK(t.c.phase() == Phase::Idle && near(t.c.energy(),0));
    t.run(200);
    CHECK(t.c.phase() == Phase::Idle && near(t.c.energy(),12));
}
void demoTest() {
    Config cfg;
    cfg.scale = 0;
    cfg.laser.explode = cfg.blast.explode = true;
    for (auto mode : {Mode::Laser,Mode::Slice,Mode::Blast}) {
        EyeTest t(mode,cfg);
        if (mode == Mode::Blast) t.blast(50);
        else { t.press(); t.run(80); hv.target = 2; t.run(270); }
        CHECK(!hv.ignitions && !hv.explosions && !hv.ragdolls && !hv.enumeration);
        CHECK(hv.triangles && hv.damage.empty() && sim.pushed.empty() && !hv.engine[2]);
    }
    cfg = {};
    cfg.hud = cfg.visuals = false;
    cfg.audio = true;
    cfg.sounds[1] = {"mock","mock"};
    EyeTest t(Mode::Laser,cfg);
    for (int i = 0; i < 100; ++i) {
        t.press();
        t.run(17);
        t.release();
        t.run(3);
        CHECK(!t.c.pending() && hv.playing == i+1 && sim.released == hv.playing);
    }
    CHECK(hv.damage[3] && !hv.lights && !hv.triangles && !sim.flashes);
    t.c.shutdown();
    t.c.shutdown();
    t.c.initialize({},false);
    sim.core = false;
    t.press();
    t.run(60);
    CHECK(hv.triangles && !sim.flashes);
}
void fastLaserTest() {
    EyeTest t;
    t.frame = {1,S::Superboost,333.3333f,1.f/30};
    hv.distance = 100;
    sim.air = true;
    sim.keys['R'] = true;
    for (int i = 0; i < 50; ++i) {
        sim.position.y += t.frame.speed/30;
        t.tick(1.f/30);
        if (i) CHECK(near(hv.samples.back().y,sim.position.y+.095f));
    }
    CHECK(hv.damage[3] > 420 && hv.ignitions == 1 && hv.shots == 50);
    sim.focus = false;
    sim.keys['R'] = false;
    t.tick();
    sim.focus = sim.keys['R'] = true;
    t.run(30);
    CHECK(hv.shots == 50 && t.c.phase() == Phase::Idle);
    t.release();
    t.press();
    CHECK(hv.shots == 51);
    t.frame.landingRequested = true;
    t.release();
    CHECK(t.c.phase() == Phase::Idle);
}

void flightLaserTest() {
    resetHeat();
    sim.air = true;
    Runtime runtime;
    prepareFlight(runtime);
    sim.keys[VK_SPACE] = sim.keys['R'] = true;
    runtime.update();
    CHECK(!sim.gravity);
    sim.keys[VK_SPACE] = false;
    for (int i = 0; i < 20; ++i) runtime.update();
    CHECK(hv.damage[3] > 0);
    sim.keys['W'] = sim.keys[VK_SHIFT] = true;
    for (int i = 0; i < 10; ++i) runtime.update();
    sim.keys[VK_SHIFT] = false;
    runtime.update();
    sim.keys[VK_SHIFT] = true;
    for (int i = 0; i < 100; ++i) runtime.update();
    CHECK(sim.moves > 0 && sim.camera && sim.fov > 60 && hv.bones == 3 && !sim.gravity);
    CHECK(near(hv.samples.back().y,sim.position.y+.095f) && hv.ignitions == 1);
    sim.keys[VK_SHIFT] = false;
    runtime.update();
    CHECK(!sim.gravity && near(hv.samples.back().y,sim.position.y+.095f));
    runtime.shutdown();
    // Перезапуск скрипта в том же игровом мире. Оставляем старые
    // дескрипторы для дочитывания, обнуляем лишь счётчики проверок.
    hv.shots = 0;
    sim.keys['R'] = sim.keys['W'] = false;
    sim.values[L"HeatVision.DefaultMode"] = L"Blast";
    prepareFlight(runtime);
    sim.keys[VK_SPACE] = sim.keys['R'] = true;
    runtime.update();
    CHECK(!sim.gravity);
    sim.keys[VK_SPACE] = false;
    for (int i = 0; i < 50; ++i) runtime.update();
    sim.duckEdge = true;
    sim.keys['R'] = false;
    runtime.update();
    CHECK(hv.shots >= 3 && sim.velocity.z < 0);
    runtime.shutdown();
}
void probeModelTest() {
    // Ненулевой handle с DOES_ENTITY_EXIST=true не гарантирует, что
    // за ним стоит пед или машина с доступной моделью.
    {
        EyeTest t;
        t.press();
        t.tick(); // Есть ответ камеры, но ещё нет подтверждения от глаз.
        CHECK(hv.shots == 2 && hv.rays == 2 && hv.targetModelReads == 0);
        t.tick();
        CHECK(hv.targetModelReads > 0);
    }
    for (int object : {70,71,72,73,74,4}) {
        EyeTest t;
        hv.target = object;
        t.press();
        t.run(30);
        CHECK(!hv.unsafeModelReads);
        CHECK(hv.damage.empty() && hv.triangles && sim.pushed.empty());
        hv.target = 3;
        t.run(40);
        CHECK(hv.damage[3] > 0 && !hv.unsafeModelReads);
    }
    EyeTest t(Mode::Blast);
    hv.target = 71;
    hv.blockedWave = true;
    t.blast(50);
    CHECK(!hv.unsafeModelReads && hv.enumeration == 3 && sim.pushed.empty());
}

void shortcutTest() {
    {
        resetHeat();
        Runtime rt;
        rt.initialize(&sim);
        power(rt);
        CHECK(sim.invincible);
        hv.distance = 8.f;
        sim.keys['T'] = true;
        rt.update();
        CHECK(!sim.pushed.empty() && hv.enumeration == 3);
        rt.update();
        CHECK(hv.enumeration == 3);
        sim.keys['T'] = false;
        for (int i=0;i<32;++i) rt.update();
        sim.pushed.clear();
        hv.blockedWave = true;
        sim.keys['T'] = true;
        rt.update();
        CHECK(sim.pushed.empty() && hv.enumeration == 6);
        power(rt);
        CHECK(!sim.invincible);
        sim.invincible = true;
        power(rt);
        rt.shutdown();
        CHECK(sim.invincible);
    }
    for (int key : {'4','5'}) {
        EyeTest t;
        hv.rifleReady = true;
        sim.keys[key] = true;
        t.press();
        t.run(40);
        CHECK(!hv.bullets && !sim.flames && !hv.ignitions);
        if (key == '4') {
            CHECK(t.c.mode()==Mode::Freeze);
            sim.velocity = xyz(10,0,3);
            t.run(15);
            CHECK(sim.velocity.x < 9 && near(sim.velocity.z,3) && hv.damage.empty());
            t.release();
            t.run(130);
            sim.velocity = xyz(10,0,3);
            t.tick();
            CHECK(near(sim.velocity.x,10));
        } else {
            CHECK(t.c.mode()==Mode::Electric && hv.damage[3]==90 && hv.damage[5]==45);
            CHECK(!hv.dents && !hv.explosions);
        }
    }
    resetHeat();
    Runtime rt;
    rt.initialize(&sim);
    hv.armed = true;
    sim.keys['R'] = true;
    power(rt);
    for (int i=0; i<10; ++i) rt.update();
    CHECK(!hv.shots);
    sim.keys['R'] = false;
    sim.keys['1'] = true;
    for (int i=0; i<20; ++i) rt.update();
    CHECK(!hv.shots && hv.damage.empty() && sim.gravity);
    sim.keys['R'] = true;
    for (int i=0; i<30; ++i) rt.update();
    CHECK(hv.damage[3]>0 && !hv.bullets && sim.gravity && hv.actions[24]);
    sim.keys['R'] = false;
    const int after = hv.damage[3];
    for (int i=0; i<15; ++i) rt.update();
    CHECK(hv.damage[3] == after);
    rt.shutdown();
    CHECK(hv.requests == 0);
    {
        EyeTest t(Mode::Blast);
        hv.rifleReady = true;
        FlightController::keyboard('R',0,0,FALSE,FALSE,FALSE,FALSE);
        FlightController::keyboard('R',0,0,FALSE,FALSE,FALSE,TRUE);
        t.run(120);
        CHECK(!hv.bullets && hv.shots == 1 && hv.damage.empty() && sim.gravity);
    }
    for (int i=0; i<3; ++i) {
        EyeTest t;
        hv.rifleReady = hv.armed = true;
        CHECK(hv.requests == 0);
        sim.keys['1'+i] = true;
        t.tick();
        CHECK(hv.actions[i == 0 ? 157 : i == 1 ? 158 : 160]);
        t.press();
        t.run(55);
        CHECK(sim.gravity && !hv.bullets && hv.damage[3]>0);
        if (i==1) CHECK(hv.damage[3]==450);
        if (i==2) CHECK(hv.typed[heat::kSniper]>=360 && !hv.ignitions);
        t.c.shutdown();
        CHECK(hv.requests == 0);
    }
}
void motionIntegrationTest() {
    // Один и тот же старт из прыжка. Поочерёдно включаем защиту,
    // камеру вблизи препятствия и лучи, затем сравниваем смещение.
    for (int mask=0; mask<8; ++mask) for (int key : {'W','A','S','D'}) {
        resetHeat();
        Runtime rt;
        sim.values[L"Protection.Enabled"] = mask&1 ? L"true" : L"false";
        sim.values[L"Effects.DynamicFovEnabled"] = mask&2 ? L"true" : L"false";
        sim.values[L"HeatVision.Enabled"] = mask&4 ? L"true" : L"false";
        sim.camLag = -1.f;
        prepareFlight(rt);
        sim.air = sim.jumping = true;
        firstSpace(rt);
        sim.jumping = false;
        sim.keys[key] = true;
        sim.keys['R'] = (mask&4) != 0;
        for (int i=0; i<60; ++i) {
            rt.update();
            sim.position.x += sim.velocity.x*.016f;
            sim.position.y += sim.velocity.y*.016f;
        }
        const float dx = float(key=='D')-float(key=='A');
        const float dy = float(key=='W')-float(key=='S');
        CHECK(sim.position.x*dx+sim.position.y*dy > 6.f && !sim.moves);
        CHECK(sim.playing && !sim.gravity && sim.blastGuard == bool(mask&1));
        CHECK(bool(sim.camera) == bool(mask&2));
        CHECK(bool(hv.shots) == bool(mask&4));
        rt.shutdown();
        CHECK(sim.gravity && !sim.camera && !sim.blastGuard && !sim.playing);
    }
}
void splitTest() {
    resetHeat();
    hv.human = true;
    auto joint = [](int bone,float x,float z,float y=0.f) {
        hv.joints[bone] = xyz(x,20.f+y,50.5f+z);
    };
    joint(SKEL_Pelvis,0,0);
    joint(SKEL_Spine3,0,.43f);
    joint(SKEL_Neck_1,0,.54f);
    joint(SKEL_Head,0,.67f);
    for (float sign : {-1.f,1.f}) {
        joint(sign<0 ? SKEL_L_UpperArm : SKEL_R_UpperArm,.19f*sign,.44f);
        joint(sign<0 ? SKEL_L_Forearm : SKEL_R_Forearm,.24f*sign,.15f);
        joint(sign<0 ? SKEL_L_Hand : SKEL_R_Hand,.22f*sign,-.10f);
        joint(sign<0 ? SKEL_L_Thigh : SKEL_R_Thigh,.10f*sign,0);
        joint(sign<0 ? SKEL_L_Calf : SKEL_R_Calf,.12f*sign,-.42f);
        joint(sign<0 ? SKEL_L_Foot : SKEL_R_Foot,.15f*sign,-.83f);
        joint(sign<0 ? SKEL_L_Toe0 : SKEL_R_Toe0,.15f*sign,-.87f,.16f);
    }
    heat::Ray r;
    r.hit = true;
    r.target = {3,1,42};
    r.start = {0,0,50.74f};
    r.point = {0,20,50.74f};
    heat::BodyParts parts;
    CHECK(parts.capture(3,r,6.f));
    for (int i=0;i<60;++i) {
        parts.upper.advance(1.f/60);
        parts.lower.advance(1.f/60);
    }
    CHECK(parts.upper.center.x > parts.lower.center.x+.5f);
    CHECK(parts.upper.center.z > parts.upper.ground && parts.lower.center.z > parts.lower.ground);
    Config cfg;
    heat::Hits hit;
    hit.slice(cfg,r,1);
    CHECK(hv.damage[3]==450);
    hit.split.update(cfg,1,.016f);
    CHECK(!hv.hidden && !hv.triangles);
    hv.fatal = true;
    hit.split.update(cfg,1,.016f);
    CHECK(hv.hidden==1 && hv.triangles>200 && hv.lights==2);
    for (int i=0;i<30;++i) hit.split.update(cfg,1,.1f);
    const int hidden = hv.hidden;
    hit.split.update(cfg,1,.1f);
    CHECK(hv.hidden==hidden);
    for (int mode=0;mode<10;++mode) {
        hv.fatal = false;
        cfg.slice.split = mode != 0;
        cfg.slice.vertical = mode == 1;
        cfg.visuals = mode != 2;
        hv.mission = mode == 3 ? 3 : -1;
        hv.passenger = mode == 4 ? 3 : -1;
        r.hit = mode != 5;
        r.point.z = mode == 6 ? 51.3f : 50.74f;
        if (mode == 9) hv.joints.erase(SKEL_Head);
        hit.split.prepare(cfg,r,1);
        if (mode==7) hit.split.clear();
        if (mode==8) {
            hit.split.update(cfg,1,.1f);
            hit.split.update(cfg,1,.1f);
        }
        hv.fatal = true;
        hit.split.update(cfg,1,.01f);
        CHECK(hv.hidden==hidden);
    }
}
void heatTests() {
    splitTest();
    motionIntegrationTest();
    std::puts("shortcutTest"); shortcutTest();
    std::puts("probeModelTest"); probeModelTest();
    std::puts("heatConfigTest"); heatConfigTest();
    std::puts("heatTimingTest"); heatTimingTest();
    std::puts("coverTest"); coverTest();
    std::puts("sweepTest"); sweepTest();
    std::puts("blastTest"); blastTest();
    std::puts("asynchronousTest"); asynchronousTest();
    std::puts("interruptionTest"); interruptionTest();
    std::puts("energyTest"); energyTest();
    std::puts("demoTest"); demoTest();
    std::puts("fastLaserTest"); fastLaserTest();
    std::puts("flightLaserTest"); flightLaserTest();
}
} // namespace
