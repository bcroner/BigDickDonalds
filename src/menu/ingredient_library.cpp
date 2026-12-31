#include "menu_data.hpp"

namespace bdd::menu {

// key|name|storage temp C|USD per kg|protein|carbs|fat (g per 100 g)|sodium mg per 100 g|allergens|raw class
//
// Energy is derived from the macros (4/4/9 kcal per g) so the two can never disagree.
// Allergens: W wheat, M milk, E egg, S soy, P peanut, N tree nut, F fish, C crustacean, Z sesame.
// Raw class sets the minimum core temperature the robot must verify:
//   p poultry 73.9 C | g ground meat 71.1 C | e egg 71.1 C | w whole-muscle meat 62.8 C | f fish/shellfish 62.8 C
// Values are typical US grocery figures, as purchased. Branded products vary: check your own labels.
const char* ingredient_table() {
    return R"TABLE(
beef|80/20 Ground Beef|4|9.90|17.2|0|20|66||g
beef_lean|90/10 Ground Beef|4|12.50|20|0|10|66||g
beef_angus|Angus Chuck-Brisket Grind|4|13.00|17.5|0|21|66||g
bacon|Thick-Cut Smoked Bacon|4|13.00|12.6|1.3|39.7|660||w
sausage_pork|Sage Pork Breakfast Sausage|4|8.80|15|1|27|740||g
sausage_italian|Italian Sausage, Loose|4|9.50|14.3|2|25|730||g
steak_sirloin|Sirloin Steak|4|19.00|20.5|0|11|55||w
steak_skirt|Marinated Skirt Steak (Carne Asada)|4|24.00|20|1.5|13|420||w
steak_shaved|Shaved Ribeye|4|22.00|18|0|20|60||w
pork_shoulder|Pork Shoulder|4|6.50|17.5|0|16|65||w
pork_loin_cutlet|Pork Loin Cutlet|4|8.80|21|0|6|55||w
chicken_breast|Boneless Skinless Chicken Breast|4|7.70|22.5|0|2.6|65||p
chicken_thigh|Boneless Skinless Chicken Thigh|4|7.70|19.6|0|7|82||p
chicken_tender|Chicken Tenderloins|4|9.50|22|0|2|70||p
chicken_ground|Ground Chicken|4|8.80|17.5|0|8|70||p
wings|Chicken Wings, Party Cut (bone-in weight)|4|7.70|9.5|0|7.7|45||p
chicken_bonein|Chicken Pieces, Bone-In Skin-On|4|4.40|12.5|0|9.5|50||p
chicken_half|Half Chicken, Bone-In Skin-On|4|4.20|12.5|0|9.5|50||p
egg|Large Egg|4|6.50|12.6|0.7|9.5|142|E|e
egg_white|Liquid Egg White|4|7.00|10.9|0.7|0.2|166|E|e
cod|Alaskan Pollock or Cod Fillet|2|17.00|17|0|0.7|75|F|f
shrimp|Peeled Shrimp|2|20.00|20|0.2|0.5|250|C|f
clam|Clam Strips|2|22.00|13|3|1|300||f
salmon|Salmon Fillet|2|26.00|20|0|13|59|F|f
hotdog|All-Beef Frank|4|11.00|11|3|28|980||
hotdog_pork|Pork-Beef Frank|4|7.50|11|4|27|1000||
polish|Smoked Polish Sausage|4|9.50|13|3|27|950||
corndog_frank|Turkey-Beef Corn Dog Frank|4|7.00|11|5|22|1000||
ham|Smoked Ham, Sliced|4|11.00|18|2|5|1150||
ham_canadian|Canadian Bacon|4|14.00|21|1.5|6|1100||
turkey|Roast Turkey Breast, Sliced|4|14.00|18|3|2|950||
roast_beef|Roast Beef, Shaved|4|20.00|21|1|5|750||
corned_beef|Corned Beef, Sliced|4|20.00|18|0.5|14|1000||
brisket|Smoked Brisket, Sliced (cooked ahead)|4|30.00|27|1|18|500||
pulled_pork|Pulled Pork (cooked ahead)|4|14.00|24|2|14|450||
barbacoa|Chipotle Shredded Beef (cooked ahead)|4|20.00|22|2|9|520||
carnitas|Carnitas (cooked ahead)|4|14.00|23|0.5|15|480||
rotisserie|Rotisserie Chicken Meat, Pulled|4|13.00|25|0|7|330||
gyro|Gyro Meat, Sliced|4|15.00|16|8|22|850|W|
salami|Genoa Salami|4|20.00|22|1.5|32|1700||
capicola|Capicola|4|22.00|22|1.5|12|1500||
pepperoni|Pepperoni|4|15.00|21|2|44|1580||
tuna|Canned Tuna, Drained|4|13.00|25|0|1|330|F|
meatball|Beef-Pork Meatballs (precooked)|4|10.00|14|9|22|620|W,M,E|
bacon_bits|Cooked Bacon Crumbles|4|26.00|35|2|40|1900||
plant_patty|Plant-Based Burger Patty|4|18.00|17|8|13|330|S|
black_bean_patty|Black Bean Veggie Patty|4|12.00|11|22|6|480|W,S|
tofu|Firm Tofu|4|5.50|14|3|8|12|S|
bun_sesame|Sesame Hamburger Bun|22|5.00|9|50|4.5|480|W,Z|
bun_plain|Plain Hamburger Bun|22|4.60|9|50|4|480|W|
bun_potato|Potato Roll|22|6.50|9|49|5|440|W,M|
bun_brioche|Brioche Bun|22|8.00|9|50|10|420|W,M,E|
bun_slider|Slider Bun|22|6.00|9|50|5|470|W,M|
bun_hotdog|Hot Dog Bun|22|4.60|9|50|4|470|W|
bun_poppy|Poppy Seed Hot Dog Bun|22|6.50|9.5|50|4.5|470|W|
bun_pretzel|Pretzel Bun|22|8.00|10|53|5|620|W|
bun_onion|Onion Roll|22|6.50|9|51|4|500|W|
bun_ciabatta|Ciabatta Roll|22|6.50|9|50|3.5|550|W|
bun_star|Seeded Star-Cut Roll|22|6.50|9|50|5|480|W,Z|
sourdough|Sourdough Bread|22|6.00|10|50|2|560|W|
texas_toast|Thick-Cut White Bread|22|3.50|9|49|3.5|490|W|
rye|Marble Rye Bread|22|6.00|8.5|48|3.3|600|W|
sub_roll|Italian Sub Roll|22|5.00|9|51|3|530|W|
sub_roll_wheat|Honey Wheat Sub Roll|22|5.50|10|48|3|480|W|
english_muffin|English Muffin|22|6.00|9|46|1.8|430|W|
croissant|Butter Croissant|22|13.00|8|46|21|400|W,M,E|
bagel|Plain Bagel|22|6.00|10.5|53|1.6|480|W|
flatbread|Soft Flatbread|22|7.00|9|50|7|560|W|
pita|Pita Bread|22|6.00|9|55|1.2|530|W|
tort_corn|Corn Tortilla|22|3.50|5.7|45|2.9|45||
tort_flour|Flour Tortilla|22|5.00|8|50|8|650|W|
tort_wheat|Whole-Wheat Tortilla|22|6.00|9|45|7|600|W|
taco_shell|Crisp Corn Taco Shell|22|9.00|7|62|22|300||
tostada_shell|Crisp Corn Tostada|22|8.00|7|62|22|300||
tortilla_chips|Tortilla Chips|22|7.00|7|66|23|330||
nacho_dust|Nacho Cheese Seasoning|22|25.00|12|45|20|3400|M|
corn_chips|Corn Chips|22|9.00|6.5|57|35|560||
dough_pizza|Pizza Dough|4|2.60|8|48|3|480|W|
dough_pretzel|Pretzel Dough|18|2.40|9|54|3|480|W|
dough_biscuit|Buttermilk Biscuit Dough|4|3.60|6.5|43|14|680|W,M|
dough_donut|Yeast Doughnut Dough|22|3.20|7.5|48|9|320|W,M,E|
batter_cake_donut|Cake Doughnut Batter|18|3.20|5.5|50|11|400|W,M,E|
dough_cinnamon|Cinnamon Roll Dough|22|3.50|7.5|49|9|350|W,M,E|
dough_cookie|Chocolate Chip Cookie Dough|4|6.50|4.5|60|21|330|W,M,E,S|
dough_sugar_cookie|Sugar Cookie Dough|4|5.50|4.5|60|20|300|W,M,E|
dough_brownie|Brownie Batter|18|6.00|4.5|55|19|230|W,M,E|
pie_crust|Pie Pastry|4|5.00|6|47|29|450|W,M|
batter_pancake|Buttermilk Pancake Batter|8|2.60|6.4|35|5|440|W,M,E|
batter_corndog|Sweet Corn Dog Batter|8|2.40|5|38|4|480|W,M,E|
batter_tempura|Seltzer Tempura Batter|4|2.00|4|40|0.8|420|W|
batter_beer|Fish-and-Chips Batter|4|2.00|5|38|1|450|W|
batter_churro|Choux Churro Dough|18|3.00|5|35|11|260|W,M,E|
dredge|Seasoned Flour Dredge|20|3.00|10|74|1.5|2100|W|
dredge_spicy|Cayenne-Pepper Flour Dredge|20|3.60|10|72|2|2300|W|
dredge_corn|Cornstarch-Flour Dredge|20|2.80|5|82|1|1500|W|
panko|Panko Breadcrumbs|20|5.50|11|75|4|480|W|
cornmeal|Seasoned Cornmeal Breading|20|3.00|8|76|3|1500|W|
buttermilk|Cultured Buttermilk|4|2.20|3.3|4.8|1|105|M|
pickle_brine|Dill Pickle Brine|4|1.50|0|1|0|1100||
flour_ap|All-Purpose Flour|20|1.40|10|76|1|2|W|
cornstarch|Cornstarch|20|3.00|0.3|91|0.1|9||
american|American Cheese|4|11.00|17|6|28|1450|M,S|
american_white|White American Cheese|4|12.00|17|6|28|1400|M,S|
cheddar|Sharp Cheddar|4|11.50|23|3|33|650|M|
cheddar_sauce|Smooth Cheddar Cheese Sauce|60|7.50|8|8|15|850|M|
queso_white|White Queso|60|8.50|10|5|18|800|M|
nacho_cheese|Jalapeno Nacho Cheese Sauce|60|6.50|6|8|14|900|M|
pepperjack|Pepper Jack|4|12.00|22|2|30|650|M|
swiss|Swiss Cheese|4|14.00|27|1.5|31|190|M|
provolone|Provolone|4|13.00|25.6|2|26.6|880|M|
mozzarella|Low-Moisture Mozzarella|4|10.50|24|3|22|620|M|
jack|Monterey Jack|4|11.50|24.5|0.7|30|600|M|
mex_blend|Shredded Mexican Cheese Blend|4|11.00|23|3|31|650|M|
cotija|Cotija|4|17.00|20|4|30|1400|M|
parmesan|Parmesan, Grated|4|22.00|36|4|28|1500|M|
blue|Blue Cheese Crumbles|4|18.00|21|2.3|29|1150|M|
cream_cheese|Cream Cheese|4|8.00|6|5.5|34|320|M|
cheese_curd|Cheddar Cheese Curds|4|15.00|23|2|32|620|M|
string_cheese|Mozzarella Sticks, Unbreaded|4|11.00|24|3|21|700|M|
butter|Unsalted Butter|4|10.50|0.9|0.1|81|11|M|
sour_cream|Sour Cream|4|5.00|2.4|4.6|19|55|M|
milk|Whole Milk|4|1.20|3.2|4.8|3.3|43|M|
milk_oat|Oat Milk|4|2.60|1|6.5|2|45||
cream|Heavy Cream|4|6.50|2.8|2.8|36|27|M|
cond_milk|Sweetened Condensed Milk|20|6.00|7.9|54|8.7|127|M|
ice_cream|Vanilla Ice Cream|-18|4.50|3.5|24|11|80|M,E|
ice_cream_choc|Chocolate Ice Cream|-18|4.80|3.8|28|11|76|M,E|
softserve_mix|Vanilla Soft-Serve Mix|3|3.60|4|22|10|80|M|
custard_mix|Frozen Custard Mix|3|4.60|4.5|21|12|80|M,E|
frozen_yogurt|Vanilla Frozen Yogurt|-18|5.00|3.5|24|4|70|M|
yogurt|Greek Yogurt|4|5.50|9|4|4|36|M|
whipped|Whipped Cream|4|8.00|2.5|12|24|20|M|
lettuce|Shredded Iceberg|4|3.50|0.9|3|0.1|10||
leaf|Green Leaf Lettuce|4|5.00|1.4|2.9|0.2|28||
romaine|Romaine|4|5.00|1.2|3.3|0.3|8||
greens|Spring Mix Greens|4|9.00|2|3.5|0.3|30||
spinach|Baby Spinach|4|9.00|2.9|3.6|0.4|79||
kale|Lacinato Kale|4|7.00|3|4.4|1.5|53||
cabbage|Shredded Green Cabbage|4|2.00|1.3|5.8|0.1|18||
tomato|Tomato, Sliced|12|4.50|0.9|3.9|0.2|5||
pico|Pico de Gallo|4|6.00|1|5|0.2|300||
onion|White Onion|12|2.00|1.1|9.3|0.1|4||
onion_red|Red Onion|12|2.60|1.1|9.3|0.1|4||
onion_grill|Griddled Onions|60|3.50|1.2|11|5|80||
onion_crisp|Crispy Fried Onions|20|13.00|6|40|45|600|W|
onion_sweet|Sweet Onion Rings, Cut|12|2.50|0.8|7.6|0.1|8||
scallion|Scallions|4|7.00|1.8|7.3|0.2|16||
pickle|Dill Pickle Chips|4|4.50|0.5|2.4|0.3|870||
pickle_spear|Dill Pickle Spear|4|4.50|0.5|2.4|0.3|870||
relish|Sweet Relish|4|5.00|0.4|35|0.5|810||
relish_neon|Neon-Green Sweet Relish|4|6.50|0.4|35|0.5|800||
sport_pepper|Sport Peppers|4|10.00|1|4|0.3|1700||
jalapeno|Fresh Jalapeno|4|5.50|0.9|6.5|0.4|3||
jalapeno_pickled|Pickled Jalapenos|4|6.00|0.9|4.7|0.6|1650||
banana_pepper|Banana Pepper Rings|4|6.00|1|4|0.3|1500||
giardiniera|Hot Giardiniera|4|10.00|1|4|14|1300||
green_chile|Roasted Green Chiles|4|8.00|0.8|5|0.3|350||
fajita_veg|Fajita Peppers and Onions|4|5.00|1|7|3|180||
bell_pepper|Bell Pepper|4|5.00|0.9|5|0.2|4||
mushroom|Mushrooms, Sliced|4|8.00|3.1|3.3|0.3|5||
avocado|Avocado|12|9.00|2|8.5|14.7|7||
guac|Guacamole|4|13.00|2|8.5|14|350||
cilantro|Cilantro|4|14.00|2.1|3.7|0.5|46||
zucchini|Zucchini|4|4.00|1.2|3.1|0.3|8||
cauliflower|Cauliflower|4|5.00|1.9|5|0.3|30||
cucumber|Cucumber|4|3.50|0.7|3.6|0.1|2||
carrot|Carrot|4|2.20|0.9|9.6|0.2|69||
celery|Celery|4|3.00|0.7|3|0.2|80||
corn|Sweet Corn Kernels|4|3.50|3.3|19|1.4|15||
corn_cob|Corn on the Cob|4|3.00|3.3|19|1.4|15||
green_beans|Green Beans|4|4.50|1.8|7|0.2|6||
broccoli|Broccoli|4|5.00|2.8|6.6|0.4|33||
okra|Okra|4|7.00|1.9|7.5|0.2|7||
olives|Black Olives|4|8.50|0.8|6|11|735||
apple|Apple|4|3.50|0.3|14|0.2|1||
pineapple|Pineapple|4|4.00|0.5|13|0.1|1||
banana|Banana|20|1.60|1.1|23|0.3|1||
strawberry|Strawberries|4|7.50|0.7|7.7|0.3|1||
mango|Mango|4|6.00|0.8|15|0.4|1||
peach|Peaches|4|5.00|0.9|10|0.3|0||
blueberry|Blueberries|4|10.00|0.7|14|0.3|1||
orange_juice|Orange Juice|4|2.20|0.7|10.4|0.2|1||
lemon_juice|Fresh Lemon Juice|4|6.00|0.4|6.9|0.2|1||
lime_juice|Fresh Lime Juice|4|7.00|0.4|8.4|0.1|2||
potato|Russet Potato|10|1.80|2.1|18|0.1|6||
sweet_potato|Sweet Potato|10|3.00|1.6|20|0.1|55||
potato_mash|Buttered Mashed Potatoes|65|3.00|2|16|5|300|M|
potato_shred|Shredded Hash Brown Potato|2|3.20|2|19|0.3|20||
tots|Potato Tots, Unfried|-18|4.00|2|24|7|420||
rice|Long-Grain White Rice, Dry|20|2.40|7|80|0.7|5||
rice_brown|Brown Rice, Dry|20|3.20|7.5|76|2.8|7||
pinto|Pinto Beans, Cooked|60|2.20|9|26|0.7|240||
black_bean|Black Beans, Cooked|60|2.20|8.9|24|0.5|240||
refried|Refried Beans|60|3.00|5.5|15|3|400||
kidney|Kidney Beans, Cooked|60|2.20|8.7|23|0.5|240||
baked_beans|Molasses Baked Beans|60|3.00|5|21|1|420||
macaroni|Elbow Macaroni, Dry|20|2.60|13|75|1.5|6|W|
spaghetti|Spaghetti, Dry|20|2.60|13|75|1.5|6|W|
noodles_lomein|Lo Mein Noodles, Fresh|4|5.00|9|55|3|300|W,E|
oats|Rolled Oats|20|3.00|13|68|6.5|6||
granola|Granola|20|10.00|9|64|16|200|N|
crouton|Garlic Croutons|20|11.00|11|66|15|900|W,M|
peanuts|Roasted Peanuts|20|7.50|26|16|50|350|P|
peanut_butter|Creamy Peanut Butter|20|7.00|22|22|50|430|P|
almonds|Sliced Almonds|20|16.00|21|22|50|1|N|
walnuts|Candied Walnuts|20|22.00|9|45|42|120|N|
pecans|Chopped Pecans|20|24.00|9|14|72|1|N|
sesame|Sesame Seeds|20|13.00|18|23|50|11|Z|
mayo|Mayonnaise|4|6.50|1|1|75|600|E|
ketchup|Tomato Ketchup|20|4.00|1|27|0.1|900||
mustard|Yellow Mustard|20|3.50|4|6|4|1100||
mustard_dijon|Dijon Mustard|20|7.50|6|5|9|2200||
mustard_honey|Honey Mustard Dressing|4|7.50|1|25|32|600|E|
bbq|Hickory Barbecue Sauce|20|5.00|0.8|40|0.6|1000||
bbq_sc|Carolina Vinegar Barbecue Sauce|20|5.00|0.5|18|0.5|1100||
sauce_burger|Pink Burger Spread|4|7.00|0.8|14|42|720|E|
sauce_ranch|Buttermilk Ranch|4|6.50|1.2|6|45|850|M,E|
sauce_caesar|Caesar Dressing|4|9.00|2|3|55|1050|M,E,F|
sauce_tartar|Tartar Sauce|4|7.00|0.8|11|44|700|E|
sauce_horsey|Creamy Horseradish Sauce|4|8.00|1|12|42|700|E|
sauce_chipotle|Chipotle Mayo|4|8.00|1|5|60|750|E|
sauce_creamyjal|Creamy Jalapeno Sauce|4|7.50|1.2|6|48|850|M,E|
sauce_garlic_white|Garlic White Sauce|4|6.50|1.5|6|45|600|M,E|
sauce_tzatziki|Tzatziki|4|8.00|4|5|6|350|M|
sauce_hot|Cayenne Pepper Sauce|20|6.00|0.5|1|0.4|2600||
sauce_buffalo|Cayenne-Butter Wing Sauce|60|8.00|0.5|1.5|28|1900|M|
sauce_gochujang|Sweet Korean Chili Glaze|20|9.00|3|42|3|1900|W,S,Z|
sauce_teriyaki|Teriyaki Glaze|20|7.00|4|32|0.1|2300|W,S|
sauce_soy|Soy Sauce|20|6.00|8|5|0.6|5500|W,S|
sauce_oyster|Oyster-Style Sauce|20|7.50|1.4|22|0.3|2700|W,S|
sauce_orange|Orange-Chili Glaze|60|5.50|0.8|45|1|700|W,S|
sauce_sweetsour|Sweet and Sour Sauce|20|4.50|0.3|40|0.1|400||
sauce_mango_hab|Mango-Habanero Glaze|60|7.50|0.5|38|1|900||
sauce_garlic_parm|Garlic-Parmesan Butter|60|12.00|7|3|55|900|M|
sauce_lemon_pepper|Lemon-Pepper Butter|60|10.00|0.6|3|65|1900|M|
sauce_nashville|Nashville Cayenne Oil Paste|60|9.00|1.5|12|75|1700||
sauce_cane|Tangy Pepper Dipping Sauce|4|7.00|0.8|12|48|850|E,F|
sauce_enchilada|Red Enchilada Sauce|60|4.50|1|8|2.5|600|W|
salsa_red|Mild Red Taco Sauce|20|4.00|1|8|0.2|700||
salsa_verde|Tomatillo Salsa Verde|4|6.00|1|6|0.5|600||
salsa_corn|Roasted Corn Salsa|4|6.50|3|17|1.5|350||
chili|All-Meat Chili Sauce|65|6.50|9|8|8|520|W|
chili_bean|Beef and Bean Chili|65|5.50|7|9|4|400||
gravy|Peppered Brown Gravy|65|3.00|1.5|6|3|450|W,M|
gravy_sausage|Sausage Cream Gravy|65|4.50|5|8|9|520|W,M|
marinara|Marinara|20|4.00|1.4|8|1.5|450||
sauce_pizza|Crushed-Tomato Pizza Sauce|4|3.50|1.5|8|1|480||
sauce_alfredo|Alfredo Sauce|4|8.00|4|5|18|650|M|
vinaigrette|Red Wine Vinaigrette|4|7.00|0.1|5|38|800||
oil_vinegar|Oil, Red Wine Vinegar and Oregano|20|8.00|0|1|60|300||
hummus|Hummus|4|8.00|7|15|10|400|Z|
fryoil|High-Oleic Fry Oil (absorbed)|175|4.50|0|0|100|0||
tallow|Beef Tallow (absorbed)|180|11.50|0|0|100|0||
peanut_oil|Peanut Oil (absorbed)|175|7.00|0|0|100|0|P|
oil|Neutral Cooking Oil|20|3.50|0|0|100|0||
garlic|Fresh Garlic|15|9.00|6.4|33|0.5|17||
ginger|Fresh Ginger|15|8.00|1.8|18|0.8|13||
salt|Fine Sea Salt|20|1.50|0|0|0|38758||
seasoning|House Seasoned Salt|20|12.00|6|25|2|18000||
seasoning_taco|Taco Seasoning|20|14.00|8|50|6|7500||
seasoning_cajun|Cajun Seasoning|20|14.00|9|40|6|14000||
seasoning_ranch|Dry Ranch Seasoning|20|18.00|9|65|2|9000|M|
spice_chili|Chili Powder Blend|20|14.00|13|50|14|1600||
spice_herbs|Eleven-Herb Pepper Blend|20|22.00|10|55|6|9000||
msg|Monosodium Glutamate|20|14.00|0|0|0|12300||
sugar|Cane Sugar|20|1.80|0|100|0|1||
sugar_powdered|Powdered Sugar|20|2.60|0|99|0|2||
sugar_brown|Dark Brown Sugar|20|2.60|0|97|0|28||
sugar_cinnamon|Cinnamon Sugar|20|4.00|0.4|97|0.1|2||
honey|Honey|20|9.00|0.3|82|0|4||
syrup_maple|Maple-Flavored Syrup|20|5.00|0|69|0|60||
syrup_vanilla|Vanilla Syrup|20|5.00|0|68|0|10||
syrup_choc|Chocolate Syrup|20|5.50|2|63|1|72||
syrup_caramel|Caramel Sauce|20|7.50|1.5|65|6|250|M|
syrup_cherry|Cherry Syrup|20|5.00|0|66|0|10||
syrup_blue|Blue Coconut Syrup|20|5.00|0|66|0|10||
syrup_strawberry|Strawberry Syrup|20|5.00|0.2|65|0|20||
syrup_pumpkin|Pumpkin Spice Sauce|20|7.00|1|65|1|180|M|
syrup_whitechoc|White Chocolate Sauce|20|8.00|1.5|62|8|150|M|
syrup_cola|Cola Syrup|20|4.00|0|60|0|25||
syrup_rootbeer|Root Beer Syrup|20|4.50|0|60|0|40||
glaze_donut|Vanilla Doughnut Glaze|20|3.50|0.2|80|2|20|M|
frosting_choc|Chocolate Frosting|20|7.00|1.5|65|17|180|M,S|
frosting_cc|Cream Cheese Frosting|18|7.50|2|58|20|190|M|
frosting_van|Vanilla Buttercream|18|7.00|0.2|68|18|100|M|
sprinkles|Rainbow Sprinkles|20|12.00|0.5|85|10|10||
filling_apple|Cinnamon Apple Pie Filling|20|4.50|0.2|28|0.2|60||
filling_custard|Vanilla Pastry Cream|4|5.00|3|24|5|60|M,E|
filling_jelly|Raspberry Jelly|20|6.00|0.3|65|0|20||
cookies_oreo|Chocolate Sandwich Cookies, Crushed|20|8.00|4.8|70|19.5|385|W,S|
graham|Graham Crackers, Crushed|20|7.00|7|77|10|480|W|
candy_choc|Candy-Coated Chocolate Pieces|20|13.00|4.5|70|21|60|M,S,P|
candy_pb|Peanut Butter Cups, Chopped|20|14.00|10|55|31|350|M,S,P|
candy_toffee|Chocolate Toffee Pieces|20|15.00|3.5|62|31|280|M,S,N|
cocoa|Dutch Cocoa|20|18.00|20|54|14|21||
cheesecake|Cheesecake Bites|4|14.00|5.5|26|23|430|W,M,E|
espresso|Espresso Beans|20|20.00|0.3|5|0.1|2||
coffee|Medium-Roast Coffee Grounds|20|16.00|0.3|2|0.1|2||
tea|Black Tea|20|20.00|0|1|0|3||
matcha|Culinary Matcha|20|90.00|30|39|5|6||
cone|Wafer Cone|20|15.00|8|79|7|140|W|
sweetener_malt|Malted Milk Powder|20|14.00|11|76|8|500|W,M|
coconut|Toasted Coconut|20|10.00|3|48|35|260||
coleslaw|Creamy Coleslaw|4|5.00|1|13|10|270|E|
sauerkraut|Sauerkraut|4|4.50|0.9|4.3|0.1|660||
falafel|Falafel Mix, Hydrated|4|6.00|8|25|3|500|W|
broth_beef|Beef Broth|60|2.00|1.2|0.2|0.2|370||
broth_chicken|Chicken Broth|60|2.00|1|0.5|0.3|370||
tomato_crushed|Crushed Tomatoes|20|2.60|1.6|7.3|0.3|190||
tomato_paste|Tomato Paste|20|6.00|4.3|19|0.5|60||
vinegar|White Wine Vinegar|20|3.50|0|0.5|0|5||
horseradish|Prepared Horseradish|4|10.00|1.2|11|0.7|420||
worcestershire|Worcestershire Sauce|20|9.00|0|19|0|980|F|
baking_soda|Baking Soda Bath|20|2.00|0|0|0|27360||
water|Filtered Water|20|0.05|0|0|0|3||
seltzer|Seltzer Water|4|0.60|0|0|0|5||
ice|Ice|-5|0.10|0|0|0|1||
)TABLE";
}

} // namespace bdd::menu
