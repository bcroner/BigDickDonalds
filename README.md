# BigDickDonalds

Open-source, computational reverse-engineering of fast-food classics—engineered for home kitchens, superior ingredient quality, lower cost, and full humanoid/manipulator automation via [`bcroner/GrabABot`](https://github.com).

## System Architecture

```mermaid
flowchart LR
    A[C++20 Culinary & Thermal Engine] --> B{GrabABot Transport Router}
    B -->|UDP 5570| C[GrabABot Kernel Loop]
    B -->|ROS2| D[/grababot/culinary/trajectory]
    B -->|gRPC| E[TrajectoryService RPC]
    B -->|WebSockets| F[JSON-RPC Stream]
    B -->|Serial/CAN| G[STM32 / ESP32-RISC-V Actuators]
```

## Full Menu Catalog (`v0.2.0`)

| Category | Item ID | Home Cost | Key Automation Telemetry |
| :--- | :--- | :---: | :--- |
| **Burgers & Fries** | `double_quarter_smash` | $2.45 | 232°C griddle, 140 N smash force |
| **Burgers & Fries** | `tallow_shoestring_fries` | $0.68 | 77°C dextrose brine, -18°C dry, 191°C tallow finish |
| **Burgers & Fries** | `secret_emulsion_sauce` | $0.32 | 8,500 RPM shear emulsification |
| **Breakfast Griddle** | `sausage_egg_mcmuffin` | $1.15 | 148°C steam-ring egg, 190°C sage sausage sear |
| **Breakfast Griddle** | `maple_mcgriddle_stack` | $1.38 | 178°C griddle + Grade-A maple crystal injection |
| **Chicken & Emulsions** | `tempura_chicken_nuggets` | $1.42 | 1.5°C collagen emulsion, 80 N die stamp, 185°C fry |
| **Chicken & Emulsions** | `buttermilk_crispy_mcchicken` | $1.65 | 175°C sealed pressure-fry thigh fillet |
| **Frozen Thermodynamics** | `overrun_vanilla_mcflurry` | $0.92 | -6.5°C 45%-overrun churn, 420 RPM planetary fold |
| **McCafe Calibration** | `mccafe_caramel_macchiato` | $0.78 | 260 µm grind, 147 N tamp, 93.2°C @ 9.0 bar extraction |

## Build & Run (macOS)

```bash
cmake -B build -DCMAKE_CXX_STANDARD=20 && cmake --build build -j
./build/bdd_cli --menu
python3 robots/graba_bot/bridge.py mccafe_caramel_macchiato --protocol serial_can
```

## License
Licensed under the **GNU Affero General Public License v3.0 or later (AGPL-3.0-or-later)**. See `LICENSE`.

## Nutritional Macros, Cost-per-Calorie & Batch Grocery BOM (`--bom`)

Generate consolidated grocery shopping lists, total macros, sodium, and energy-efficiency metrics (`kcal/$` and `g protein/$`) for any multi-item batch:

```bash
./build/bdd_cli --bom double_quarter_smash:4 tallow_shoestring_fries:4 secret_emulsion_sauce:2
./build/bdd_cli --bom sausage_egg_mcmuffin:6 mccafe_caramel_macchiato:6 --json
```

## Interactive 3D Order Console (`v0.5.0`)

`bdd_kitchen_sim` embeds `bdd_engine` directly inside the Dear ImGui HUD with one-click buttons for all 9 menu items, multi-item combo batches, adjustable time-scale playback (`1x`–`60x`), and an emergency queue clear—while simultaneously listening for external UDP packets on port `5570`.

## Docker & Fleet Deployment (`v1.2.0`)

Run the containerized C++20 `.bdb` telemetry exporter and `GrabABot` fleet replay bridge via Docker Compose:

```bash
docker compose up --build
```

## Docker & Fleet Deployment (`v1.2.0`)

Run the containerized C++20 `.bdb` telemetry exporter and `GrabABot` fleet replay bridge via Docker Compose:

```bash
docker compose up --build
```
