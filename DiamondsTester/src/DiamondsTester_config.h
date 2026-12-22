#pragma once
#include "../CommonLib/include/Slot_config.h"

#define CONFIGS \
    config(play_mode, Weighted_values) \
    config(play_mode_costs, Weighted_values) \
    config(w_reel_sets_main, Weighted_values) \
    config(w_reel_sets_fs, Weighted_values) \
    config(w_reel_sets_wilds_1, Weighted_values) \
    config(w_reel_sets_wilds_2, Weighted_values) \
    config(w_reel_sets_wilds_3, Weighted_values) \
    config(add_pot_symbol, Weighted_values) \
    config(add_pot_symbol_fs, Weighted_values) \
    config(trigger_pot_0, Weighted_values) \
    config(trigger_pot_1, Weighted_values) \
    config(trigger_pot_2, Weighted_values) \
    config(trigger_pot_fs_0, Weighted_values) \
    config(trigger_pot_fs_1, Weighted_values) \
    config(trigger_pot_fs_2, Weighted_values) \
    config(pot_phases_rg_base_0, Weighted_values) \
    config(pot_phases_rg_base_1, Weighted_values) \
    config(pot_phases_rg_base_2, Weighted_values) \
    config(pot_phases_rg_fs_0, Weighted_values) \
    config(pot_phases_rg_fs_1, Weighted_values) \
    config(pot_phases_rg_fs_2, Weighted_values) \
    config(pot_phases_sb_base_0, Weighted_values) \
    config(pot_phases_sb_base_1, Weighted_values) \
    config(pot_phases_sb_base_2, Weighted_values) \
    config(pot_phases_sb_fs_0, Weighted_values) \
    config(pot_phases_sb_fs_1, Weighted_values) \
    config(pot_phases_sb_fs_2, Weighted_values) \
    config(pot_phases_bb1_fs_0, Weighted_values) \
    config(pot_phases_bb1_fs_1, Weighted_values) \
    config(pot_phases_bb1_fs_2, Weighted_values) \
    config(fs_number, Weighted_values) \
    config(fs_scenario, Weighted_values) \
    config(force_pot_fs, Weighted_values) \
    config(max_activations_by_scenario_1, Weighted_values) \
    config(max_activations_by_scenario_2, Weighted_values) \
    config(max_activations_by_scenario_3, Weighted_values) \
    config(wilds_number_1, Weighted_values) \
    config(wilds_number_2, Weighted_values) \
    config(wilds_number_3, Weighted_values) \
    config(wilds_reel_1, Weighted_values) \
    config(wilds_reel_2, Weighted_values) \
    config(wilds_reel_3, Weighted_values) \
    config(wild_multipliers_1, Weighted_values) \
    config(wild_multipliers_2, Weighted_values) \
    config(wild_multipliers_3, Weighted_values) \
    config(forced_wilds_distr_1, Weighted_values) \
    config(forced_wilds_distr_2, Weighted_values) \
    config(forced_wilds_distr_3, Weighted_values) \
    config(force_multiplier_1, Weighted_values) \
    config(force_multiplier_2, Weighted_values) \
    config(force_multiplier_3, Weighted_values) \
    config(initial_bells_number, Weighted_values) \
    config(n_bell_spins, Weighted_values) \
    config(add_bell_symbol_adjacent_1, Weighted_values) \
    config(add_bell_symbol_adjacent_2, Weighted_values) \
    config(add_bell_symbol_adjacent_3, Weighted_values) \
    config(add_bell_symbol_not_adjacent_1, Weighted_values) \
    config(add_bell_symbol_not_adjacent_2, Weighted_values) \
    config(add_bell_symbol_not_adjacent_3, Weighted_values) \
    config(bell_prize_1_1, Weighted_values) \
    config(bell_prize_1_2, Weighted_values) \
    config(bell_prize_1_3, Weighted_values) \
    config(bell_prize_2_1, Weighted_values) \
    config(bell_prize_2_2, Weighted_values) \
    config(bell_prize_2_3, Weighted_values) \
    config(bell_prize_3_1, Weighted_values) \
    config(bell_prize_3_2, Weighted_values) \
    config(bell_prize_3_3, Weighted_values) \
    config(bell_prize_4_1, Weighted_values) \
    config(bell_prize_4_2, Weighted_values) \
    config(bell_prize_4_3, Weighted_values) \
    config(bell_prize_6_1, Weighted_values) \
    config(bell_prize_6_2, Weighted_values) \
    config(bell_prize_6_3, Weighted_values) \
    config(bell_prize_8_1, Weighted_values) \
    config(bell_prize_8_2, Weighted_values) \
    config(bell_prize_8_3, Weighted_values) \
    config(bell_prize_9_1, Weighted_values) \
    config(bell_prize_9_2, Weighted_values) \
    config(bell_prize_9_3, Weighted_values) \
    config(bell_prize_10_1, Weighted_values) \
    config(bell_prize_10_2, Weighted_values) \
    config(bell_prize_10_3, Weighted_values) \
    config(bell_prize_12_1, Weighted_values) \
    config(bell_prize_12_2, Weighted_values) \
    config(bell_prize_12_3, Weighted_values) \
    config(bell_prize_15_1, Weighted_values) \
    config(bell_prize_15_2, Weighted_values) \
    config(bell_prize_15_3, Weighted_values)

class DiamondsTester_config :
    public Slot_config

{
public:
    void init(Game_info info);

    #define config(name, type) type name;
        CONFIGS
    #undef config
};

