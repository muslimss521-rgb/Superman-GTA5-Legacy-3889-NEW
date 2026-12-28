# BlackWhite · GTA V Legacy x64

[Сборка с одним ASI, настройками и 37 клипами в одном YCD](dist/BlackWhite.zip) · [Установка и управление](docs/FULL_RU.md)

Игровая цель Superman собирает самостоятельную реализацию C++17 из src/blackwhite/blackwhite.cpp. Внешний ASI для сборки не требуется. В профиле 31 раздел и 515 параметров. Лазеры действуют до отпускания R без оружейных снарядов. Взрыв при попадании создаёт только Pulse Cannon (Num 4). По умолчанию в HUD стрелка. В игре требуется ScriptHookV, ASI Loader и регистрация словаря gtaxdev@flight.

## Сборка для Windows

В терминале Visual Studio 2022 x64 с установленным Windows SDK выполните

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DFLIGHT_HOST_TESTS=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
python tools/full_profile.py build/Release/Superman.asi dist/BlackWhite.zip
```

Сборка кладёт Superman.ini рядом с ASI. Карта анимаций выводится командой `python tools/flight_dictionary.py`. Для обновления встроенных значений по умолчанию или добавления вызовов SDK запустите `python src/blackwhite/generate.py` перед сборкой. Для изменения существующих настроек игры достаточно правки INI. Имена разделов и ключей сохраняйте.

## Тестирование

```sh
g++ -std=c++17 tests/blackwhite.cpp -o blackwhite_tests
./blackwhite_tests
```

Тест blackwhite проверяет вызов всех 37 клипов и исполняет новый игровой цикл с имитацией ScriptHookV. Тесты flight и heat_vision относятся к сохранённым исходникам предыдущей реализации, которые в новый ASI не линкуются. Приложенный экспериментальный бинарник собран под Win64 через GCC с Microsoft ABI, LLVM COFF и GNU ld. Результат внутри GTA V пока не проверен.
