# BigDickDonalds

Open-source, computational reverse-engineering of fast-food classics—engineered for home kitchens, superior ingredient quality, lower cost, and full humanoid/manipulator automation via [`bcroner/GrabABot`](https://github.com).

## System Architecture

```mermaid
flowchart LR
    A[Recipe & Maillard Spec JSON] --> B[C++20 Culinary Engine]
    B --> C[Thermal & Chemical Targets]
    C --> D[GrabABot Kinematics Bridge]
    D --> E[Griddle / Fryer / Dispenser Actuators]
```

## Core Modules
* **`include/bdd/` & `src/engine/`**: C++20 deterministic thermal curves, emulsion ratios, brine salinity, and Maillard reaction kinetic solvers.
* **`recipes/`**: Machine-readable formulations (Smash Patties, Tallows & Fries, Secret Sauce Emulsions, Breakfast Stacks).
* **`robots/graba_bot/`**: Python/JSON-RPC trajectory and end-effector command bridge for `bcroner/GrabABot`.

## Build & Run (macOS)

```bash
cmake -B build -DCMAKE_CXX_STANDARD=20
cmake --build build -j
./build/bdd_cli --menu
```

## License
Licensed under the **GNU Affero General Public License v3.0 or later (AGPL-3.0-or-later)**. See `LICENSE`.
