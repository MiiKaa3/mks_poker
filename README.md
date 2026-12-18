# mks_poker

A personal poker training app: play full single-table tournaments against AI opponents in the browser, with an AI **tutor** that reviews your hands, flags mistakes and tracks your leaks over time.

Online poker for real money isn't legal in Australia, so practice is otherwise limited to live games. This project is meant to fill that gap with strong opponents and honest feedback.

> **Status:** Phase 0. The project skeleton builds natively (Release and Debug) and to WebAssembly ("hello world" in the browser). There's no poker yet.

---

## Vision

- **Tournament play:** a full single-table tournament with rising blinds, antes, eliminations and payouts.
- **Strong opponents:** bots built from solved preflop charts, push/fold and ICM ranges, and solver-backed postflop play, eventually including a home-grown CFR blueprint.
- **Two table modes:**
  - *GTO table*: near-equilibrium opponents.
  - *Locals table*: exploitable archetypes (nit, calling station, maniac, TAG) to practise spotting and exploiting tendencies, which is what wins in live rec games.
- **Tutor:** post-hand and post-tournament review.
  - A **deterministic judge** (charts, ICM, solver output, equity vs range) decides what was correct and how much EV was lost.
  - An **LLM explainer** turns those facts into coaching. It only interprets numbers it is given and never computes poker maths itself.
  - **Leak tracking** across sessions: VPIP/PFR by position, fold to 3-bet, c-bet frequency, push/fold deviations, EV lost by category.

## Architecture

The key idea is **one C++ codebase with two build targets**:

| Target | Used for |
|---|---|
| **Native** | Offline heavy work: CFR/blueprint training, bulk solver precomputation, testing with sanitizers |
| **WebAssembly** | The app itself, running in the browser as a static site with no backend |

The runtime bots and the training pipeline share the same engine code, so they can't drift apart. Heavy computation happens offline. At play time the bots mostly do lookups and bounded solves.

Planned components:

- **C++20 core:** cards, hand evaluator, equity, game engine (pure state machine), tournament layer, bots, CFR
- **Embind** bindings exposing a clean API to JavaScript
- **Frontend:** Svelte or React, with the bot engine running in a **Web Worker** so the UI never blocks
- **Storage:** IndexedDB (or SQLite compiled to WASM) for hand histories and stats
- **Tutor backend:** LLM API calls through a small proxy (or a locally stored key), so no key ships in client code
- **Native CLI tools** that produce compact, versioned strategy files for the WASM build to load

## Roadmap

### Phase 0: Foundations
- [x] CMake project that builds natively and with Emscripten
- [x] CMake presets (`native-debug`, `native-release`, `wasm`)
- [x] Test framework (Catch2 or GoogleTest)
- [x] ASan/UBSan on native debug builds
- [x] Seedable, deterministic RNG used everywhere: every hand replayable from seed + actions

### Phase 1: Cards and hand evaluation
- [ ] Bitmask card representation (64-bit hands and boards)
- [ ] Hand evaluator written from scratch (a compact perfect-hash approach, no 130 MB lookup tables)
- [ ] Exhaustive verification against a reference, plus native and WASM benchmarks

### Phase 2: Game engine
- [ ] Pure state-machine engine: betting rounds, side pots, all-ins
- [ ] Tournament layer kept separate: blinds, antes, eliminations, payouts
- [ ] Differential testing against [PokerKit](https://github.com/uoftcprg/pokerkit) on random action sequences
- [ ] Invariant tests: chip conservation, pots fully awarded, correct turn order
- [ ] Millions of random hands with zero divergence

### Phase 3: Playable
- [ ] Embind bindings and a Web Worker
- [ ] Basic table UI
- [ ] Simple rule-based bots
- [ ] A full single-table tournament playable start to finish in the browser

### Phase 4: Real bots and the tutor
- [ ] Preflop charts and push/fold/ICM ranges
- [ ] Bot archetypes
- [ ] Hand-history store and deterministic judge
- [ ] LLM explainer and leak dashboard
- [ ] Postflop solving for heads-up pots
- [ ] Home-grown MCCFR blueprint (native training, WASM runtime)

### Design decisions to settle early
1. **Chips:** integers only, never floats, with defined odd-chip split rules.
2. **Action abstraction:** the engine accepts any legal bet size, while bots choose from a discrete set.
3. **Hand-history format:** used by replay, the tutor and tests.
4. **Strategy file format:** compact and versioned, loadable into WASM.

---

## Getting started

### Prerequisites (Arch Linux)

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

### Native build

```bash
cmake --preset native-debug
cmake --preset native-release
cmake --build --preset native-debug
cmake --build --preset native-release
./build/native-debug/mks_poker          # → Hello Native (Debug)!
./build/native-release/mks_poker        # → Hello Native (Release)!
```

### Load the Emscripten environment before WebAssembly Build

Do this once per terminal session before configuring a WASM build. The file must be **sourced**, not executed, so its environment changes apply to your current shell:

```bash
source emsdk_env
```

### WebAssembly build

```bash
cmake --preset wasm
cmake --build --preset wasm
```

This produces `poker.html`, `poker.js` and `poker.wasm` in `build/wasm/`.

### Run in the browser

Browsers won't load `.wasm` from `file://`, so serve the build directory over HTTP:

```bash
./server [port#]                      # → Hello WebAssembly!
```

Then open **http://localhost:8000/poker.html**. Stop the server with Ctrl+C. After a rebuild, just refresh, or hard refresh (Ctrl+Shift+R) if the browser has cached the old `.wasm`.

## Project layout

```
mks_poker/
├── CMakeLists.txt      # Build: engine lib, app, tests (Native, Windows, WebAssembly)
├── CMakePresets.txt    # Build presets: native-debug, native-release, wasm, windows-debug, windows-release
├── src/
│   └── main.cpp        # Entry point (hello world for both targets)
│   └── engine/         # mks_poker engine library  
│       └── core.cpp    # Engine core
│       └── core.hpp  
│       └── random.cpp  # Deterministic cross platform PRNG
│       └── random.hpp  
├── tests/
│   └── CMakeLists.txt  # Catch2 + CTest setup
│   └── test_sanity.cpp # Is Catch2 Functional?
│   └── test_random.cpp # Are the rng and statistics functions correct?
├── emsdk_env           # Source this to load Emscripten into your shell
├── server              # Local dev server (localhost only)
├── .gitignore
└── README.md
```

## Useful references

- [TexasSolver](https://github.com/bupticybee/TexasSolver): open-source postflop GTO solver
- [OpenSpiel](https://github.com/google-deepmind/open_spiel): reference CFR / MCCFR / Deep CFR implementations
- [PokerKit](https://github.com/uoftcprg/pokerkit): Python poker engine, used here as a test oracle
- [RLCard](https://github.com/datamllab/rlcard): RL toolkit for card games
- [Emscripten docs](https://emscripten.org/docs/)

## AI acknowledgement

Project planning, architecture discussion, the initial build setup was developed with help from Claude (Anthropic), used as a planning and learning assistant. All design decisions are my own, and all code in this repository was written and maintained by me.

Files fully generated by Claude:

- README.md
- CMakeLists.txt
- CMakePresets.json
- tests/
