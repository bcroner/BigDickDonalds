#include "category_codes.hpp"
#include "menu_data.hpp"

namespace bdd::menu {

std::vector<RawChain> world_seafood_and_sweets_chains() {
    return {
{{"panda_express", "Panda Express", {"panda"}}, {
    {"pe_orange_chicken", BWL, "Crispy Orange Chicken", "The Original Orange Chicken", "chicken_thigh:170 egg:15 dredge_corn:45 fryoil:20 sauce_orange:75 garlic:3 ginger:2", "bread fry_nuggets wok toss plate"},
    {"pe_beijing_beef", BWL, "Crisp Beef in Sweet-Tangy Sauce", "Beijing Beef", "steak_sirloin:140 dredge_corn:38 fryoil:17 bell_pepper:35 onion:30 sauce_sweetsour:55 sauce_oyster:8 garlic:3", "bread fry_nuggets wok toss plate"},
    {"pe_broccoli_beef", BWL, "Ginger-Soy Broccoli Beef", "Broccoli Beef", "steak_sirloin:120 broccoli:120 sauce_soy:12 sauce_oyster:12 ginger:3 garlic:4 cornstarch:5 oil:10", "steam_veg wok plate"},
    {"pe_kung_pao", BWL, "Peanut-Chile Chicken", "Kung Pao Chicken", "chicken_thigh:140 zucchini:50 bell_pepper:40 peanuts:22 sauce_soy:14 sauce_hot:6 sugar:6 garlic:4 cornstarch:4 oil:12", "wok plate"},
    {"pe_honey_walnut", SEA, "Honey Walnut Shrimp", "Honey Walnut Shrimp", "shrimp:130 dredge_corn:32 fryoil:15 walnuts:22 mayo:28 cond_milk:12 honey:8", "bread fry_shrimp whisk toss plate"},
    {"pe_chow_mein", BWL, "Wok-Charred Chow Mein", "Chow Mein", "noodles_lomein:190 cabbage:70 onion:35 celery:30 sauce_soy:16 sauce_oyster:8 oil:12", "boil@180 wok plate"},
    {"pe_fried_rice", BWL, "Egg Fried Rice", "Fried Rice", "rice:85 egg:45 carrot:20 scallion:10 sauce_soy:10 oil:12", "steam_rice wok plate"},
    {"pe_rangoon", SID, "Cream Cheese Wontons (3)", "Cream Cheese Rangoon", "tort_flour:30 cream_cheese:42 scallion:5 fryoil:10 sauce_sweetsour:28", "fill fry_pastry"},
}},
{{"yoshinoya", "Yoshinoya", {}}, {
    {"yo_gyudon", BWL, "Simmered Beef and Onion Rice Bowl", "Original Beef Bowl", "steak_shaved:120 onion:60 sauce_soy:16 sugar:8 ginger:3 broth_beef:80 rice:90", "steam_rice simmer@480 plate"},
}},
{{"sarku_japan", "Sarku Japan", {"sarku"}}, {
    {"sar_teriyaki_plate", BWL, "Mall-Griddle Chicken Teriyaki", "Chicken Teriyaki", "chicken_thigh:180 cabbage:80 carrot:25 rice:85 sauce_teriyaki:55 oil:8", "steam_rice wok@420 sauce plate"},
}},
{{"halal_guys", "The Halal Guys", {"thehalalguys"}}, {
    {"hg_combo", BWL, "Chicken and Gyro over Yellow Rice", "Combo Platter", "chicken_thigh:120 gyro:80 rice:85 butter:8 lettuce:50 tomato:40 pita:40 sauce_garlic_white:45 sauce_hot:4 salt:2 spice_chili:2", "steam_rice grill_chicken warm chop sauce plate", 1, 2},
    {"hg_falafel", SID, "Falafel Sandwich", "Falafel Sandwich", "falafel:120 fryoil:15 pita:80 hummus:35 lettuce:25 tomato:35 sauce_garlic_white:25", "fry_pastry warm_tortilla sauce wrap"},
    {"hg_white_sauce", SAU, "Peppery White Sauce", "Halal Guys White Sauce", "mayo:120 yogurt:60 vinegar:10 lemon_juice:6 sugar:4 garlic:2 salt:1.5", "whisk", 8},
}},
{{"long_john_silvers", "Long John Silver's", {"ljs"}}, {
    {"ljs_plank", SEA, "Crackly Batter-Dipped Fish (2 planks)", "Batter-Dipped Alaskan Pollock", "cod:130 batter_beer:80 fryoil:20 salt:1", "bread fry_fish"},
    {"ljs_hushpuppies", SID, "Hushpuppies (5)", "Hushpuppies", "cornmeal:40 flour_ap:18 egg:12 milk:40 onion:12 sugar:5 fryoil:11", "chop fry_pastry"},
    {"ljs_crumblies", SID, "Crispy Batter Bits", "Crumblies", "batter_beer:60 fryoil:16 salt:0.6", "fry_side"},
    {"ljs_shrimp", SEA, "Battered Shrimp (6)", "Batter-Dipped Shrimp", "shrimp:95 batter_beer:50 fryoil:14 sauce_tartar:20", "bread fry_shrimp plate"},
    {"ljs_clams", SEA, "Crispy Clam Strips", "Clam Strips", "clam:90 dredge:28 fryoil:13 sauce_tartar:20", "bread fry_shrimp plate"},
}},
{{"captain_ds", "Captain D's", {"captainds"}}, {
    {"cd_fish_dinner", SEA, "Two-Piece Fish Dinner", "Batter Dipped Fish Meal", "cod:150 batter_beer:85 fryoil:40 potato:150 coleslaw:90 cornmeal:20 flour_ap:9 salt:2", "fries bread fry_fish plate"},
    {"cd_grilled_salmon", SEA, "Lemon-Pepper Grilled Salmon Plate", "Grilled Salmon", "salmon:150 sauce_lemon_pepper:8 rice:60 green_beans:100", "steam_rice steam_veg grill_fish plate"},
}},
{{"red_lobster", "Red Lobster", {}}, {
    {"rl_cheddar_biscuits", SID, "Garlic Cheddar Drop Biscuits (10)", "Cheddar Bay Biscuits", "dough_biscuit:600 cheddar:140 butter:70 garlic:7 seasoning:3", "bake_biscuit sauce", 10},
    {"rl_scampi", SEA, "Garlic Shrimp Scampi", "Garlic Shrimp Scampi", "shrimp:170 butter:32 garlic:8 lemon_juice:10 broth_chicken:30 salt:1.2", "grill_shrimp sauce plate"},
}},
{{"dunkin", "Dunkin'", {"dunkindonuts"}}, {
    {"dun_glazed", SWT, "Yeast-Raised Glazed Doughnuts (12)", "Glazed Donut", "dough_donut:660 fryoil:85 glaze_donut:210", "fry_donut dip_glaze", 12, 2},
    {"dun_boston", SWT, "Custard-Filled Chocolate-Top Doughnuts (12)", "Boston Kreme Donut", "dough_donut:660 fryoil:85 filling_custard:360 frosting_choc:200", "fry_donut fill dip_glaze", 12, 2},
    {"dun_old_fashioned", SWT, "Craggy Old-Fashioned Cake Doughnuts (12)", "Old Fashioned Donut", "batter_cake_donut:780 fryoil:100", "fry_cake_donut", 12, 1},
    {"dun_holes", SWT, "Doughnut Holes (25)", "Munchkins", "batter_cake_donut:380 fryoil:50 sugar_powdered:35 sugar_cinnamon:25", "fry_cake_donut@100 toss", 6, 1},
    {"dun_iced_coffee", CAF, "Iced Coffee with Cream and Sugar", "Iced Coffee", "coffee:24 water:300 cream:30 sugar:20 ice:180", "brew cold"},
    {"dun_wake_up", BRK, "Egg, Bacon and Cheese Mini Wrap", "Wake-Up Wrap", "tort_flour:30 egg:35 bacon:10 american:12", "bacon egg_fold warm_tortilla wrap"},
    {"dun_hash", BRK, "Hash Brown Bites (9)", "Hash Browns", "potato_shred:90 cornstarch:4 fryoil:9 seasoning:1", "fry_side"},
}},
{{"starbucks", "Starbucks", {"sbux"}}, {
    {"sbx_psl", CAF, "Pumpkin Spice Latte", "Pumpkin Spice Latte", "espresso:18.5 water:40 milk:300 syrup_pumpkin:45 whipped:20", "espresso steam_milk sauce"},
    {"sbx_caramel_frapp", CAF, "Blended Caramel Coffee Slush", "Caramel Frappuccino", "coffee:12 water:90 milk:120 syrup_caramel:35 sugar:14 ice:200 whipped:25", "brew chill blend_ice"},
    {"sbx_iced_shaken", CAF, "Brown Sugar Oat Shaken Espresso", "Iced Brown Sugar Oatmilk Shaken Espresso", "espresso:27 water:60 sugar_brown:18 milk_oat:110 ice:180", "espresso cold"},
    {"sbx_white_mocha", CAF, "White Chocolate Mocha", "White Chocolate Mocha", "espresso:18.5 water:40 milk:290 syrup_whitechoc:50 whipped:20", "espresso steam_milk sauce"},
    {"sbx_cold_brew", CAF, "Vanilla Sweet Cream Cold Brew", "Vanilla Sweet Cream Cold Brew", "coffee:40 water:350 cream:30 milk:20 syrup_vanilla:15 ice:150", "cold_brew cold", 1, 16},
    {"sbx_pink", DRK, "Strawberry-Coconut Pink Refresher", "Pink Drink", "strawberry:40 syrup_strawberry:22 coconut:6 milk_oat:120 water:120 tea:1 ice:160", "blend_ice"},
    {"sbx_matcha", CAF, "Iced Matcha Latte", "Iced Matcha Latte", "matcha:4 milk:270 syrup_vanilla:18 ice:150", "whisk cold"},
    {"sbx_chai", CAF, "Spiced Black Tea Latte", "Chai Latte", "tea:5 water:150 milk:180 syrup_vanilla:25 sugar_cinnamon:4", "steep steam_milk"},
    {"sbx_egg_bites", BRK, "Bacon and Gruyere-Style Egg Bites (2)", "Bacon & Gruyere Egg Bites", "egg:85 cream_cheese:18 swiss:18 jack:10 bacon_bits:7 salt:0.5", "emulsify bake_casserole@1500"},
    {"sbx_egg_white_bites", BRK, "Kale and Mushroom Egg White Bites (2)", "Kale & Mushroom Egg Bites", "egg_white:90 kale:15 mushroom:15 jack:18 cream_cheese:15 salt:0.5", "emulsify bake_casserole@1500"},
    {"sbx_cake_pops", SWT, "Birthday Cake Pops (12)", "Birthday Cake Pop", "frosting_van:140 graham:180 syrup_whitechoc:150 sprinkles:12", "chop chill dip_glaze", 12, 2},
    {"sbx_lemon_loaf", SWT, "Iced Lemon Loaf (8 slices)", "Iced Lemon Loaf", "flour_ap:240 sugar:230 egg:150 butter:115 yogurt:120 lemon_juice:60 baking_soda:4 sugar_powdered:140", "whisk bake_pan@3000 dip_glaze", 8},
}},
{{"tim_hortons", "Tim Hortons", {"timmies", "tims"}}, {
    {"tim_double_double", CAF, "Two-Cream Two-Sugar Coffee", "Double Double", "coffee:20 water:300 cream:36 sugar:16", "brew sauce"},
    {"tim_timbits", SWT, "Glazed Doughnut Bites (20)", "Timbits", "batter_cake_donut:320 fryoil:42 glaze_donut:90", "fry_cake_donut@100 dip_glaze", 5, 1},
    {"tim_iced_capp", CAF, "Frozen Coffee Cream Slush", "Iced Capp", "coffee:18 water:120 cream:70 sugar:38 ice:200", "brew chill blend_ice"},
}},
{{"krispy_kreme", "Krispy Kreme", {}}, {
    {"kk_original", SWT, "Hot-Light Glazed Yeast Rings (12)", "Original Glazed Doughnut", "dough_donut:540 fryoil:80 glaze_donut:240", "fry_donut@1200 dip_glaze", 12, 2},
    {"kk_choc_sprinkle", SWT, "Chocolate Iced Rings with Sprinkles (12)", "Chocolate Iced Glazed with Sprinkles", "dough_donut:540 fryoil:80 glaze_donut:120 frosting_choc:180 sprinkles:40", "fry_donut@1200 dip_glaze", 12, 2},
    {"kk_raspberry", SWT, "Raspberry-Filled Glazed Doughnuts (12)", "Glazed Raspberry Filled", "dough_donut:600 fryoil:85 filling_jelly:360 glaze_donut:200", "fry_donut@1200 fill dip_glaze", 12, 2},
}},
{{"cinnabon", "Cinnabon", {}}, {
    {"cbn_classic", SWT, "Giant Cream-Cheese-Frosted Cinnamon Rolls (6)", "Classic Roll", "dough_cinnamon:780 butter:110 sugar_brown:200 sugar_cinnamon:40 frosting_cc:330", "bake_rolls dip_glaze", 6, 2},
    {"cbn_pecan", SWT, "Caramel Pecan Cinnamon Rolls (6)", "Caramel PecanBon", "dough_cinnamon:780 butter:110 sugar_brown:200 sugar_cinnamon:40 frosting_cc:240 syrup_caramel:150 pecans:90", "bake_rolls dip_glaze", 6, 2},
}},
{{"auntie_annes", "Auntie Anne's", {}}, {
    {"aa_original", SID, "Butter-Dipped Soft Pretzels (6)", "Original Pretzel", "dough_pretzel:720 baking_soda:8 butter:70 salt:9", "bake_pretzel sauce", 6, 1},
    {"aa_nuggets", SWT, "Cinnamon Sugar Pretzel Bites", "Cinnamon Sugar Pretzel Nuggets", "dough_pretzel:180 baking_soda:2 butter:28 sugar_cinnamon:35", "bake_pretzel@420 toss", 1, 1},
    {"aa_pretzel_dog", DOG, "Pretzel-Wrapped Beef Dogs (6)", "Pretzel Dog", "hotdog:340 dough_pretzel:480 baking_soda:6 butter:40 salt:5", "bake_pretzel@840 sauce", 6, 1},
}},
{{"wetzels_pretzels", "Wetzel's Pretzels", {"wetzels"}}, {
    {"wtz_cheese_meltdown", SID, "Three-Cheese Jalapeno Pretzels (4)", "Jalapeno Cheese Melt Pretzel", "dough_pretzel:480 baking_soda:6 mozzarella:60 jack:60 cheddar:50 jalapeno_pickled:40 butter:30", "bake_pretzel melt", 4, 1},
}},
{{"crumbl", "Crumbl", {"crumblcookies"}}, {
    {"cru_choc_chip", SWT, "Extra-Large Milk Chocolate Chip Cookies (6)", "Milk Chocolate Chip Cookie", "dough_cookie:900 flour_ap:60 salt:2", "chop bake_cookie@780", 12, 1},
    {"cru_pink_sugar", SWT, "Chilled Pink-Frosted Sugar Cookies (6)", "Classic Pink Sugar Cookie", "dough_sugar_cookie:840 frosting_van:240", "bake_cookie@720 chill dip_glaze", 12, 1},
}},
{{"mrs_fields", "Mrs. Fields", {}}, {
    {"mf_semi_sweet", SWT, "Chewy Walnut Chocolate Chip Cookies (12)", "Semi-Sweet Chocolate Chip with Walnuts", "dough_cookie:540 walnuts:60", "chop bake_cookie", 12},
}},
{{"baskin_robbins", "Baskin-Robbins", {"baskinrobbins", "31flavors"}}, {
    {"br_mint_chip", FRZ, "Mint Chocolate Chip Scoop", "Mint Chocolate Chip", "ice_cream:130 syrup_vanilla:4 frosting_choc:14", "fold_in"},
    {"br_brownie_sundae", FRZ, "Warm Brownie Sundae", "Brownie Sundae", "dough_brownie:90 ice_cream:170 syrup_choc:35 whipped:20 almonds:6", "bake_pan sauce plate"},
    {"br_cappuccino_blast", FRZ, "Coffee Ice Cream Blast", "Cappuccino Blast", "ice_cream:200 coffee:14 water:100 ice:120 whipped:18", "brew chill blend_ice"},
}},
{{"cold_stone", "Cold Stone Creamery", {"coldstonecreamery"}}, {
    {"cs_founders", FRZ, "Slab-Mixed Pecan Brownie Caramel Ice Cream", "Founder's Favorite", "ice_cream:230 dough_brownie:35 pecans:14 syrup_choc:18 syrup_caramel:18", "bake_pan chill fold_in"},
    {"cs_berry", FRZ, "Slab-Mixed Strawberry Shortcake Ice Cream", "Our Strawberry Blonde", "ice_cream:230 strawberry:45 graham:18 syrup_caramel:15 whipped:15", "fold_in"},
}},
{{"ben_and_jerrys", "Ben & Jerry's", {"benandjerrys", "benjerrys"}}, {
    {"bj_cherry_fudge", FRZ, "Cherry Fudge Flake Pint", "Cherry Garcia", "cream:180 milk:130 sugar:65 egg:50 filling_jelly:30 syrup_cherry:20 frosting_choc:40", "simmer@300 chill softserve@1500 fold_in freeze", 4, 6},
    {"bj_half_baked", FRZ, "Cookie Dough and Brownie Pint", "Half Baked", "ice_cream:200 ice_cream_choc:180 dough_brownie:55 dough_cookie:45", "bake_pan chill fold_in freeze", 4, 4},
}},
{{"jamba", "Jamba", {"jambajuice"}}, {
    {"jam_mango", DRK, "Mango-Pineapple Smoothie", "Mango-A-Go-Go", "mango:180 pineapple:70 orange_juice:160 frozen_yogurt:80 ice:80", "blend_ice"},
    {"jam_razz", DRK, "Berry-Orange Smoothie", "Razzmatazz", "strawberry:130 blueberry:40 banana:60 orange_juice:160 frozen_yogurt:80 ice:80", "blend_ice"},
    {"jam_acai_bowl", BWL, "Granola-Topped Berry Smoothie Bowl", "Acai Primo Bowl", "blueberry:140 strawberry:80 banana:100 milk_oat:80 granola:45 coconut:8 honey:14", "blend_ice plate"},
}},
{{"orange_julius", "Orange Julius", {}}, {
    {"oj_original", DRK, "Frothy Orange Vanilla Drink", "Original Orange Julius", "orange_juice:300 milk:60 sugar_powdered:28 syrup_vanilla:15 ice:160", "blend_ice"},
}},
{{"smoothie_king", "Smoothie King", {}}, {
    {"sk_pb_banana", DRK, "Peanut Butter Banana Protein Smoothie", "Peanut Power Plus", "banana:150 peanut_butter:40 yogurt:120 milk:180 honey:14 ice:120", "blend_ice"},
}},
{{"tropical_smoothie", "Tropical Smoothie Cafe", {"tropicalsmoothiecafe"}}, {
    {"tsc_sunrise", DRK, "Strawberry Orange Pineapple Mango Smoothie", "Sunrise Sunset", "strawberry:110 pineapple:70 mango:80 orange_juice:140 sugar:18 ice:120", "blend_ice"},
    {"tsc_chicken_quesadilla", SUB, "Three-Cheese Chicken Pressed Flatbread", "Three Cheese Chicken Quesadilla", "chicken_breast:100 tort_wheat:90 mex_blend:60 pico:35 seasoning_taco:2", "grill_chicken press"},
}},
{{"ihop", "IHOP", {}}, {
    {"ih_buttermilk_stack", BRK, "Buttermilk Pancake Short Stack (3)", "Original Buttermilk Pancakes", "batter_pancake:270 butter:18 syrup_maple:65", "pancake plate"},
    {"ih_ny_cheesecake", BRK, "Strawberry Cheesecake Pancakes", "New York Cheesecake Pancakes", "batter_pancake:270 cheesecake:60 strawberry:80 syrup_strawberry:25 whipped:25 sugar_powdered:5", "pancake plate"},
    {"ih_colorado", BRK, "Steak, Bacon and Sausage Omelette", "Colorado Omelette", "egg:200 steak_shaved:50 bacon:16 sausage_pork:35 ham:25 cheddar:40 onion:20 bell_pepper:20 salsa_red:35", "bacon sear_sausage shave_steak egg_fold plate"},
}},
{{"dennys", "Denny's", {}}, {
    {"den_slam", BRK, "Build-Your-Own Four-Part Breakfast", "Original Grand Slam", "batter_pancake:150 egg:100 bacon:28 sausage_pork:55 butter:12 syrup_maple:45", "bacon sear_sausage pancake egg_fold plate"},
    {"den_moons", BRK, "Ham and Egg Sourdough Melt", "Moons Over My Hammy", "sourdough:85 egg:100 ham:70 swiss:21 american:21 butter:12", "egg_fold press"},
}},
{{"waffle_house", "Waffle House", {}}, {
    {"wh_waffle", BRK, "Malted Pecan Waffle", "Pecan Waffle", "batter_pancake:160 sweetener_malt:8 pecans:18 butter:12 syrup_maple:50", "pancake@210 plate"},
    {"wh_hash", BRK, "Scattered, Smothered and Covered Hash Browns", "Hashbrowns, Scattered, Smothered & Covered", "potato_shred:220 onion:35 american:28 oil:14 salt:1.5", "hash melt plate"},
    {"wh_patty_melt", BUR, "Diner Patty Melt on Toast", "Texas Patty Melt", "beef:113 texas_toast:85 american:28 onion_grill:35 butter:10 salt:1.2", "flat_patty press stack"},
}},
{{"cracker_barrel", "Cracker Barrel", {}}, {
    {"cb_hashbrown_casserole", SID, "Cheesy Hash Brown Casserole (8)", "Hashbrown Casserole", "potato_shred:900 cheddar:230 sour_cream:220 broth_chicken:120 cream:80 onion:80 butter:90 salt:8", "chop bake_casserole@2700 plate", 8},
    {"cb_chicken_fried", BWL, "Country Fried Steak with Sawmill Gravy", "Country Fried Steak", "beef_lean:170 buttermilk:40 dredge:45 egg:20 fryoil:20 gravy_sausage:100", "bread fry_fillet sauce plate"},
}},
{{"dickeys", "Dickey's Barbecue Pit", {"dickeysbarbecuepit"}}, {
    {"dic_brisket_plate", BWL, "Sliced Brisket Two-Side Plate", "Brisket Plate", "brisket:170 baked_beans:120 coleslaw:100 bun_plain:45 pickle:15 onion:15 bbq:40", "warm toast sauce plate"},
    {"dic_pulled_pork", SUB, "Pulled Pork Sandwich", "Pulled Pork Sandwich", "pulled_pork:120 bun_brioche:75 bbq:35 coleslaw:35 pickle:14", "warm toast sauce stack"},
}},
{{"wawa", "Wawa / Sheetz", {"wawasheetz", "sheetz"}}, {
    {"waw_gobbler", SUB, "Hot Thanksgiving Hoagie", "The Gobbler", "sub_roll:120 turkey:120 crouton:45 gravy:70 broth_chicken:40 filling_jelly:25", "warm oven_toast sauce stack"},
    {"waw_sizzli", BRK, "Ham, Egg and Cheese Pretzel Sandwich", "Sizzli", "bun_pretzel:75 ham:35 egg:55 american:14", "egg_ring oven_toast stack"},
    {"waw_mac", SID, "Fried Mac and Cheese Bites (6)", "Fried Mac & Cheese Bites", "macaroni:55 cheddar_sauce:85 panko:28 egg:15 fryoil:14", "boil chill fill freeze fry_filled@180", 1, 3},
}},
{{"seven_eleven", "7-Eleven", {"7eleven", "711"}}, {
    {"sev_slush", DRK, "Cherry-Cola Swirl Slush", "Slurpee", "syrup_cola:45 syrup_cherry:35 seltzer:200 ice:220", "slush"},
    {"sev_taquitos", TAC, "Roller-Grill Beef Taquitos (3)", "Roller Grill Taquitos", "beef:70 tort_corn:75 mex_blend:28 seasoning_taco:3 fryoil:12", "brown wrap fry_filled@150"},
}},
    };
}

} // namespace bdd::menu
