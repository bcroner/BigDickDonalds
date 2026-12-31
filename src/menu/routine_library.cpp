#include "menu_data.hpp"

namespace bdd::menu {

// routine|tool,action,seconds,temp_c,newtons,rpm_or_bar[,cook];...
//
// "cook" marks steps that can bring raw meat, fish or egg to a safe temperature. The builder
// inserts a core-temperature probe after the last one whenever an item has a raw ingredient,
// and refuses to build an item that has raw ingredients but no cook step.
// Tool names map onto the existing six SophiesBakeries subsystems (see power_scheduler.cpp).
// "routine@N" in a menu overrides the length of that routine's longest step.
const char* routine_table() {
    return R"TABLE(
smash|griddle_zone_1,preheat,120,232,0,0;spatula_press,smash_patty,8,232,140,0;griddle_zone_1,sear_crust,75,232,0,0,cook;spatula_blade,flip_and_finish,60,232,5,0,cook
flat_patty|griddle_zone_1,preheat,120,205,0,0;griddle_zone_1,sear_first_side,150,205,0,0,cook;spatula_blade,flip_and_finish,120,205,5,0,cook
char_patty|griddle_char_grate,preheat,180,290,0,0;griddle_char_grate,flame_sear_first_side,150,290,0,0,cook;spatula_blade,flip_on_grate,4,290,5,0;griddle_char_grate,flame_sear_second_side,150,290,0,0,cook
steam_slider|griddle_zone_1,layer_onions_and_patties,20,150,3,0;griddle_zone_1,steam_on_onions,270,150,0,0,cook
sear_steak|griddle_zone_1,preheat,120,232,0,0;griddle_zone_1,sear_steak,360,232,0,0,cook;gripper_arm,rest_and_slice,180,58,6,0
shave_steak|griddle_zone_1,sear_and_chop_shaved_steak,240,220,10,0,cook
sear_sausage|griddle_zone_2,sear_sausage_patty,240,190,12,0,cook
bacon|griddle_zone_2,render_bacon,360,180,8,0,cook
brown|griddle_zone_2,brown_and_crumble,360,180,10,0,cook
simmer|griddle_zone_2,simmer_covered_pot,900,95,0,0,cook
warm|griddle_zone_2,rewarm_filling,240,95,0,0
grill_chicken|griddle_char_grate,sear_chicken,600,205,0,0,cook;gripper_arm,rest_and_slice,120,72,6,0
grill_fish|griddle_zone_2,sear_fillet,420,190,0,0,cook
grill_shrimp|griddle_zone_2,sear_shrimp,180,205,0,0,cook
griddle_veg|griddle_zone_2,sear_vegetables,240,205,0,0
griddle_patty_frozen|griddle_zone_1,sear_plant_patty,360,190,0,0,cook
toast|toaster_platen,toast_bun,35,205,4,0
steam_bun|steam_deck_oven,steam_bun,45,100,0,0
melt|steam_deck_oven,melt_cheese,75,230,0,0
press|toaster_platen,press_and_sear_sandwich,180,190,40,0
egg_ring|egg_ring_zone,steam_poach_egg,180,148,1.5,0,cook
egg_fold|griddle_zone_2,fold_scrambled_egg,120,150,2,0,cook
pancake|batter_dispenser,deposit_batter,8,178,2,0;griddle_zone_2,bake_first_side,95,178,0,0,cook;spatula_blade,flip,60,178,2.5,0,cook
hash|griddle_zone_2,sear_hash_browns,480,190,8,0
steam_dog|steam_deck_oven,steam_frank,420,100,0,0
grill_dog|griddle_zone_2,sear_frank_rolling,360,177,0,0
split_dog|griddle_zone_2,sear_split_frank,240,190,10,0
batter_dog|gripper_arm,skewer_and_dip_batter,12,8,2,0;fry_basket_2,crisp_fry_battered_frank,270,175,0,0
fries|fry_basket_1,blanch_potato,300,150,0,0;fry_basket_1,crisp_finish,150,190,0,0;seasoning_tumbler,season_toss,6,85,8,35
fries_frozen|fry_basket_1,crisp_fry_from_frozen,210,182,0,0;seasoning_tumbler,season_toss,6,85,8,35
chips|fry_basket_1,crisp_fry_thin_slices,240,170,0,0;seasoning_tumbler,season_toss,6,60,8,35
rings|seasoning_tumbler,flour_batter_and_crumb,25,8,4,20;fry_basket_1,crisp_fry_rings,150,185,0,0
fry_side|seasoning_tumbler,flour_batter_and_crumb,25,8,4,20;fry_basket_1,crisp_fry_breaded_side,150,182,0,0
fry_shell|fry_basket_1,crisp_fry_tortilla,75,185,0,0
fry_filled|fry_basket_1,crisp_fry_filled_tortilla,240,180,0,0,cook
fry_pastry|fry_basket_1,crisp_fry_pastry,150,182,0,0,cook
fry_donut|steam_deck_oven,steam_proof,900,38,0,0;fry_basket_1,crisp_fry_doughnut,120,188,0,0,cook
fry_cake_donut|batter_dispenser,drop_batter_rings,6,18,2,0;fry_basket_1,crisp_fry_doughnut,150,188,0,0,cook
bread|seasoning_tumbler,dredge_dip_dredge,30,4,4,20
fry_fillet|fry_basket_2,crisp_fry_fillet,390,175,0,0,cook
fry_tenders|fry_basket_2,crisp_fry_tenders,330,175,0,0,cook
fry_nuggets|fry_basket_2,crisp_fry_bites,270,177,0,0,cook
fry_fish|fry_basket_2,crisp_fry_battered_fish,300,180,0,0,cook
fry_shrimp|fry_basket_2,crisp_fry_shrimp,150,180,0,0,cook
fry_wings|fry_basket_2,par_fry_wings,540,163,0,0,cook;fry_basket_2,crisp_finish_wings,180,190,0,0,cook
fry_bonein|fry_basket_2,crisp_fry_bone_in,900,163,0,0,cook
pressure_fry|pressure_fryer,pressure_fry_bone_in,840,160,0,0,cook
pressure_fillet|pressure_fryer,pressure_fry_fillet,300,163,0,0,cook
tumble|seasoning_tumbler,vacuum_tumble_marinade,600,4,10,12
toss|seasoning_tumbler,toss_in_sauce,15,75,6,30
rub|seasoning_tumbler,coat_dry_rub,12,70,6,30
dip_oil|sauce_gun,brush_hot_chile_oil,8,90,2,0
roast_chicken|steam_deck_oven,bake_roast_chicken,2700,190,0,0,cook
bake_potato|steam_deck_oven,bake_potatoes,3300,204,0,0
bake_biscuit|dough_sheeter_roller,fold_and_cut_dough,30,6,30,40;steam_deck_oven,bake_biscuits,900,218,0,0
bake_pizza|dough_sheeter_roller,sheet_dough,20,18,45,50;sauce_gun,spread_sauce_and_top,30,10,4,0;steam_deck_oven,bake_pizza,540,274,0,0,cook
bake_pan_pizza|gripper_arm,press_dough_in_oiled_pan,25,22,15,0;sauce_gun,spread_sauce_and_top,30,10,4,0;steam_deck_oven,bake_pan_pizza,900,245,0,0,cook
bake_bread|steam_deck_oven,bake_bread,840,204,0,0
bake_pretzel|gripper_arm,twist_and_dip_alkaline_bath,20,90,3,0;steam_deck_oven,bake_pretzel,600,232,0,0
bake_cookie|die_former,portion_dough,8,6,12,0;steam_deck_oven,bake_cookies,690,177,0,0,cook
bake_pan|steam_deck_oven,bake_pan,1800,177,0,0,cook
bake_rolls|dough_sheeter_roller,sheet_fill_and_roll,40,22,30,40;steam_deck_oven,steam_proof,1800,38,0,0;steam_deck_oven,bake_rolls,1200,177,0,0,cook
bake_pie|dough_sheeter_roller,sheet_and_crimp_pastry,30,6,30,40;steam_deck_oven,bake_pie,1500,200,0,0
bake_casserole|steam_deck_oven,bake_until_bubbling,1200,190,0,0,cook
oven_toast|steam_deck_oven,bake_toast_sandwich,150,245,0,0
wok|griddle_zone_1,sear_wok_toss,300,230,6,0,cook
boil|griddle_zone_2,boil_in_pot,540,100,0,0
steam_rice|steam_deck_oven,steam_rice,1500,100,0,0
steam_veg|steam_deck_oven,steam_vegetables,300,100,0,0
mash|bowl_chopper,mash_and_whip,30,70,15,300
warm_tortilla|griddle_zone_2,warm_tortilla,25,205,3,0
chop|bowl_chopper,chop_and_mix,20,4,20,900
whisk|immersion_blender,blend_sauce,25,6,10,4000
emulsify|immersion_blender,emulsify,35,6,15,8500
knead|bowl_chopper,knead_dough,360,25,28,160
chill|blast_chiller,chill_through,900,4,0,0
freeze|blast_chiller,flash_freeze,1200,-18,0,0
shake|spindle_mixer,spin_shake,40,-4,12,900
softserve|scraped_surface_freezer,churn_and_inject_air,480,-6.5,25,180;auger_extruder,dispense_swirl,8,-6,12,60
fold_in|spindle_mixer,fold_in_mixins,20,-5.5,18,420
slush|scraped_surface_freezer,churn_slush,600,-3,20,120;auger_extruder,dispense_swirl,8,-3,10,60
blend_ice|immersion_blender,blend_with_ice,45,-1,15,9000
fountain|sauce_gun,dose_syrup_and_seltzer,8,4,2,0
brew|conical_burr_grinder,grind_coffee,8,22,10,400;pid_grouphead,brew_coffee,210,94,0,1.5
espresso|conical_burr_grinder,grind_260_micron,6.5,24,15,450;auto_tamper,tamp_level,2,24,147,0;pid_grouphead,extract_double,27,93.2,0,9
steam_milk|steam_wand,stretch_and_texture_milk,24,63,0,1.4
cold_brew|conical_burr_grinder,grind_coarse,10,22,10,300;gripper_arm,strain_cold_concentrate,60,6,4,0
steep|steam_wand,heat_water_and_steep,270,95,0,1.4
sauce|sauce_gun,dose_sauce,3,8,10,0
dip_glaze|sauce_gun,glaze_or_frost,12,40,4,0
fill|sauce_gun,inject_filling,6,6,10,0
stack|gripper_arm,assemble_hot,14,65,3,0
cold|gripper_arm,assemble_cold,14,6,3,0
wrap|gripper_arm,fill_and_roll,14,65,4,0
plate|gripper_arm,portion_and_plate,8,65,3,0
)TABLE";
}

} // namespace bdd::menu
