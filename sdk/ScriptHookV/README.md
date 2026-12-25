# ScriptHookV SDK

Place the official ScriptHookV SDK files in this directory.

Expected layout:

```
sdk/ScriptHookV/
├── inc/
│   └── main.h
└── lib/
    └── ScriptHookV.lib
```

Configure CMake with:

```powershell
cmake -S . -B build -DSCRIPHOOKV_SDK_DIR="$PWD/sdk/ScriptHookV"
```

The SDK itself is not included in this repository. Obtain it from the official ScriptHookV distribution and copy its `inc` and `lib` folders here.
