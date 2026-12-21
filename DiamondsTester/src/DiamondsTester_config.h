#pragma once
#include "../CommonLib/include/Slot_config.h"

#define CONFIGS \
    config(w_reel_sets_main, Weighted_values) \

class DiamondsTester_config :
    public Slot_config

{
public:
    void init(Game_info info);

    #define config(name, type) type name;
        CONFIGS
    #undef config
};

