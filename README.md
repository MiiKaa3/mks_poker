# mks_poker

A personal poker training app: play full single-table tournaments against AI opponents, natively on desktop or in the browser, with an AI **tutor** that reviews your hands, flags mistakes and tracks your leaks over time.

Online poker for real money isn't legal in Australia, so practice is otherwise limited to live games. This project is meant to fill that gap with strong opponents and honest feedback.

> **Status:** Phase 0 complete. The project builds for native Linux (Debug with sanitizers, and Release), Windows (MSVC presets) and WebAssembly. A deterministic, cross-platform RNG is implemented and verified by a Catch2 test suite that passes identically on native and WASM. There's no poker yet: Phase 1 (cards and hand evaluation) is next.

---

## Vision

- **Tournament play:** a full single-table tournament with rising blinds, antes, eliminations and payouts.
- **Strong opponents** assembled from existing tools and solved maths rather than a trained model:
  - preflop charts by position and stack depth
  - push/fold and ICM ranges for short stacks
  - postflop play backed by an open-source solver ([TexasSolver](https://github.com/bupticybee/TexasSolver)), precomputed offline for common spots
  - heuristics on top for everything else
- **Two table modes:**
  - *GTO table*: near-equilibrium opponents.
  - *Locals table*: exploitable archetypes (nit, calling station, maniac, TAG) to practise spotting and exploiting tendencies, which is what wins in live rec games.
- **Tutor:** post-hand and post-tournament review.
  - A **deterministic judge** (charts, ICM, solver output, equity vs range) decides what was correct and how much EV was lost.
  - An **LLM explainer** turns those facts into coaching. It only interprets numbers it is given and never computes poker maths itself.
  - **Leak tracking** across sessions: VPIP/PFR by position, fold to 3-bet, c-bet frequency, push/fold deviations, EV lost by category.

## Architecture

**One C++20 codebase, three targets:**

| Target | Used for |
|---|---|
| **Native Linux** | Development and testing (Debug with ASan + UBSan), benchmarks and offline precomputation (Release), desktop app |
| **Windows (MSVC)** | Desktop app |
| **WebAssembly** | The same app in the browser, as a static site with no backend |

**The engine is the engine, the graphics are the graphics, and `main` stitches them together:**

- **`mks_poker_engine`:** a pure C++ library containing cards, the hand evaluator, equity, the game engine (a pure state machine), the tournament layer, bots and the RNG. It has no graphics or platform dependencies, so it's fast to test headlessly and can run anywhere: the app, tests, offline tools, or a background thread.
- **App:** **SDL3** for windowing, input and 2D drawing (the table, cards, chips), with **Dear ImGui** for widgets (bet controls, tutor panel, stats, debug tools). Only the app links them.
- **`main`:** stays thin. If game/UI glue grows, it moves into its own app/controller layer.

Other planned pieces:

- **Determinism:** every hand is replayable from a seed plus the action list. All randomness goes through the engine's own RNG, never through implementation-defined `<random>` distributions (which differ between libstdc++, libc++ and MSVC).
- **Strategy data:** solver and chart output, precomputed natively and shipped as compact, versioned files the app loads.
- **Tutor HTTP:** LLM API calls behind a platform interface (Emscripten fetch in the browser, an HTTP library natively), with no API key shipped in client code.
- **Storage:** hand histories and stats, in a format shared by replay, the tutor and tests.

## Roadmap

### Phase 0: Foundations ✅
- [x] CMake project that builds natively and with Emscripten
- [x] Engine split into a static library (`mks_poker_engine`) linked by the app and tests
- [x] CMake presets: `native-debug`, `native-release`, `wasm`, `windows-debug`, `windows-release`, plus test and workflow presets
- [x] Per-compiler strict warnings (`-Wall -Wextra -Wpedantic` / `/W4`)
- [x] ASan/UBSan on native debug builds (ASan on MSVC debug)
- [x] Test framework: Catch2 v3 via FetchContent, run through CTest (WASM tests run under Node)
- [x] Seedable, deterministic, cross-platform RNG: `mt19937` seeded via `seed_seq` (full 64-bit seed), unbiased `uniform(n)`, Fisher–Yates shuffle over any random-access range, verified by golden-value and statistical tests on native and WASM
- [x] Verify the Windows presets on real hardware

### Phase 1: Cards and hand evaluation
- [ ] Bitmask card representation (64-bit hands and boards)
- [ ] Hand evaluator written from scratch (a compact perfect-hash approach, no 130 MB lookup tables)
- [ ] Exhaustive verification against a reference, plus native and WASM benchmarks (Catch2 `BENCHMARK`)

### Phase 2: Game engine
- [ ] Pure state-machine engine: betting rounds, side pots, all-ins
- [ ] Tournament layer kept separate: blinds, antes, eliminations, payouts
- [ ] Seed derivation (`derive(seed, stream, index)`): per-hand seeds and independent streams for the deck and each bot
- [ ] Differential testing against [PokerKit](https://github.com/uoftcprg/pokerkit) on random action sequences
- [ ] Invariant tests: chip conservation, pots fully awarded, correct turn order
- [ ] Millions of random hands with zero divergence

### Phase 3: Playable
- [ ] SDL3 + Dear ImGui app shell, using SDL's main callbacks so one loop works natively and in the browser
- [ ] Basic table UI, laid out relative to screen size
- [ ] Simple rule-based bots
- [ ] A full single-table tournament playable start to finish, natively and in the browser
- [ ] `wasm-debug` preset (assertions and source maps) for browser-side debugging

### Phase 4: Real bots and the tutor
- [ ] Preflop charts and push/fold/ICM ranges
- [ ] Bot archetypes
- [ ] Postflop solving for heads-up pots (TexasSolver, precomputed natively)
- [ ] Hand-history store and deterministic judge
- [ ] LLM explainer and leak dashboard

### Stretch goals
- [ ] Own CFR implementation: Kuhn and Leduc poker to learn it, then push/fold with ICM as a practical use
- [ ] Mobile: Android (and iOS, which needs a Mac) via SDL3, or a touch-friendly WASM build installed as a web app

### Design decisions to settle early
1. **Chips:** integers only, never floats, with defined odd-chip split rules.
2. **Action abstraction:** the engine accepts any legal bet size, while bots choose from a discrete set.
3. **Hand-history format:** used by replay, the tutor and tests.
4. **Strategy file format:** compact and versioned.

---

## Getting started

### Prerequisites

**Arch Linux:**

```bash
sudo pacman -S --needed base-devel cmake ninja git python
```

Emscripten via the official emsdk:

```bash
git clone https://github.com/emscripten-core/emsdk.git ~/.local/share/emsdk
cd ~/.local/share/emsdk
./emsdk install latest
./emsdk activate latest   # only needed once (and after installing a new version)
```

**Windows:** Visual Studio or the Build Tools with the "Desktop development with C++" workload (includes CMake and Ninja).

The first configure of any preset downloads Catch2 (pinned to v3.16.1), so it needs internet access once.

### List the presets

```bash
cmake --list-presets
```

Only the presets for your platform are shown: native presets on Linux, Windows presets on Windows. `wasm` is available everywhere.

### Native build (Linux)

```bash
cmake --preset native-debug
cmake --build --preset native-debug
./build/native-debug/mks_poker          # → Hello Native (Debug)!

cmake --preset native-release
cmake --build --preset native-release
./build/native-release/mks_poker        # → Hello Native (Release)!
```

`native-debug` builds with ASan + UBSan for development and tests. `native-release` builds with `-O3 -march=native` for benchmarks and precomputation.

### Windows build

From a **Developer PowerShell / x64 Native Tools prompt** (so `cl` is on the `PATH`, and the ASan runtime DLL can be found):

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
.\build\windows-debug\mks_poker.exe     # → Hello Windows (Debug)!
```

Use `windows-release` for an optimised build.

### WebAssembly build

Load the Emscripten environment first, once per terminal session. emsdk's script must be **sourced**, not executed, so its environment changes apply to your current shell. The `wasm` preset finds Emscripten through the `EMSDK` variable it sets:

```bash
source ~/.local/share/emsdk/emsdk_env.sh    # adjust to wherever you installed emsdk
cmake --preset wasm
cmake --build --preset wasm
```

This produces `mks_poker.html`, `mks_poker.js` and `mks_poker.wasm` in `build/wasm/`.

### Run in the browser

Browsers won't load `.wasm` from `file://`, so serve the build directory over HTTP. Any static file server works, for example Python's built-in one:

```bash
python3 -m http.server 8000 --bind 127.0.0.1 --directory build/wasm
```

Then open **http://localhost:8000/mks_poker.html** (→ Hello WebAssembly!). `--bind 127.0.0.1` keeps the server local to your machine. Stop the server with Ctrl+C. After a rebuild, just refresh, or hard refresh (Ctrl+Shift+R) if the browser has cached the old `.wasm`.

### Tests

The whole cycle (configure, build, test) in one command:

```bash
cmake --workflow --preset native-debug  # or native-release, wasm, windows-debug, windows-release
```

Or step by step after a change:

```bash
cmake --build --preset native-debug
ctest --preset native-debug
```

Run the test executable directly for Catch2's own output, and filter by tag:

```bash
./build/native-debug/tests/mks_poker_tests              # everything
./build/native-debug/tests/mks_poker_tests "[golden]"   # golden-value tests only
node build/wasm/tests/mks_poker_tests.js                # WASM tests under Node
```

The `build/` directory is disposable: delete it and re-run the presets to recreate it.

## Project layout

```
mks_poker/
├── CMakeLists.txt          # Build: engine lib, app, tests; per-compiler warnings; Emscripten HTML output
├── CMakePresets.json       # Configure/build/test/workflow presets: native-debug, native-release, wasm, windows-debug, windows-release
├── src/
│   ├── main.cpp            # Entry point: reports platform and build type
│   └── engine/             # mks_poker_engine library (no graphics or platform dependencies)
│       ├── core.cpp        # Engine core (placeholder)
│       ├── core.hpp
│       ├── random.cpp      # Deterministic cross-platform RNG
│       └── random.hpp      # RNG interface, including the generic shuffle
├── tests/
│   ├── CMakeLists.txt      # Catch2 (pinned) + CTest setup
│   ├── test_sanity.cpp     # Smoke test: is Catch2 functional?
│   └── test_random.cpp     # RNG golden-value (cross-platform) and statistical tests
├── .gitignore
└── README.md
```

## Useful references

- [TexasSolver](https://github.com/bupticybee/TexasSolver): open-source postflop GTO solver
- [OpenSpiel](https://github.com/google-deepmind/open_spiel): reference CFR / MCCFR / Deep CFR implementations
- [PokerKit](https://github.com/uoftcprg/pokerkit): Python poker engine, used here as a test oracle
- [RLCard](https://github.com/datamllab/rlcard): RL toolkit for card games
- [Catch2](https://github.com/catchorg/Catch2): test framework
- [SDL3](https://github.com/libsdl-org/SDL) and its [Emscripten notes](https://wiki.libsdl.org/SDL3/README-emscripten)
- [Dear ImGui](https://github.com/ocornut/imgui): immediate-mode UI library
- [Emscripten docs](https://emscripten.org/docs/)

## AI acknowledgement

Project planning, architecture discussion, and the initial build setup were developed with help from Claude (Anthropic), used as a planning and learning assistant. All design decisions are my own, and all code in this repository was written and maintained by me.

Files fully generated by Claude:

- README.md
- CMakeLists.txt
- CMakePresets.json
- tests/
