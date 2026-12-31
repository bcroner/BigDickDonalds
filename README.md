# BigDickDonalds

Open-source, computational reverse-engineering of fast-food classics—engineered for home kitchens, superior ingredient quality, lower cost, and full humanoid/manipulator automation via [`bcroner/GrabABot`](https://github.com/bcroner/GrabABot).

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

## Full Menu Catalog (`v1.5.0`)

481 recipes across 98 menus: 97 restaurant chains plus Sophie's Bakeries. The full list, with cost and calories for each recipe, is in [`docs/MENU.md`](docs/MENU.md).

| Style | Menus |
| :--- | :--- |
| **Burgers** | McDonald's, Burger King, Wendy's, Jack in the Box, Carl's Jr. / Hardee's, In-N-Out, Five Guys, Shake Shack, Whataburger, Sonic, White Castle, Krystal, Culver's, Dairy Queen, A&W, Freddy's, Steak 'n Shake, Checkers / Rally's, Smashburger, The Habit, Fatburger, Red Robin, Cook Out |
| **Hot dogs** | Wienerschnitzel, Nathan's Famous, Portillo's, Hot Dog on a Stick |
| **Mexican** | Del Taco, Taco Bell, Chipotle, Qdoba, El Pollo Loco, Taco John's, Taco Cabana, Rubio's, Moe's |
| **Chicken** | Buffalo Wild Wings, Wingstop, KFC, Popeyes, Chick-fil-A, Raising Cane's, Zaxby's, Church's, Bojangles, Dave's Hot Chicken, Jollibee, Boston Market, Slim Chickens |
| **Subs, pizza and pasta** | Subway, Jersey Mike's, Jimmy John's, Firehouse, Quiznos, Potbelly, Arby's, Panera, Schlotzsky's, Pizza Hut, Domino's, Little Caesars, Papa Johns, Papa Murphy's, Sbarro, Cicis, Fazoli's, Costco Food Court |
| **Asian, halal and seafood** | Panda Express, Yoshinoya, Sarku Japan, The Halal Guys, Long John Silver's, Captain D's, Red Lobster |
| **Coffee, bakery and dessert** | Dunkin', Starbucks, Tim Hortons, Krispy Kreme, Cinnabon, Auntie Anne's, Wetzel's, Crumbl, Mrs. Fields, Baskin-Robbins, Cold Stone, Ben & Jerry's, Jamba, Orange Julius, Smoothie King, Tropical Smoothie |
| **Diners, barbecue and convenience** | IHOP, Denny's, Waffle House, Cracker Barrel, Dickey's, Wawa / Sheetz, 7-Eleven |

```bash
./build/bdd_cli --chains
./build/bdd_cli --menu --chain "Carl's Jr."
./build/bdd_cli --menu --search "chili cheese"
./build/bdd_cli --menu --category sauces_and_dips
./build/bdd_cli --info ws_chicago_dog     # ingredients, method, macros, allergens
```

### Before you cook

- These are original formulations modelled on well-known menu items, not the chains' actual recipes. They have not been kitchen-tested yet, so taste and adjust.
- Cost, macros and allergens are estimates from the ingredient library. Allergens cover the listed ingredients only: check the labels on what you buy, and remember that a shared fryer or griddle carries allergens across.
- Every recipe with raw meat, fish or whole egg ends its cooking with a `verify_core_temp` probe step: 73.9 °C for poultry, 71.1 °C for ground meat and egg, 62.8 °C for whole cuts and fish. If the probe reads low, keep cooking. For whole cuts of beef and pork, also rest the meat 3 minutes.
- Use pasteurized yolks in `secret_emulsion_sauce`, which is never cooked.
- `prep_ahead_hours` is brining, proofing or freezing time that happens before the scheduled line work.

### Adding a recipe

Menus live in `src/menu/*_chains.cpp`, one line per recipe, using ingredient keys from `ingredient_library.cpp` and step names from `routine_library.cpp`. Cost, macros, allergens and the core probe are worked out for you, and the build refuses unknown ingredients or raw meat with no cooking step. Then update the counts in `tests/test_engine.cpp`, `.github/workflows/ci.yml` and this file, and regenerate the menu:

```bash
./build/bdd_cli --menu --markdown > docs/MENU.md
```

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

`bdd_kitchen_sim` embeds `bdd_engine` directly inside the Dear ImGui HUD with one-click buttons for every recipe, searchable and grouped by restaurant, multi-item combo batches, adjustable time-scale playback (`1x`–`60x`), and an emergency queue clear—while simultaneously listening for external UDP packets on port `5570`.

## Docker & Fleet Deployment (`v1.2.0`)

Run the containerized C++20 `.bdb` telemetry exporter and `GrabABot` fleet replay bridge via Docker Compose:

```bash
docker compose up --build
```

## Kitchen API & Kiosk (`v1.5.0`)

```bash
python3 robots/graba_bot/api_server.py --port 8080   # kiosk at http://localhost:8080
```

| Endpoint | Returns |
| :--- | :--- |
| `GET /api/menu?chain=&category=&search=` | Matching recipes (all filters optional) |
| `GET /api/chains` | Restaurants and recipe counts |
| `GET /api/item/<id>` | Ingredients, method, macros and allergens |
| `GET /api/plan/<id>?protocol=` | GrabABot trajectory plan |
| `POST /api/bom`, `/api/schedule`, `/api/bdb/export`, `/api/dispatch` | Groceries, breaker schedule, archive, robot dispatch |

## Trademarks

BigDickDonalds is an independent project. It is not affiliated with, sponsored by or endorsed by any restaurant named here. Restaurant and product names belong to their owners and appear only to say which item a recipe is modelled on.
