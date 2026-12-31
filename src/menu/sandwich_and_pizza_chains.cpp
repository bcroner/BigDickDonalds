#include "category_codes.hpp"
#include "menu_data.hpp"

namespace bdd::menu {

std::vector<RawChain> sandwich_and_pizza_chains() {
    return {
{{"subway", "Subway", {}}, {
    {"sub_italian", SUB, "Footlong Italian Cold Cut Trio", "Italian B.M.T.", "sub_roll:190 salami:42 pepperoni:30 ham:56 provolone:42 lettuce:40 tomato:60 onion_red:15 olives:12 banana_pepper:15 pickle:15 oil_vinegar:20", "bake_bread@420 cold", 2},
    {"sub_meatball", SUB, "Footlong Meatball Marinara", "Meatball Marinara", "sub_roll:190 meatball:200 marinara:140 provolone:42 parmesan:6", "warm sauce oven_toast stack", 2},
    {"sub_teriyaki", SUB, "Footlong Sweet Onion Chicken", "Sweet Onion Chicken Teriyaki", "sub_roll_wheat:190 chicken_breast:200 sauce_teriyaki:45 onion_red:20 spinach:20 cucumber:40 bell_pepper:25 tomato:60 honey:10", "grill_chicken toss oven_toast sauce stack", 2},
    {"sub_tuna", SUB, "Footlong Tuna Salad", "Tuna Sub", "sub_roll:190 tuna:140 mayo:50 provolone:42 lettuce:40 tomato:60 cucumber:40 pickle:15", "chop cold", 2},
    {"sub_steak", SUB, "Footlong Steak and Cheese", "Steak & Cheese", "sub_roll:190 steak_shaved:180 american_white:42 fajita_veg:70 sauce_chipotle:25 salt:1.5", "griddle_veg shave_steak oven_toast sauce stack", 2},
    {"sub_cookie", SWT, "Soft-Baked Chocolate Chip Cookies (12)", "Chocolate Chip Cookie", "dough_cookie:540", "bake_cookie", 12},
}},
{{"jersey_mikes", "Jersey Mike's", {"jerseymikessubs"}}, {
    {"jm_original", SUB, "Giant-Style Italian, Mike's Way", "#13 The Original Italian", "sub_roll:120 provolone:30 ham:35 capicola:25 salami:25 pepperoni:20 lettuce:35 tomato:45 onion:15 oil_vinegar:18", "cold"},
    {"jm_philly", SUB, "Griddled Cheesesteak", "#17 Mike's Famous Philly", "sub_roll:120 steak_shaved:150 american_white:42 fajita_veg:60 salt:1.5", "griddle_veg shave_steak toast stack"},
    {"jm_chipotle_steak", SUB, "Chipotle Cheesesteak", "#43 Chipotle Cheese Steak", "sub_roll:120 steak_shaved:150 american_white:42 fajita_veg:60 sauce_chipotle:28 salt:1.5", "griddle_veg shave_steak toast sauce stack"},
    {"jm_club", SUB, "Turkey, Ham and Bacon Club Sub", "#8 Club Sub", "sub_roll:120 turkey:55 ham:35 bacon:18 provolone:30 mayo:18 lettuce:35 tomato:45 onion:15 oil_vinegar:15", "bacon cold"},
}},
{{"jimmy_johns", "Jimmy John's", {}}, {
    {"jj_vito", SUB, "Italian on French Roll", "Vito", "sub_roll:110 salami:28 capicola:28 provolone:28 lettuce:35 tomato:40 onion:12 oil_vinegar:16", "cold"},
    {"jj_turkey_tom", SUB, "Turkey, Tomato and Mayo Sub", "Turkey Tom", "sub_roll:110 turkey:75 mayo:22 lettuce:35 tomato:40", "cold"},
    {"jj_unwich", SUB, "Lettuce-Wrapped Turkey Club", "Unwich", "leaf:120 turkey:75 bacon:20 provolone:28 mayo:22 tomato:45", "bacon wrap"},
    {"jj_chips", SID, "Kettle-Cooked Potato Chips", "Jimmy Chips", "potato:130 peanut_oil:16 salt:1", "chips"},
}},
{{"firehouse_subs", "Firehouse Subs", {"firehouse"}}, {
    {"fh_hook", SUB, "Steamed Turkey, Ham and Jack Sub", "Hook & Ladder", "sub_roll:110 turkey:70 ham:70 jack:35 mayo:18 mustard_dijon:6 lettuce:25 tomato:40 onion:10 pickle_spear:28", "steam_veg@120 toast sauce stack"},
    {"fh_brisket", SUB, "Smoked Brisket and Cheddar Sub", "Smokehouse Beef & Cheddar Brisket", "sub_roll:110 brisket:120 cheddar:35 bbq:28 mayo:14", "steam_veg@180 toast sauce stack"},
}},
{{"quiznos", "Quiznos", {}}, {
    {"qz_mesquite", SUB, "Toasted Mesquite Chicken Bacon Sub", "Mesquite Chicken", "sub_roll:110 chicken_breast:110 bacon:20 cheddar:30 sauce_ranch:22 bbq:14 lettuce:25 tomato:40 onion_red:10 salt:1", "bacon grill_chicken oven_toast sauce stack"},
    {"qz_french_dip", SUB, "Toasted Prime-Rib-Style Dip", "French Dip", "sub_roll:110 roast_beef:120 provolone:30 onion_grill:30 broth_beef:90 sauce_horsey:14", "warm oven_toast sauce stack"},
}},
{{"potbelly", "Potbelly Sandwich Works", {}}, {
    {"pb_wreck", SUB, "Four-Meat Hearth-Toasted Sandwich", "A Wreck", "sub_roll:105 salami:25 roast_beef:35 turkey:35 ham:30 swiss:25 mayo:14 lettuce:25 tomato:35 giardiniera:15", "oven_toast sauce stack"},
    {"pb_oatmeal_cookie", SWT, "Oatmeal Chocolate Chip Cookies (12)", "Oatmeal Chocolate Chip Cookie", "dough_cookie:480 oats:110 butter:30", "chop bake_cookie", 12},
}},
{{"arbys", "Arby's", {}}, {
    {"arb_classic", SUB, "Shaved Roast Beef on Sesame Bun", "Classic Roast Beef", "roast_beef:88 bun_sesame:65", "warm@120 toast stack"},
    {"arb_beef_cheddar", SUB, "Roast Beef and Cheddar Sauce on Onion Roll", "Classic Beef 'n Cheddar", "roast_beef:88 bun_onion:68 cheddar_sauce:42 bbq_sc:14", "warm@120 toast sauce stack"},
    {"arb_brisket", SUB, "Smokehouse Brisket with Crispy Onions", "Smokehouse Brisket", "brisket:110 bun_star:75 cheddar:21 onion_crisp:14 bbq:16 mayo:14", "warm toast sauce stack"},
    {"arb_french_dip", SUB, "French Dip and Swiss", "Classic French Dip & Swiss", "roast_beef:130 sub_roll:85 swiss:28 broth_beef:90", "warm toast melt stack"},
    {"arb_reuben", SUB, "Marble Rye Reuben", "Corned Beef Reuben", "corned_beef:110 rye:80 swiss:28 sauerkraut:45 sauce_burger:25 butter:6", "warm@120 press sauce stack"},
    {"arb_gyro", SUB, "Greek Gyro", "Greek Gyro", "gyro:110 pita:75 sauce_tzatziki:45 lettuce:20 tomato:35 onion_red:10", "warm warm_tortilla sauce wrap"},
    {"arb_curly", SID, "Peppery Curly Fries", "Curly Fries", "potato:180 batter_tempura:26 seasoning_cajun:3 seasoning:2 fryoil:21", "fries"},
    {"arb_mozz", SID, "Mozzarella Sticks (4)", "Mozzarella Sticks", "string_cheese:85 panko:22 flour_ap:8 egg:15 fryoil:11 marinara:30", "bread freeze fry_filled@120 plate", 1, 1},
    {"arb_jamocha", FRZ, "Coffee-Chocolate Shake", "Jamocha Shake", "ice_cream:260 milk:80 espresso:9 water:30 syrup_choc:22 whipped:15", "espresso shake"},
    {"arb_horsey", SAU, "Creamy Horseradish Sauce", "Horsey Sauce", "mayo:130 horseradish:40 sugar:8 vinegar:8 salt:1", "whisk", 10},
    {"arb_sauce", SAU, "Tangy Roast Beef Sauce", "Arby's Sauce", "ketchup:180 vinegar:20 sugar_brown:18 worcestershire:8 sauce_hot:5 garlic:2 water:25", "whisk simmer@300", 12},
}},
{{"panera", "Panera Bread", {"panerabread"}}, {
    {"pan_broccoli_cheddar", BWL, "Broccoli Cheddar Soup in a Sourdough Bowl", "Broccoli Cheddar Soup Bread Bowl", "sourdough:230 broccoli:80 carrot:25 onion:20 butter:14 flour_ap:12 milk:140 cream:50 broth_chicken:120 cheddar:65 salt:1", "chop simmer@1200 sauce plate"},
    {"pan_mac", PIZ, "White Cheddar Shell Mac", "Mac & Cheese", "macaroni:95 cheddar:55 american_white:30 milk:120 cream:30 butter:8", "boil simmer@240 plate"},
    {"pan_frontega", SUB, "Chipotle Chicken Pressed Ciabatta", "Chipotle Chicken Avocado Melt", "bun_ciabatta:110 chicken_breast:110 mozzarella:30 avocado:45 sauce_chipotle:22 cilantro:3 banana_pepper:12 salt:1", "grill_chicken sauce press"},
    {"pan_fuji", BWL, "Apple Chicken Salad", "Fuji Apple Salad with Chicken", "chicken_breast:115 romaine:80 greens:60 apple:50 pecans:15 blue:18 tomato:45 vinaigrette:42 salt:1", "grill_chicken cold"},
    {"pan_cinnamon_bagel", SWT, "Cinnamon Crunch Bagel", "Cinnamon Crunch Bagel", "bagel:105 sugar_cinnamon:16 butter:6", "oven_toast"},
    {"pan_strawberry_lemonade", DRK, "Strawberry Mint-Style Lemonade (caffeine-free)", "Strawberry Lemon Lemonade", "lemon_juice:45 sugar:32 strawberry:50 water:300 ice:150", "blend_ice"},
}},
{{"schlotzskys", "Schlotzsky's", {}}, {
    {"sch_original", SUB, "Sourdough-Bun Three-Cheese Cold Cut Toastie", "The Original", "bun_ciabatta:115 ham:45 salami:35 mozzarella:20 cheddar:20 parmesan:6 olives:18 onion_red:12 lettuce:20 tomato:40 mustard:8", "oven_toast stack"},
}},
{{"pizza_hut", "Pizza Hut", {}}, {
    {"ph_pan_pepperoni", PIZ, "Oil-Crisped Pan Pepperoni Pizza (8 slices)", "Original Pan Pizza, Pepperoni", "dough_pizza:560 oil:40 sauce_pizza:170 mozzarella:280 pepperoni:75", "knead bake_pan_pizza", 4, 4},
    {"ph_supreme", PIZ, "Everything Supreme Pan Pizza (8 slices)", "Supreme Pizza", "dough_pizza:560 oil:40 sauce_pizza:170 mozzarella:280 pepperoni:50 sausage_italian:90 beef:60 mushroom:50 onion_red:35 bell_pepper:45", "knead brown bake_pan_pizza", 4, 4},
    {"ph_stuffed_crust", PIZ, "Mozzarella-Stuffed Crust Pizza (8 slices)", "Original Stuffed Crust", "dough_pizza:680 string_cheese:220 sauce_pizza:180 mozzarella:250 pepperoni:65", "knead fill bake_pizza@720", 5, 4},
    {"ph_breadsticks", SID, "Garlic Parmesan Breadsticks (8)", "Breadsticks", "dough_pizza:420 butter:35 garlic:6 parmesan:15 salt:2 marinara:120", "knead bake_bread sauce", 4, 2},
    {"ph_personal", PIZ, "Six-Inch Personal Pan Cheese Pizza", "Personal Pan Pizza", "dough_pizza:150 oil:12 sauce_pizza:45 mozzarella:75", "bake_pan_pizza@720", 1, 4},
}},
{{"dominos", "Domino's", {"dominospizza"}}, {
    {"dom_hand_tossed", PIZ, "Garlic-Crust Hand-Tossed Pepperoni (8 slices)", "Hand Tossed Pepperoni Pizza", "dough_pizza:480 sauce_pizza:160 mozzarella:260 pepperoni:75 butter:20 garlic:4", "knead bake_pizza sauce", 4, 24},
    {"dom_philly", PIZ, "Cheesesteak Pizza (8 slices)", "Philly Cheese Steak Pizza", "dough_pizza:480 steak_shaved:180 american_white:60 provolone:150 onion:40 bell_pepper:40 mushroom:40 salt:1.5", "knead shave_steak bake_pizza", 4, 24},
    {"dom_cheesy_bread", SID, "Stuffed Cheesy Bread (8)", "Stuffed Cheesy Bread", "dough_pizza:400 mozzarella:130 cheddar:60 butter:20 garlic:4 cornmeal:8", "knead fill bake_bread@960", 4, 4},
    {"dom_boneless", CHK, "Oven-Finished Boneless Chicken with Bacon", "Specialty Chicken, Crispy Bacon & Tomato", "chicken_breast:200 dredge:45 fryoil:18 sauce_garlic_white:30 mozzarella:50 bacon_bits:18 tomato:35", "bread fry_nuggets melt plate", 2},
    {"dom_lava_cake", SWT, "Molten Chocolate Cakes (2)", "Chocolate Lava Crunch Cake", "dough_brownie:180 frosting_choc:40 sugar_powdered:5", "fill bake_pan@840", 2},
    {"dom_parm_bites", SID, "Parmesan Bread Bites (16)", "Parmesan Bread Bites", "dough_pizza:280 butter:28 garlic:4 parmesan:15", "bake_bread@600 toss", 3, 4},
}},
{{"little_caesars", "Little Caesars", {}}, {
    {"lc_hot_ready", PIZ, "Ready-Any-Time Pepperoni Pizza (8 slices)", "HOT-N-READY Pepperoni", "dough_pizza:450 sauce_pizza:150 mozzarella:190 pepperoni:60", "knead bake_pizza", 4, 24},
    {"lc_detroit", PIZ, "Caramelized-Edge Deep Dish (8 squares)", "Detroit-Style Deep Dish", "dough_pizza:620 oil:30 sauce_pizza:170 mozzarella:200 jack:110 pepperoni:70", "knead bake_pan_pizza", 4, 24},
    {"lc_crazy_bread", SID, "Garlic Butter Bread Sticks (8)", "Crazy Bread", "dough_pizza:380 butter:35 garlic:5 parmesan:14 salt:2", "bake_bread@600 toss", 4, 4},
    {"lc_crazy_sauce", SAU, "Warm Dipping Pizza Sauce", "Crazy Sauce", "tomato_crushed:250 tomato_paste:30 garlic:4 sugar:6 oil:8 salt:3", "whisk simmer@600", 6},
}},
{{"papa_johns", "Papa Johns", {"papajohnspizza"}}, {
    {"pj_works", PIZ, "Loaded Works Pizza (8 slices)", "The Works", "dough_pizza:500 sauce_pizza:170 mozzarella:250 pepperoni:45 ham_canadian:50 sausage_italian:80 onion:35 bell_pepper:40 mushroom:45 olives:25", "knead brown bake_pizza", 4, 48},
    {"pj_garlic_sauce", SAU, "Garlic Butter Dipping Sauce", "Special Garlic Sauce", "butter:120 oil:40 garlic:10 salt:3 lemon_juice:4", "simmer@180 emulsify", 6},
    {"pj_papadia", SUB, "Folded Flatbread Pizza Sandwich", "Papadia, Italian", "dough_pizza:170 salami:35 sausage_italian:50 mozzarella:60 banana_pepper:20 marinara:40", "brown bake_pizza@420 wrap"},
}},
{{"papa_murphys", "Papa Murphy's", {}}, {
    {"pm_cowboy", PIZ, "Take-and-Bake Cowboy Pizza (8 slices)", "Cowboy Pizza", "dough_pizza:500 sauce_pizza:170 mozzarella:230 cheddar:60 pepperoni:55 sausage_italian:90 mushroom:50 olives:30 garlic:4", "knead brown bake_pizza@840", 4, 4},
}},
{{"sbarro", "Sbarro", {}}, {
    {"sb_ny_slice", PIZ, "XL New York Slice", "XL NY Cheese Slice", "dough_pizza:130 sauce_pizza:40 mozzarella:75", "bake_pizza", 1, 24},
    {"sb_stromboli", PIZ, "Pepperoni Stromboli", "Pepperoni Stromboli", "dough_pizza:170 mozzarella:95 pepperoni:35 marinara:40 butter:5", "fill bake_bread@1080 sauce", 1, 24},
    {"sb_ziti", PIZ, "Baked Ziti (6)", "Baked Ziti", "macaroni:450 marinara:700 mozzarella:280 parmesan:50 sour_cream:120", "boil bake_casserole plate", 6},
}},
{{"cicis", "Cicis Pizza", {"cicispizza"}}, {
    {"cic_mac_pizza", PIZ, "Mac and Cheese Pizza (8 slices)", "Mac & Cheese Pizza", "dough_pizza:450 macaroni:120 cheddar_sauce:230 mozzarella:130", "knead boil bake_pizza", 4, 4},
    {"cic_cinnamon_rolls", SWT, "Mini Glazed Cinnamon Rolls (12)", "Cinnamon Rolls", "dough_cinnamon:480 sugar_cinnamon:70 butter:40 glaze_donut:90", "bake_rolls dip_glaze", 12},
}},
{{"fazolis", "Fazoli's", {}}, {
    {"faz_breadstick", SID, "Unlimited-Style Garlic Breadsticks (6)", "Garlic Breadsticks", "dough_pizza:360 butter:45 garlic:6 salt:3", "bake_bread@720 sauce", 3, 2},
    {"faz_alfredo", PIZ, "Fettuccine Alfredo", "Fettuccine Alfredo", "spaghetti:110 sauce_alfredo:170 parmesan:12", "boil sauce plate"},
}},
{{"costco_food_court", "Costco Food Court", {"costco"}}, {
    {"cos_combo_dog", DOG, "Quarter-Pound-Plus Beef Dog and Soda", "$1.50 Hot Dog Combo", "hotdog:125 bun_sesame:90 mustard:8 relish:15 onion:10 syrup_cola:60 seltzer:400", "steam_dog steam_bun sauce stack fountain"},
    {"cos_chicken_bake", SUB, "Caesar Chicken Bacon Bake", "Chicken Bake", "dough_pizza:180 chicken_breast:110 bacon_bits:14 mozzarella:60 parmesan:8 sauce_caesar:35 salt:1", "grill_chicken fill bake_bread@1080", 1, 2},
    {"cos_churro", SWT, "Cinnamon Sugar Churro", "Churro", "batter_churro:90 fryoil:12 sugar_cinnamon:12", "fry_pastry toss"},
    {"cos_slice", PIZ, "Eighteen-Inch Cheese Pizza (12 slices)", "Food Court Cheese Pizza", "dough_pizza:850 sauce_pizza:280 mozzarella:560 provolone:120 parmesan:40", "knead bake_pizza@660", 6, 24},
}},
    };
}

} // namespace bdd::menu
