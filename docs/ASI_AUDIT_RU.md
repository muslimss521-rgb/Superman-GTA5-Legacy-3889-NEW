# Анализ Superman.asi перед переносом

## Проверенный файл

- Имя: `Superman.asi`
- Размер: 2,657,543 байта
- Формат: PE32+ / Windows x64 (AMD64)
- SHA-256: `0c8ffd1c4703fa40594573a1db23f7e38c28ae9382d760cee6812339ef5b4928`
- В импортах найдены `ScriptHookV.dll`-экспорты, которые ASI разрешает динамически, а также XAudio2 DLL names и функции Windows.

## Функции, подтверждённые встроенными строками и настройками

- Полёт: hover/cruise/supersonic, ускорение, вертикальное движение, торможение/drag, наклон в поворотах, sonic boom, столкновения и отбрасывание педов.
- Посадка: ударная волна с радиусом, силой, подъёмом, тряской камеры.
- Силы: freeze breath, super breath, lift/throw, ground pound, thunder clap, tornado, super jump, solar flare, piledrive.
- Зрение: X-Ray, telescope, super hearing.
- Bullet Time: замедление времени, видимые трассеры, deflect/blow-away/laser-snipe механики.
- Бой: target lock, homing lunge, combo, uppercut, paired hits, synced takedowns, piledrive.
- Пять лазеров: Heat Vision, Plasma Arc, Solar Flare, Pulse Cannon, Cryo Beam.
- Интерфейс: HUD, прицел, индикаторы перезарядки/перегрева, уведомления.
- Анимации и звуки: отдельные animation dictionary/clip настройки и папка `Superman_SFX`; встроенные строки указывают, что WAV-файлы ожидаются рядом с ASI, а не обязательно упакованы внутрь бинарника.

## Значения лазеров, найденные в бинарнике

| Режим | Урон педам/с | Урон машинам/с | Режим |
|---|---:|---:|---|
| Heat Vision | 1600 | 2600 | непрерывный, melt |
| Plasma Arc | 250 | 1600 | непрерывный, chain |
| Solar Flare | 900 | 3000 | непрерывный, EMP |
| Pulse Cannon | 0 | 0 | импульс каждые 320 мс, explosive |
| Cryo Beam | 0 | 0 | cryo/freeze, без урона |

Дополнительные параметры, найденные в конфигурации:
- Heat Vision: Heavy Sniper, BulletDamage 120, VehicleDamageMult 4.5, VehicleDeform=true, VehicleExplode=false, MeltTimeMs=900, IgniteAfterMs=80.
- Plasma Arc: Railgun, ExplosionType=18, интервал 140 мс, VehicleDamageMult=2.2, цепная дуга до 3 целей в радиусе 9 м.
- Solar Flare: Firework, ExplosionType=3, интервал 500 мс, EMP радиус 18 м на 20 секунд, VehicleDamageMult=4.0.
- Pulse Cannon: Grenade Launcher, PulseMs=320, ExplosionType=5, VehicleDamageMult=5.0.
- Cryo Beam: Snowball, FreezePermanent=true, FreezeLimbs=true.

## Настройки общих систем, найденные в бинарнике

- Полёт: CruiseSpeed 45 м/с, SupersonicSpeed 170 м/с, VerticalSpeed 22 м/с, Acceleration 0.06, HoverDrag 0.12, BankAngle 35°.
- Посадка: ShockwaveMinSpeed 18 м/с, ShockRadius 14 м, ShockForce 28, ShockLift 12.
- Freeze Breath: дальность 16 м, угол 32°, длительность заморозки 12 секунд; тушение огня включено.
- Super Breath: дальность 25 м, угол 30°, сила по педам 50, по машинам 150.
- Bullet Time: TimeScale 0.2; видимые трассеры включены; скорость 26 м/с; deflection включён.
- Cooldowns: ThunderClap 6 с, GroundPound 4 с, Piledrive 12 с, SolarFlare 25 с, Takedown 2.5 с, Uppercut 3 с, BulletTime 15 с.
- Overheat: включён общий флаг, лазерный лимит 5 с / охлаждение 4 с; дыхание 6 с / охлаждение 3.5 с. В бинарнике есть отдельный флаг `LaserEnabled`, поэтому общий флаг и перегрев лазеров различаются.

## Сверка с исходниками репозитория

Ветка `main` была восстановлена из последнего сохранённого исходного состояния проекта, при этом папка `anims/` сохранена. Это возвращает C++-модули, ScriptHookV SDK, CMake и workflow сборки.

Текущая исходная реализация уже содержит полёт, пять лазеров, основные силы, зрение, HUD, кулдауны, звуки и защиту от парашютной анимации. Однако сверка исходников выявила неполный перенос относительно ASI: в частности, модуль боя в исходниках не содержит полной реализации target lock / paired hits / synced takedowns, а лазерный модуль использует прямое нанесение урона и не реализует переключение на режим настоящих игровых пуль через `DamageMode=1`.

## Ограничение анализа

`.asi` — скомпилированный бинарник, а не исходный C++. Из него можно достоверно извлечь PE-структуру, строки, встроенные значения конфигурации, импорты и часть ресурсов. Полный исходный C++ и точный алгоритм каждой функции восстановить только из этого файла нельзя. Поэтому оставшиеся функции нужно переносить как новую совместимую реализацию, а не выдавать реконструкцию за оригинальный исходный код.

Этот документ фиксирует результаты анализа и разницу, которую нужно закрыть следующим этапом. Сам бинарник не подменяет исходники и не добавлен как исполняемый файл в проект.
