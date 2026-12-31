#include "category_codes.hpp"
#include "menu_data.hpp"

namespace bdd::menu {

std::vector<RawChain> chicken_chains() {
    return {
{{"buffalo_wild_wings", "Buffalo Wild Wings", {"bww", "bdubs", "bw3"}}, {
    {"bww_trad_medium", CHK, "Medium Buffalo Bone-In Wings (10)", "Traditional Wings, Medium", "wings:450 tallow:14 sauce_buffalo:70 salt:3 celery:40 sauce_ranch:40", "fry_wings toss plate"},
    {"bww_boneless", CHK, "Honey Barbecue Boneless Wings (10)", "Boneless Wings, Honey BBQ", "chicken_breast:230 buttermilk:50 dredge:55 fryoil:22 bbq:55 honey:15", "tumble bread fry_nuggets toss plate", 1, 2},
    {"bww_mango_hab", CHK, "Mango Habanero Wings (10)", "Traditional Wings, Mango Habanero", "wings:450 tallow:14 sauce_mango_hab:75 salt:3", "fry_wings toss plate"},
    {"bww_parm_garlic", CHK, "Parmesan Garlic Wings (10)", "Traditional Wings, Parmesan Garlic", "wings:450 tallow:14 sauce_garlic_parm:60 parmesan:8 salt:2.5", "fry_wings toss plate"},
    {"bww_asian_zing", CHK, "Sweet Chili-Soy Boneless Wings (10)", "Boneless Wings, Asian Zing", "chicken_breast:230 buttermilk:50 dredge:55 fryoil:22 sauce_gochujang:65 sesame:2", "tumble bread fry_nuggets toss plate", 1, 2},
    {"bww_blazin", SAU, "Extremely Hot Jalapeno-Habanero Wing Sauce", "Blazin' Carolina Reaper Sauce", "sauce_hot:120 sauce_mango_hab:60 jalapeno:40 tomato_paste:20 garlic:6 butter:40 salt:2", "simmer@420 emulsify", 6},
    {"bww_pretzel_queso", SID, "Giant Knot Pretzel with Queso", "Bavarian Pretzel with Queso", "dough_pretzel:280 baking_soda:3 butter:12 salt:3 queso_white:90 mustard_honey:40", "bake_pretzel@780 sauce plate", 3, 1},
    {"bww_cauliflower", SID, "Crispy Buffalo Cauliflower", "Cauliflower Wings", "cauliflower:200 batter_beer:85 panko:20 fryoil:24 sauce_buffalo:45 sauce_ranch:40", "fry_side toss plate"},
    {"bww_mozz", SID, "Hand-Rolled Mozzarella Sticks (6)", "Mozzarella Sticks", "string_cheese:130 panko:35 flour_ap:12 egg:22 fryoil:17 marinara:50", "bread freeze fry_filled@120 plate", 2, 1},
    {"bww_chicken_wrap", SUB, "Buffalo Ranch Chicken Wrap", "Buffalo Ranch Chicken Wrap", "chicken_tender:130 dredge:30 fryoil:12 sauce_buffalo:25 tort_flour:95 lettuce:30 tomato:35 cheddar:20 sauce_ranch:25", "bread fry_tenders toss warm_tortilla sauce wrap"},
    {"bww_street_tacos", TAC, "Pub Chicken Street Tacos (3)", "Street Tacos", "chicken_thigh:120 tort_flour:75 pico:45 sauce_chipotle:25 cotija:10 cilantro:3 seasoning_taco:3", "grill_chicken warm_tortilla sauce stack"},
    {"bww_mac", PIZ, "Buffalo Chicken Mac and Cheese", "Buffalo Mac & Cheese", "macaroni:100 cheddar_sauce:140 chicken_breast:110 dredge:25 fryoil:10 sauce_buffalo:25 blue:12", "boil bread fry_nuggets sauce plate"},
}},
{{"wingstop", "Wingstop", {"wingstops"}}, {
    {"wst_lemon_pepper", CHK, "Lemon Pepper Butter Wings (10)", "Lemon Pepper Wings", "wings:450 fryoil:14 sauce_lemon_pepper:45 salt:2.5", "fry_wings toss"},
    {"wst_original_hot", CHK, "Original Hot Wings (10)", "Original Hot Wings", "wings:450 fryoil:14 sauce_buffalo:70 salt:2.5", "fry_wings toss"},
    {"wst_louisiana", CHK, "Louisiana Dry Rub Wings (10)", "Louisiana Rub Wings", "wings:450 fryoil:14 seasoning_cajun:9 butter:15 garlic:2", "fry_wings rub"},
    {"wst_garlic_parm", CHK, "Garlic Parmesan Wings (10)", "Garlic Parmesan Wings", "wings:450 fryoil:14 sauce_garlic_parm:55 parmesan:10 salt:2.5", "fry_wings toss"},
    {"wst_hickory", CHK, "Hickory Smoked Barbecue Wings (10)", "Hickory Smoked BBQ Wings", "wings:450 fryoil:14 bbq:70 salt:2.5", "fry_wings toss"},
    {"wst_atomic", CHK, "Habanero Fire Wings (10)", "Atomic Wings", "wings:450 fryoil:14 sauce_hot:35 sauce_mango_hab:40 jalapeno:10 salt:2", "fry_wings whisk toss"},
    {"wst_hawaiian", CHK, "Sweet Pineapple-Soy Wings (10)", "Hawaiian Wings", "wings:450 fryoil:14 sauce_teriyaki:35 pineapple:40 sauce_sweetsour:25 salt:1.5", "fry_wings whisk toss"},
    {"wst_korean_q", CHK, "Spicy Korean Glaze Wings (10)", "Spicy Korean Q Wings", "wings:450 fryoil:14 sauce_gochujang:65 sesame:2 salt:1.5", "fry_wings toss"},
    {"wst_boneless", CHK, "Boneless Lemon Pepper Bites (10)", "Boneless Wings", "chicken_breast:230 buttermilk:50 dredge:55 fryoil:22 sauce_lemon_pepper:30", "tumble bread fry_nuggets toss", 1, 2},
    {"wst_fries", SID, "Sugar-Dusted Seasoned Fries", "Seasoned Fries", "potato:220 fryoil:21 seasoning:4 sugar:3", "fries"},
    {"wst_cajun_corn", SID, "Cajun Fried Corn", "Cajun Fried Corn", "corn_cob:250 fryoil:10 butter:10 seasoning_cajun:4", "fries_frozen@180 rub"},
    {"wst_voodoo_fries", SID, "Voodoo-Style Loaded Fries", "Louisiana Voodoo Fries", "potato:220 fryoil:21 cheddar_sauce:55 sauce_ranch:30 seasoning_cajun:4", "fries sauce plate"},
    {"wst_ranch", SAU, "Thin Buttermilk Wing Ranch", "Wingstop Ranch", "mayo:120 buttermilk:120 seasoning_ranch:14 sour_cream:30", "whisk", 6},
}},
{{"kfc", "KFC", {"kentuckyfriedchicken"}}, {
    {"kfc_original_8", CHK, "Eleven-Spice Pressure-Fried Chicken (8 pieces)", "Original Recipe Chicken, 8 pc", "chicken_bonein:1000 buttermilk:200 egg:50 flour_ap:170 spice_herbs:28 msg:4 salt:14 fryoil:70", "tumble bread pressure_fry", 4, 4},
    {"kfc_extra_crispy", CHK, "Double-Dredged Extra Crunchy Chicken (8 pieces)", "Extra Crispy Chicken, 8 pc", "chicken_bonein:1000 buttermilk:220 dredge:260 fryoil:100 salt:4", "tumble bread bread fry_bonein", 4, 4},
    {"kfc_famous_bowl", BWL, "Mash, Corn, Popcorn Chicken and Gravy Bowl", "Famous Bowl", "potato_mash:200 corn:60 chicken_breast:80 dredge:22 fryoil:9 gravy:60 cheddar:20", "bread fry_nuggets warm sauce plate"},
    {"kfc_no_bun", CHK, "Chicken-for-a-Bun Bacon Sandwich", "Double Down", "chicken_breast:230 buttermilk:40 dredge:50 fryoil:20 bacon:20 jack:28 mayo:16", "bacon tumble bread fry_fillet sauce stack", 1, 2},
    {"kfc_pot_pie", BWL, "Flaky-Lid Chicken Pot Pie", "Chicken Pot Pie", "pie_crust:120 rotisserie:90 broth_chicken:110 cream:30 flour_ap:14 butter:14 potato:50 carrot:30 corn:20 salt:2", "simmer@420 bake_pie plate"},
    {"kfc_coleslaw", SID, "Finely Chopped Sweet Slaw (6)", "Cole Slaw", "cabbage:680 carrot:60 onion:20 mayo:115 buttermilk:60 milk:60 sugar:65 lemon_juice:30 vinegar:20 salt:4", "chop chill", 6, 2},
    {"kfc_mash_gravy", SID, "Mashed Potatoes and Peppered Gravy", "Mashed Potatoes & Gravy", "potato_mash:140 gravy:55", "warm sauce plate"},
    {"kfc_biscuit", SID, "Honey-Butter Biscuit", "Buttermilk Biscuit", "dough_biscuit:65 butter:6 honey:9", "bake_biscuit sauce"},
    {"kfc_popcorn", CHK, "Popcorn Nuggets", "Popcorn Chicken / Kentucky Fried Chicken Nuggets", "chicken_breast:150 buttermilk:30 flour_ap:28 spice_herbs:5 msg:1 fryoil:15 salt:1", "tumble bread fry_nuggets", 1, 2},
    {"kfc_bbq_wrap", SUB, "Honey Barbecue Chicken Snack Wrap", "KFC Wrap", "chicken_tender:55 dredge:14 fryoil:7 tort_flour:45 bbq:12 honey:3 coleslaw:22 pickle:8", "bread fry_tenders warm_tortilla sauce wrap"},
}},
{{"popeyes", "Popeyes", {"popeyeslouisianakitchen"}}, {
    {"pop_sandwich", CHK, "Buttermilk-Battered Brioche Chicken Sandwich", "Classic Chicken Sandwich", "chicken_breast:150 buttermilk:55 dredge:45 fryoil:17 bun_brioche:75 pickle:18 mayo:22", "tumble bread fry_fillet toast sauce stack", 1, 6},
    {"pop_spicy_sandwich", CHK, "Cajun-Mayo Spicy Chicken Sandwich", "Spicy Chicken Sandwich", "chicken_breast:150 buttermilk:55 dredge_spicy:45 fryoil:17 bun_brioche:75 pickle:18 mayo:20 seasoning_cajun:2 sauce_hot:4", "tumble bread fry_fillet toast sauce stack", 1, 6},
    {"pop_bonein", CHK, "Cajun-Marinated Bone-In Chicken (8 pieces)", "Bonafide Chicken, 8 pc", "chicken_bonein:1000 buttermilk:150 seasoning_cajun:18 sauce_hot:25 dredge_spicy:230 fryoil:95", "tumble bread fry_bonein", 4, 12},
    {"pop_cajun_fries", SID, "Cajun-Battered Fries", "Cajun Fries", "potato:170 batter_tempura:28 seasoning_cajun:4 fryoil:20", "fries"},
    {"pop_red_beans", SID, "Smoky Red Beans and Rice (6)", "Red Beans & Rice", "kidney:800 bacon:60 onion:80 celery:40 garlic:8 broth_chicken:400 rice:200 seasoning_cajun:8 butter:30", "bacon simmer@2700 steam_rice mash plate", 6},
    {"pop_biscuit", SID, "Extra-Buttery Drop Biscuit", "Biscuit", "dough_biscuit:65 butter:10", "bake_biscuit"},
    {"pop_shrimp", SEA, "Popcorn Shrimp Basket", "Popcorn Shrimp", "shrimp:130 dredge_spicy:35 fryoil:14 sauce_tartar:30", "bread fry_shrimp plate"},
    {"pop_blackened", CHK, "Blackened Chicken Dipping Strips (3)", "Blackened Tenders", "chicken_tender:150 seasoning_cajun:4 butter:8 sauce_ranch:30", "rub grill_chicken@480 plate"},
}},
{{"chick_fil_a", "Chick-fil-A", {"chickfila", "cfa"}}, {
    {"cfa_sandwich", CHK, "Pickle-Brined Pressure-Cooked Chicken Sandwich", "Chick-fil-A Chicken Sandwich", "chicken_breast:125 pickle_brine:60 milk:30 egg:15 dredge:32 sugar_powdered:3 peanut_oil:13 bun_plain:65 butter:6 pickle:12", "tumble bread pressure_fillet toast stack", 1, 2},
    {"cfa_spicy_deluxe", CHK, "Spicy Deluxe Pepper Jack Chicken Sandwich", "Spicy Deluxe Sandwich", "chicken_breast:125 pickle_brine:60 milk:30 egg:15 dredge_spicy:32 peanut_oil:13 bun_plain:65 butter:6 pickle:12 pepperjack:21 leaf:14 tomato:35", "tumble bread pressure_fillet toast stack", 1, 2},
    {"cfa_nuggets", CHK, "Pickle-Brined Nuggets (12)", "Chick-fil-A Nuggets", "chicken_breast:170 pickle_brine:80 milk:35 egg:18 dredge:38 sugar_powdered:4 peanut_oil:16", "tumble bread fry_nuggets", 1, 2},
    {"cfa_grilled_nuggets", CHK, "Smoky Grilled Nuggets (12)", "Grilled Nuggets", "chicken_breast:180 pickle_brine:80 lemon_juice:6 oil:5 garlic:2 seasoning:2", "tumble grill_chicken@480", 1, 2},
    {"cfa_waffle_fries", SID, "Waffle-Cut Potato Fries", "Waffle Potato Fries", "potato:190 fryoil:19 salt:1.6", "fries"},
    {"cfa_mac", SID, "Baked Three-Cheese Mac (6)", "Mac & Cheese", "macaroni:320 cheddar:180 american:120 parmesan:40 milk:480 cream:80 butter:30", "boil simmer@300 bake_casserole", 6},
    {"cfa_minis", BRK, "Yeast-Roll Chicken Minis (4)", "Chick-n-Minis", "bun_slider:85 chicken_breast:75 pickle_brine:35 dredge:18 peanut_oil:7 honey:6 butter:7", "tumble bread fry_nuggets oven_toast sauce stack", 1, 2},
    {"cfa_sauce", SAU, "Smoky Honey Mustard Barbecue Sauce", "Chick-fil-A Sauce", "mayo:120 honey:35 mustard:20 bbq:30 mustard_dijon:8 lemon_juice:5", "whisk", 8},
    {"cfa_polynesian", SAU, "Sweet and Sour Red Dip", "Polynesian Sauce", "ketchup:60 sugar:70 vinegar:45 oil:30 cornstarch:4 water:40 salt:2", "simmer@300 emulsify", 8},
    {"cfa_lemonade", DRK, "Three-Ingredient Fresh Lemonade", "Chick-fil-A Lemonade", "lemon_juice:55 sugar:48 water:300 ice:150", "whisk cold"},
    {"cfa_frosted_lemonade", FRZ, "Frosted Lemonade", "Frosted Lemonade", "softserve_mix:230 lemon_juice:35 sugar:28 water:90", "softserve shake"},
    {"cfa_cobb", BWL, "Nugget Cobb Salad", "Cobb Salad", "chicken_breast:130 pickle_brine:50 dredge:28 peanut_oil:12 romaine:120 egg:50 bacon_bits:15 mex_blend:28 corn:35 tomato:50 sauce_ranch:45", "tumble bread fry_nuggets egg_ring cold", 1, 2},
}},
{{"raising_canes", "Raising Cane's", {"canes", "raisingcaneschickenfingers"}}, {
    {"rc_box", CHK, "Four-Finger Chicken Box", "The Box Combo", "chicken_tender:200 buttermilk:55 egg:15 dredge:48 fryoil:36 potato:150 texas_toast:50 butter:8 garlic:1 coleslaw:90 sauce_cane:45 salt:1.5", "tumble bread fry_tenders fries toast sauce plate", 1, 12},
    {"rc_sandwich", CHK, "Three-Finger Sandwich", "The Sandwich Combo", "chicken_tender:150 buttermilk:40 egg:10 dredge:36 fryoil:14 bun_plain:75 lettuce:20 sauce_cane:40", "tumble bread fry_tenders toast sauce stack", 1, 12},
    {"rc_toast", SID, "Garlic Butter Texas Toast (2)", "Texas Toast", "texas_toast:100 butter:18 garlic:2 sesame:1 salt:0.6", "toast@90"},
    {"rc_sauce", SAU, "Tangy Black Pepper Finger Sauce", "Cane's Sauce", "mayo:120 ketchup:60 worcestershire:10 garlic:2 seasoning:2", "whisk chill", 6, 4},
}},
{{"zaxbys", "Zaxby's", {}}, {
    {"zax_fingerz", CHK, "Chicken Finger Plate", "Chicken Fingerz Plate", "chicken_tender:220 buttermilk:55 dredge:50 fryoil:36 potato:150 texas_toast:50 butter:8 coleslaw:85 sauce_cane:45 seasoning:3", "tumble bread fry_tenders fries toast sauce plate", 1, 4},
    {"zax_signature", CHK, "Double-Breaded Pickle Chicken Sandwich", "Signature Sandwich", "chicken_breast:140 buttermilk:45 dredge:42 fryoil:16 bun_potato:70 pickle:24 sauce_cane:24", "tumble bread fry_fillet toast sauce stack", 1, 4},
    {"zax_sauce", SAU, "Peppery Pink Dip", "Zax Sauce", "mayo:120 ketchup:40 worcestershire:8 garlic:3 spice_chili:1 salt:1", "whisk chill", 6, 2},
    {"zax_fried_pickles", SID, "Spicy Fried Pickles", "Fried Pickles", "pickle:130 dredge_spicy:40 buttermilk:30 fryoil:16 sauce_ranch:35", "fry_side plate"},
    {"zax_caesar", BWL, "Grilled Chicken Caesar Salad", "Caesar Zalad", "chicken_breast:150 romaine:150 parmesan:18 crouton:25 sauce_caesar:45 salt:1.2", "grill_chicken cold"},
}},
{{"churchs", "Church's Texas Chicken", {"churchschicken", "churchstexaschicken"}}, {
    {"chu_texas_chicken", CHK, "Big-Cut Crunchy Fried Chicken (4 pieces)", "Original Texas Style Chicken", "chicken_bonein:560 buttermilk:90 dredge:120 fryoil:48 salt:3", "tumble bread fry_bonein", 2, 8},
    {"chu_honey_biscuit", SID, "Honey-Drenched Biscuit", "Honey-Butter Biscuit", "dough_biscuit:60 butter:8 honey:14", "bake_biscuit sauce"},
    {"chu_okra", SID, "Fried Okra", "Fried Okra", "okra:140 cornmeal:40 buttermilk:20 fryoil:15", "fry_side"},
    {"chu_jalapeno_bombers", SID, "Cheese-Filled Jalapeno Bites (4)", "Jalapeno Cheese Bombers", "jalapeno:50 cheddar:35 cream_cheese:20 panko:22 flour_ap:8 fryoil:12", "chop fry_side"},
}},
{{"bojangles", "Bojangles", {}}, {
    {"boj_cajun_filet", BRK, "Cajun Chicken Fillet Biscuit", "Cajun Filet Biscuit", "chicken_breast:95 buttermilk:30 seasoning_cajun:3 dredge_spicy:26 fryoil:10 dough_biscuit:90", "tumble bread fry_fillet bake_biscuit stack", 1, 8},
    {"boj_bo_rounds", SID, "Onion-Flecked Potato Rounds", "Bo-Rounds", "potato_shred:140 onion:12 cornstarch:6 fryoil:14 seasoning:2", "chop fry_side"},
    {"boj_dirty_rice", SID, "Dirty Rice (6)", "Dirty Rice", "rice:280 sausage_pork:250 onion:80 bell_pepper:50 celery:40 broth_chicken:450 seasoning_cajun:9", "brown steam_rice toss plate", 6},
    {"boj_berry_biscuit", SWT, "Iced Blueberry Biscuit", "Bo-Berry Biscuit", "dough_biscuit:85 blueberry:20 sugar_powdered:18 milk:4", "bake_biscuit dip_glaze"},
}},
{{"daves_hot_chicken", "Dave's Hot Chicken", {"daves"}}, {
    {"dhc_tender_combo", CHK, "Nashville Hot Tenders on Bread (2)", "Dave's #1: 2 Tenders", "chicken_tender:200 buttermilk:50 dredge_spicy:46 fryoil:18 sauce_nashville:30 texas_toast:45 pickle:24 sauce_cane:30", "tumble bread fry_tenders dip_oil sauce plate", 1, 6},
    {"dhc_slider", CHK, "Nashville Hot Slaw Slider", "Dave's Slider", "chicken_tender:100 buttermilk:25 dredge_spicy:23 fryoil:9 sauce_nashville:15 bun_potato:50 coleslaw:35 pickle:12 sauce_cane:15", "tumble bread fry_tenders dip_oil toast sauce stack", 1, 6},
    {"dhc_cheese_fries", SID, "Hot Chicken Loaded Cheese Fries", "Top-Loaded Fries", "potato:200 fryoil:28 chicken_tender:90 dredge_spicy:22 cheddar_sauce:50 sauce_nashville:12 sauce_cane:25 pickle:12 salt:1", "bread fry_tenders fries sauce plate"},
    {"dhc_paste", SAU, "Six-Level Cayenne Oil Paste", "Dave's Spice Blend", "oil:120 seasoning_cajun:14 spice_chili:20 sugar_brown:18 garlic:4 salt:4", "whisk", 8},
}},
{{"jollibee", "Jollibee", {}}, {
    {"jol_joy", CHK, "Crispy-Skinned Fried Chicken with Gravy (2 pieces)", "Chickenjoy", "chicken_bonein:280 dredge_corn:50 fryoil:22 garlic:4 sauce_soy:6 gravy:70 salt:1", "tumble bread fry_bonein sauce plate", 1, 8},
    {"jol_spaghetti", PIZ, "Sweet Banana-Ketchup Spaghetti", "Jolly Spaghetti", "spaghetti:90 beef:45 hotdog_pork:35 marinara:80 ketchup:35 banana:15 sugar:8 cheddar:18", "boil brown simmer@600 plate"},
    {"jol_peach_mango", SWT, "Fried Peach-Mango Hand Pie", "Peach Mango Pie", "pie_crust:60 peach:25 mango:25 sugar:8 cornstarch:2 fryoil:9", "fill fry_pastry"},
    {"jol_yumburger", BUR, "Sweet-Style Thin Burger with Dressing", "Yumburger", "beef:50 bun_plain:52 mayo:12 ketchup:6 sugar:1 onion:5 salt:0.6", "flat_patty toast sauce stack"},
}},
{{"boston_market", "Boston Market", {}}, {
    {"bos_half_chicken", BWL, "Herb Rotisserie-Style Half Chicken Plate", "Half Rotisserie Chicken", "chicken_half:620 oil:10 spice_herbs:8 lemon_juice:15 garlic:6 potato_mash:180 corn:90 salt:4", "rub roast_chicken plate", 2, 4},
    {"bos_meatloaf", BWL, "Glazed Meatloaf (8 slices)", "Meatloaf", "beef:900 egg:100 panko:90 milk:120 onion:90 ketchup:150 sugar_brown:30 worcestershire:15 salt:12", "chop bake_pan@3600 dip_glaze plate", 8},
    {"bos_creamed_spinach", SID, "Creamed Spinach (4)", "Creamed Spinach", "spinach:500 cream_cheese:90 cream:90 parmesan:30 garlic:5 butter:20 salt:3", "steam_veg simmer@300 plate", 4},
    {"bos_cornbread", SID, "Sweet Cornbread (9)", "Cornbread", "flour_ap:180 cornmeal:170 sugar:130 egg:100 milk:280 butter:90 baking_soda:3", "whisk bake_pan@1500", 9},
}},
{{"slim_chickens", "Slim Chickens", {}}, {
    {"slim_tenders", CHK, "Buttermilk Tenders with House Ranch (5)", "Chicken Tenders", "chicken_tender:250 buttermilk:65 dredge:58 fryoil:22 sauce_ranch:45", "tumble bread fry_tenders plate", 1, 12},
    {"slim_waffles", BRK, "Chicken and Waffles", "Chicken and Waffles", "chicken_tender:150 buttermilk:40 dredge:36 fryoil:14 batter_pancake:170 butter:12 syrup_maple:50", "tumble bread fry_tenders pancake@200 plate", 1, 4},
    {"slim_jar", SWT, "Cookies and Cream Dessert Jar", "Oreo Jar Dessert", "cookies_oreo:45 cream_cheese:50 whipped:60 filling_custard:70", "whisk chill cold", 1, 2},
}},
    };
}

} // namespace bdd::menu
