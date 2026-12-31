#include "category_codes.hpp"
#include "menu_data.hpp"

namespace bdd::menu {

std::vector<RawChain> hot_dog_and_mexican_chains() {
    return {
{{"wienerschnitzel", "Wienerschnitzel", {"weinerschnitzel", "weinerschnitzels", "wienerschnitzels", "derwienerschnitzel"}}, {
    {"ws_chili_dog", DOG, "Secret-Recipe-Style Chili Dog", "Chili Dog", "hotdog_pork:45 bun_hotdog:43 chili:50", "steam_dog steam_bun sauce stack"},
    {"ws_chili_cheese_dog", DOG, "Chili Cheese Dog", "Chili Cheese Dog", "hotdog_pork:45 bun_hotdog:43 chili:50 american:14", "steam_dog steam_bun sauce stack"},
    {"ws_mustard_dog", DOG, "Mustard Dog", "Mustard Dog", "hotdog_pork:45 bun_hotdog:43 mustard:8", "steam_dog steam_bun sauce stack"},
    {"ws_kraut_dog", DOG, "Sauerkraut and Mustard Dog", "Kraut Dog", "hotdog_pork:45 bun_hotdog:43 sauerkraut:35 mustard:8", "steam_dog steam_bun sauce stack"},
    {"ws_deluxe_dog", DOG, "Deluxe Garden Dog", "Deluxe Dog", "hotdog_pork:45 bun_hotdog:43 mustard:8 tomato:25 onion:8 pickle_spear:25", "steam_dog steam_bun sauce stack"},
    {"ws_chicago_dog", DOG, "All-Beef Chicago-Style Dog", "Chicago Dog", "hotdog:57 bun_poppy:48 mustard:8 relish_neon:12 onion:8 tomato:25 pickle_spear:28 sport_pepper:8 salt:0.2", "steam_dog steam_bun sauce stack"},
    {"ws_junkyard_dog", DOG, "Loaded Fries-on-Top Dog", "Junkyard Dog", "hotdog:57 bun_hotdog:43 chili:35 onion_grill:25 potato:50 fryoil:6 mustard:8 american:14 seasoning:1", "grill_dog fries steam_bun sauce stack"},
    {"ws_bacon_street_dog", DOG, "Bacon-Wrapped Street Dog", "Bacon Wrapped Street Dog", "hotdog:57 bacon:20 bun_hotdog:43 fajita_veg:35 mayo:8 mustard:5 ketchup:8", "bacon griddle_veg toast sauce stack"},
    {"ws_polish_pretzel", DOG, "Polish Sausage and Swiss on Pretzel Bun", "Polish Sandwich", "polish:85 bun_pretzel:70 swiss:21 mustard:8 pickle_spear:28", "split_dog toast stack"},
    {"ws_corn_dog", DOG, "Hand-Dipped Corn Dog", "Corn Dog", "corndog_frank:45 batter_corndog:50 fryoil:9", "batter_dog"},
    {"ws_mini_corn_dogs", DOG, "Mini Corn Dogs (6)", "Mini Corn Dogs", "corndog_frank:60 batter_corndog:68 fryoil:12", "batter_dog"},
    {"ws_chili_cheese_fries", SID, "Chili Cheese Fries", "Chili Cheese Fries", "potato:180 fryoil:20 chili:80 american:28 salt:1", "fries sauce plate"},
    {"ws_ultimate_fries", SID, "Ranch, Bacon, Chili and Cheese Fries", "Ultimate Chili Cheese Fries", "potato:180 fryoil:20 chili:80 cheddar_sauce:40 bacon_bits:12 sauce_ranch:25 salt:1", "fries sauce plate"},
    {"ws_jalapeno_poppers", SID, "Cheddar Jalapeno Poppers (5)", "Jalapeno Poppers", "jalapeno:75 cheddar:30 cream_cheese:20 panko:24 flour_ap:8 fryoil:14", "fill fry_side"},
    {"ws_chili_burger", BUR, "Griddled Chili Cheeseburger", "Chili Cheeseburger", "beef:57 bun_plain:52 chili:50 american:14 salt:0.6", "flat_patty toast sauce stack"},
    {"ws_chili_sauce", SAU, "Silky Beef-and-Pork Hot Dog Chili (20 dogs)", "Wienerschnitzel Chili Sauce", "beef:450 pork_shoulder:225 water:650 tomato_paste:80 flour_ap:40 cornstarch:15 vinegar:20 spice_chili:28 sugar:8 onion:60 salt:12", "chop brown simmer@3600 whisk", 20},
    {"ws_cone", FRZ, "Dipped Soft-Serve Cone", "Dipped Cone (Tastee-Freez)", "softserve_mix:140 cone:6 frosting_choc:16 oil:4", "softserve dip_glaze"},
}},
{{"nathans", "Nathan's Famous", {"nathansfamous", "nathanshotdogs"}}, {
    {"nat_famous", DOG, "Griddled Natural-Casing-Style Beef Dog", "Nathan's Famous Hot Dog", "hotdog:57 bun_hotdog:45 mustard:8 sauerkraut:20", "grill_dog toast sauce stack"},
    {"nat_crinkle", SID, "Thick Crinkle-Cut Fries", "Crinkle-Cut French Fries", "potato:220 fryoil:21 salt:2", "fries"},
    {"nat_cheese_fries", SID, "Bacon Cheese Crinkle Fries", "Bacon Cheese Fries", "potato:220 fryoil:21 cheddar_sauce:55 bacon_bits:12 salt:1.5", "fries sauce plate"},
}},
{{"portillos", "Portillo's", {}}, {
    {"por_chicago", DOG, "Dragged-Through-the-Garden Dog", "Chicago-Style Hot Dog", "hotdog:57 bun_poppy:48 mustard:8 relish_neon:12 onion:8 tomato:25 pickle_spear:28 sport_pepper:8 salt:0.2", "steam_dog steam_bun sauce stack"},
    {"por_italian_beef", SUB, "Dipped Italian Beef with Hot Peppers", "Italian Beef", "roast_beef:170 sub_roll:110 broth_beef:120 giardiniera:35 bell_pepper:30 garlic:2", "warm sauce stack"},
    {"por_cake_shake", FRZ, "Chocolate Cake Shake", "Chocolate Cake Shake", "ice_cream:240 milk:90 frosting_choc:30 syrup_choc:20 cocoa:4", "shake"},
    {"por_choc_cake", SWT, "Mayo-Moist Chocolate Layer Cake (12 slices)", "Chocolate Cake", "flour_ap:260 sugar:420 cocoa:75 egg:150 mayo:220 water:300 baking_soda:7 frosting_choc:600", "chop bake_pan chill dip_glaze", 12},
}},
{{"hot_dog_on_a_stick", "Hot Dog on a Stick", {"hdos"}}, {
    {"hds_stick", DOG, "Fresh-Dipped Turkey Dog on a Stick", "Original Turkey Hot Dog on a Stick", "corndog_frank:57 batter_corndog:60 fryoil:10", "batter_dog"},
    {"hds_cheese_stick", SID, "Pepper Jack Cheese on a Stick", "Cheese on a Stick, Pepper Jack", "pepperjack:55 batter_corndog:55 fryoil:10", "batter_dog"},
    {"hds_lemonade", DRK, "Hand-Stomped Lemonade", "Original Lemonade", "lemon_juice:55 sugar:45 water:350 ice:150", "whisk cold"},
}},
{{"del_taco", "Del Taco", {}}, {
    {"dt_del_taco", TAC, "Big Crunchy Beef Taco", "The Del Taco", "beef:60 taco_shell:20 cheddar:18 lettuce:20 tomato:25 seasoning_taco:3 salsa_red:6", "brown stack"},
    {"dt_combo_burrito", TAC, "Beef, Bean and Cheddar Combo Burrito", "Del Combo Burrito", "beef:90 refried:110 cheddar:35 tort_flour:95 seasoning_taco:4 salsa_red:28", "brown warm warm_tortilla sauce wrap"},
    {"dt_eight_layer", TAC, "Eight-Layer Veggie Burrito", "8 Layer Veggie Burrito", "refried:100 rice:25 cheddar:28 guac:25 sour_cream:20 lettuce:20 tomato:25 salsa_red:25 tort_flour:95", "steam_rice warm warm_tortilla sauce wrap"},
    {"dt_bean_cheese", TAC, "Slow-Cooked Bean and Cheddar Burrito", "Bean & Cheese Burrito", "refried:130 cheddar:28 tort_flour:70 salsa_verde:25", "warm warm_tortilla sauce wrap"},
    {"dt_epic_carne", TAC, "Giant Carne Asada Fry Burrito", "Epic Loaded Queso Burrito", "steak_skirt:130 potato:90 fryoil:9 queso_white:50 guac:35 pico:30 sour_cream:20 tort_flour:115 salt:0.8", "fries sear_steak warm_tortilla sauce wrap"},
    {"dt_fish_taco", SEA, "Beer-Battered Baja Fish Taco", "Beer Battered Fish Taco", "cod:55 batter_beer:25 fryoil:8 tort_corn:48 cabbage:25 sauce_garlic_white:18 pico:20 lime_juice:5", "bread fry_fish warm_tortilla sauce stack"},
    {"dt_grilled_chicken", TAC, "Grilled Chicken Street Taco", "Grilled Chicken Taco", "chicken_thigh:65 tort_flour:35 cheddar:12 lettuce:18 sauce_chipotle:12 seasoning_taco:2", "grill_chicken warm_tortilla sauce stack"},
    {"dt_crinkle", SID, "Crinkle Fries", "Crinkle Cut Fries", "potato:160 fryoil:16 salt:1.6", "fries"},
    {"dt_carne_fries", SID, "Carne Asada Loaded Fries", "Carne Asada Fries", "potato:180 fryoil:18 steak_skirt:85 cheddar:28 guac:35 sour_cream:20 pico:30 salt:1", "fries sear_steak melt sauce plate"},
    {"dt_double_cheeseburger", BUR, "Taco-Stand Double Cheeseburger", "Double Del Cheeseburger", "beef:170 bun_sesame:72 american:28 sauce_burger:22 lettuce:16 tomato:32 onion:10 pickle:12 salt:1.6", "flat_patty toast sauce stack"},
    {"dt_breakfast_burrito", BRK, "Egg, Cheddar and Bacon Breakfast Burrito", "Bacon Breakfast Burrito", "egg:100 bacon:18 cheddar:28 tort_flour:70 salsa_red:20", "bacon egg_fold warm_tortilla sauce wrap"},
    {"dt_scorcho", SAU, "Extra-Hot Chile Sauce", "Del Scorcho Sauce", "tomato_paste:60 water:150 vinegar:20 sauce_hot:30 spice_chili:6 garlic:3 salt:3 cornstarch:3", "whisk simmer@420", 12},
}},
{{"taco_bell", "Taco Bell", {"tbell"}}, {
    {"tb_crunchy", TAC, "Crunchy Seasoned Beef Taco", "Crunchy Taco", "beef_lean:42 taco_shell:13 cheddar:8 lettuce:14 seasoning_taco:2.5 oats:1.5", "brown stack"},
    {"tb_supreme", TAC, "Soft Taco with Sour Cream and Tomato", "Soft Taco Supreme", "beef_lean:42 tort_flour:38 cheddar:8 lettuce:14 sour_cream:14 tomato:18 seasoning_taco:2.5 oats:1.5", "brown warm_tortilla sauce stack"},
    {"tb_nacho_shell", TAC, "Nacho-Dusted Shell Taco", "Nacho Cheese Doritos Locos Taco", "beef_lean:42 taco_shell:14 nacho_dust:2 cheddar:8 lettuce:14 seasoning_taco:2.5 oats:1.5", "brown toss stack"},
    {"tb_crunch_hex", TAC, "Hexagon-Folded Crunch Wrap", "Crunchwrap Supreme", "beef_lean:75 tort_flour:95 tostada_shell:18 nacho_cheese:35 sour_cream:25 lettuce:22 tomato:25 seasoning_taco:4 oats:2", "brown warm_tortilla sauce wrap press"},
    {"tb_five_layer", TAC, "Five-Layer Beef and Bean Burrito", "Beefy 5-Layer Burrito", "beef_lean:55 refried:55 tort_flour:115 nacho_cheese:30 cheddar:14 sour_cream:18 seasoning_taco:3 oats:2", "brown warm warm_tortilla sauce wrap"},
    {"tb_bean_burrito", TAC, "Bean, Cheese and Red Sauce Burrito", "Bean Burrito", "refried:130 cheddar:14 onion:8 salsa_red:25 tort_flour:65", "warm warm_tortilla sauce wrap"},
    {"tb_chicken_quesadilla", TAC, "Creamy Jalapeno Chicken Quesadilla", "Chicken Quesadilla", "chicken_thigh:85 tort_flour:75 mex_blend:56 sauce_creamyjal:25 seasoning_taco:2", "grill_chicken sauce press"},
    {"tb_mexican_pizza", TAC, "Double-Tostada Mexican Pizza", "Mexican Pizza", "beef_lean:60 refried:55 tostada_shell:40 sauce_enchilada:35 mex_blend:35 tomato:30 seasoning_taco:3 fryoil:8", "brown warm fry_shell sauce melt stack"},
    {"tb_chalupa", TAC, "Puffy Fried Flatbread Taco", "Chalupa Supreme", "beef_lean:55 flatbread:60 fryoil:9 cheddar:12 lettuce:16 sour_cream:18 tomato:20 seasoning_taco:3 oats:2", "brown fry_shell sauce stack"},
    {"tb_gordita_crunch", TAC, "Cheese-Bonded Double-Shell Taco", "Cheesy Gordita Crunch", "beef_lean:45 flatbread:55 taco_shell:13 mex_blend:28 sauce_ranch:16 lettuce:14 cheddar:8 seasoning_taco:2.5 oats:1.5", "brown melt sauce stack"},
    {"tb_bellgrande", SID, "Big Platter Nachos", "Nachos BellGrande", "tortilla_chips:85 beef_lean:60 refried:60 nacho_cheese:70 sour_cream:28 tomato:30 seasoning_taco:3", "brown warm sauce plate"},
    {"tb_fiesta_potatoes", SID, "Cheesy Seasoned Potato Bites", "Cheesy Fiesta Potatoes", "potato:150 cornstarch:8 fryoil:13 nacho_cheese:35 sour_cream:18 seasoning_taco:4", "fries sauce plate"},
    {"tb_cinnamon_twists", SWT, "Puffed Cinnamon Twists", "Cinnamon Twists", "tort_flour:30 fryoil:6 sugar_cinnamon:8", "fry_shell toss"},
    {"tb_blue_slush", DRK, "Electric-Blue Citrus Slush", "Mountain Dew Baja Blast Freeze", "syrup_blue:45 lime_juice:20 orange_juice:20 sugar:15 water:120 ice:220", "slush"},
    {"tb_mild_sauce", SAU, "Mild Border-Style Taco Sauce", "Mild Border Sauce", "tomato_paste:70 water:190 vinegar:18 spice_chili:5 salt:4 onion:15 sugar:4 cornstarch:3", "whisk simmer@420", 14},
}},
{{"chipotle", "Chipotle Mexican Grill", {"chipotlemexicangrill"}}, {
    {"chi_chicken_bowl", BWL, "Adobo Chicken Rice Bowl", "Chicken Burrito Bowl", "chicken_thigh:140 rice:50 black_bean:115 fajita_veg:60 salsa_corn:90 jack:28 lettuce:30 sour_cream:40 cilantro:3 lime_juice:6 spice_chili:3 salt:1.5", "tumble grill_chicken steam_rice griddle_veg warm plate", 1, 2},
    {"chi_steak_burrito", TAC, "Cilantro-Lime Rice and Steak Burrito", "Steak Burrito", "steak_sirloin:130 tort_flour:115 rice:45 pinto:115 pico:85 cheddar:28 sour_cream:35 cilantro:3 lime_juice:6 spice_chili:3 salt:2", "sear_steak steam_rice warm warm_tortilla wrap"},
    {"chi_barbacoa_tacos", TAC, "Barbacoa Tacos (3)", "Barbacoa Tacos", "barbacoa:115 tort_corn:75 pico:60 cilantro:4 onion:15 lime_juice:6", "warm warm_tortilla stack"},
    {"chi_carnitas_bowl", BWL, "Carnitas Brown Rice Bowl", "Carnitas Bowl", "carnitas:115 rice_brown:50 pinto:115 salsa_verde:60 cheddar:28 lettuce:30 guac:80 lime_juice:6", "steam_rice@2700 warm plate"},
    {"chi_sofritas", BWL, "Chile-Braised Tofu Bowl", "Sofritas Bowl", "tofu:130 green_chile:20 tomato_paste:10 rice_brown:50 black_bean:115 salsa_corn:90 lettuce:30 guac:60 spice_chili:3 salt:1.5", "griddle_veg steam_rice@2700 warm plate"},
    {"chi_guac", SAU, "Six-Ingredient Guacamole", "Guacamole", "avocado:300 onion_red:30 jalapeno:12 cilantro:6 lime_juice:18 salt:3", "chop", 4},
    {"chi_chips", SID, "Lime-and-Salt Tortilla Chips", "Chips", "tort_corn:110 fryoil:24 lime_juice:4 salt:1.5", "chips"},
    {"chi_corn_salsa", SAU, "Roasted Chili-Corn Salsa", "Roasted Chili-Corn Salsa", "corn:300 onion_red:40 green_chile:40 jalapeno:15 cilantro:8 lime_juice:20 salt:3", "chop", 6},
    {"chi_vinaigrette", SAU, "Honey-Chipotle Vinaigrette", "Chipotle Honey Vinaigrette", "vinegar:60 oil:110 honey:35 sauce_hot:10 spice_chili:4 garlic:2 salt:3", "emulsify", 6},
}},
{{"qdoba", "Qdoba Mexican Eats", {}}, {
    {"qd_queso_burrito", TAC, "Three-Cheese Queso Chicken Burrito", "Chicken Queso Burrito", "chicken_thigh:120 tort_flour:115 rice:45 black_bean:100 queso_white:70 pico:50 seasoning_taco:3 cilantro:3", "grill_chicken steam_rice warm warm_tortilla sauce wrap"},
    {"qd_queso", SAU, "Three-Cheese Poblano Queso", "3-Cheese Queso", "american_white:180 jack:60 milk:160 green_chile:60 onion:20", "simmer@420", 6},
    {"qd_loaded_nachos", SID, "Loaded Steak Tortilla Nachos", "Loaded Nachos", "tortilla_chips:110 steak_skirt:85 queso_white:90 black_bean:60 pico:45 sour_cream:28 guac:45", "sear_steak warm sauce plate"},
}},
{{"el_pollo_loco", "El Pollo Loco", {}}, {
    {"epl_fire_grilled", CHK, "Citrus-Achiote Fire-Grilled Chicken (4 pieces)", "Fire-Grilled Chicken", "chicken_bonein:480 orange_juice:60 lime_juice:25 garlic:8 spice_chili:6 oil:10 salt:6", "tumble grill_chicken@2100", 2, 4},
    {"epl_pollo_bowl", BWL, "Chicken, Rice and Bean Bowl", "Original Pollo Bowl", "chicken_breast:115 rice:55 pinto:120 pico:40 onion:10 cilantro:3 salt:1.5", "grill_chicken steam_rice warm plate"},
    {"epl_avocado_salad", BWL, "Double Chicken Avocado Salad", "Double Chicken Avocado Salad", "chicken_breast:200 romaine:120 avocado:60 pico:50 cotija:15 sauce_creamyjal:35 salt:1.5", "grill_chicken cold"},
    {"epl_creamy_cilantro", SAU, "Creamy Cilantro Dressing", "Creamy Cilantro Dressing", "mayo:90 buttermilk:80 cilantro:25 cotija:20 lime_juice:15 garlic:3 jalapeno:10 salt:2", "emulsify", 8},
}},
{{"taco_johns", "Taco John's", {}}, {
    {"tj_potato_oles", SID, "Seasoned Crispy Potato Rounds", "Potato Oles", "tots:170 fryoil:10 seasoning:4", "fries_frozen"},
    {"tj_meat_potato", TAC, "Meat and Potato Burrito", "Meat & Potato Burrito", "beef:70 tots:70 nacho_cheese:35 sour_cream:18 tort_flour:80 fryoil:4 seasoning_taco:3 salsa_red:12", "brown fries_frozen warm_tortilla sauce wrap"},
    {"tj_taco_bravo", TAC, "Bean-Hugged Double-Shell Taco", "Taco Bravo", "beef:45 taco_shell:13 tort_flour:38 refried:35 cheddar:10 lettuce:14 tomato:16 seasoning_taco:2.5", "brown warm warm_tortilla stack"},
}},
{{"taco_cabana", "Taco Cabana", {}}, {
    {"tc_flautas", TAC, "Rolled Chicken Flautas with Queso (3)", "Chicken Flautas", "rotisserie:75 tort_corn:75 fryoil:13 queso_white:50 guac:25", "warm wrap fry_filled@150 sauce plate"},
    {"tc_brisket_taco", TAC, "Shredded Brisket Taco", "Shredded Brisket Taco", "brisket:70 tort_flour:38 cotija:8 pico:20 cilantro:2", "warm warm_tortilla stack"},
}},
{{"rubios", "Rubio's Coastal Grill", {"rubioscoastalgrill"}}, {
    {"rub_fish_taco", SEA, "Baja-Style Original Fish Taco", "The Original Fish Taco", "cod:60 batter_beer:28 fryoil:8 tort_corn:50 cabbage:28 sauce_garlic_white:20 salsa_red:12 lime_juice:5", "bread fry_fish warm_tortilla sauce stack"},
    {"rub_shrimp_burrito", SEA, "Grilled Shrimp and Bacon Burrito", "Bacon & Shrimp Burrito", "shrimp:100 bacon:20 tort_flour:115 rice:35 black_bean:60 cheddar:25 sauce_chipotle:25 pico:35 salt:0.8", "bacon grill_shrimp steam_rice warm warm_tortilla sauce wrap"},
}},
{{"moes", "Moe's Southwest Grill", {"moessouthwestgrill"}}, {
    {"moe_homewrecker", TAC, "Everything-In Steak Burrito", "Homewrecker Burrito", "steak_sirloin:115 tort_flour:115 rice:45 black_bean:85 cheddar:28 pico:45 guac:40 sour_cream:30 lettuce:20 seasoning_taco:3 salt:1", "sear_steak steam_rice warm warm_tortilla sauce wrap"},
    {"moe_queso", SAU, "White Queso with Green Chile", "Moe's Famous Queso", "american_white:220 milk:170 green_chile:45 jalapeno_pickled:15", "simmer@420", 6},
}},
    };
}

} // namespace bdd::menu
