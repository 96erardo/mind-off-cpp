# mind-off-cpp

![Game Title](/assets/textures/screenshot_title.png)
![In Office View](/assets/textures/screenshot_office.png)
![In Game View](/assets/textures/screenshot_game.png)


`mind-off-cpp` is a Windows game prototype written in C++17. It starts in a
single-player Pong match against a computer opponent, with scripted dialogue
and sprite animations. The repository also contains a menu and an office scene.
The game engine uses SFML for rendering and input and yaml-cpp to load scene
definitions from `assets/config/`.

## Prerequisites

- Windows and Visual Studio 2026 with the **Desktop development with C++**
  workload, the MSVC `v145` toolset, and a Windows SDK. [MSVC toolset documentation](https://learn.microsoft.com/en-us/cpp/overview/what-s-new-for-msvc?view=msvc-180)
- Git to clone the project and the yaml-cpp source.
- CMake 4.2 or later on `PATH` to build yaml-cpp with the Visual Studio 2026
  generator. [CMake generator documentation](https://cmake.org/cmake/help/v4.2/generator/Visual%20Studio%2018%202026.html)

## Set up dependencies

Git tracks the game assets and ignores `dependencies/`, so a fresh clone needs
a local copy of each library. The steps below use **Debug | x86** in the
solution, which maps to **Debug | Win32** in the C++ project. Both libraries
must be 32-bit.

1. Download the **Visual C++ 17 (2022), 32-bit** package for SFML 3.1.0. Extract
   it so `include/`, `lib/`, and `bin/` are directly inside
   `dependencies/SFML-3.1.0/`. [SFML 3.1.0 downloads](https://www.sfml-dev.org/download/sfml/3.1.0/)
2. Build yaml-cpp 0.9.0 as a static library with the Debug MSVC runtime (`/MDd`).
   Run the following in PowerShell from the repository root. [yaml-cpp 0.9.0 release](https://github.com/jbeder/yaml-cpp/releases/tag/yaml-cpp-0.9.0)

   ```powershell
   $yamlSource = 'dependencies/yaml-cpp-src'
   $yamlBuild = 'dependencies/yaml-cpp-build'
   $yamlDestination = 'dependencies/YAML-CPP-0.9.0'

   git clone --branch yaml-cpp-0.9.0 --depth 1 https://github.com/jbeder/yaml-cpp.git $yamlSource
   cmake -S $yamlSource -B $yamlBuild -G 'Visual Studio 18 2026' -A Win32 `
     -DYAML_BUILD_SHARED_LIBS=OFF -DYAML_MSVC_SHARED_RT=ON `
     -DYAML_CPP_BUILD_TESTS=OFF -DYAML_CPP_BUILD_TOOLS=OFF
   cmake --build $yamlBuild --config Debug --target yaml-cpp

   New-Item -ItemType Directory -Force -Path "$yamlDestination/include", "$yamlDestination/lib/Debug" | Out-Null
   Copy-Item -Path "$yamlSource/include/yaml-cpp" -Destination "$yamlDestination/include" -Recurse -Force
   Copy-Item -LiteralPath "$yamlBuild/Debug/yaml-cppd.lib" -Destination "$yamlDestination/lib/Debug/"
   ```

The solution expects this layout for the Debug build.

```text
dependencies/
  SFML-3.1.0/
    bin/                  SFML runtime DLLs
    include/SFML/         SFML headers
    lib/                  SFML import libraries, including sfml-graphics-d.lib
  YAML-CPP-0.9.0/
    include/yaml-cpp/     yaml-cpp headers
    lib/Debug/
      yaml-cppd.lib
```

## Build and run in Visual Studio

1. Open `mind-off-cpp.slnx`. Select **Debug** and **x86** in the solution
   toolbar. If needed, right-click `mind-off-cpp` in Solution Explorer and
   choose **Set as Startup Project**.
2. In the project's **Properties → Configuration Properties → Debugging**,
   set **Working Directory** to `$(ProjectDir)`. The game loads `assets/`
   relative to this directory. [Visual Studio C++ debugging settings](https://learn.microsoft.com/en-us/visualstudio/debugger/project-settings-for-a-cpp-debug-configuration)
3. Choose **Build → Build Solution** (`Ctrl+Shift+B`). The executable is
   written to `Debug/mind-off-cpp.exe` with the default x86 settings.
4. Copy the Debug SFML DLLs next to the executable. From the repository root,
   run the following in PowerShell.

   ```powershell
   Copy-Item -Path 'dependencies/SFML-3.1.0/bin/sfml-*-d-3.dll' -Destination 'Debug/'
   ```

5. Press `F5` to run with the debugger or `Ctrl+F5` to run without it. In
   Pong, use `W` / `S` or the up and down arrow keys to move the paddle.
   Press `Enter` or `Space` to advance dialogue.

### Other configurations

- **x64** uses the same dependency paths. Install the 64-bit SFML package and
  build yaml-cpp in a separate CMake build directory with `-A x64`, then put
  the matching headers and libraries in the paths above.
- **Release** expects `yaml-cpp.lib` in `dependencies/YAML-CPP-0.9.0/lib/Release/`.
  Build yaml-cpp with `--config Release` and copy the library from the CMake
  build directory's `Release/` subfolder. In the project properties, remove
  `SFML_STATIC` to match the configured SFML import libraries and copy the
  Release `sfml-*-3.dll` files without the `-d-` suffix next to the executable.

For Debug x64 and both Release configurations, add `YAML_CPP_STATIC_DEFINE`
under **C/C++ → Preprocessor → Preprocessor Definitions** when using the
static yaml-cpp build above.
