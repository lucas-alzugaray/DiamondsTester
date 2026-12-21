#pragma once
#include "../CommonLib/include/Game_statistics.h"

#define STATS stats(base_win, uint64_t) \

// Ejemplo de como usar stat container
using array_scatter = array<uint64_t, 4>;

#define STATS_CONTAINER  stats_container(scatter_dist, array_scatter) \

class DiamondsTester_stats :
    public Game_statistics
{
public:
    json stats_to_json(unsigned stake);
    
    void print_stats(unsigned apuesta);
    
   
#define stats(name, type) type name = 0;
    STATS
#undef stats


#define stats_container(name, type) type name = {};
        STATS_CONTAINER
#undef stats_container

    //Example of win dist: Win_and_RTP_distribution win_distr_fg = Win_and_RTP_distribution("Free Games");

};

