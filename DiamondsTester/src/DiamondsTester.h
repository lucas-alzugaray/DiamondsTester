#pragma once
#include "../CommonLib/include/Slot.h"
#include "../CommonLib/include/rnd_log.h"
#include "DiamondsTester_config.h"
#include "DiamondsTester_stats.h"
#include <iostream>
#include <string>
#include <regex>

class DiamondsTester :
    public Slot
{
public:
    void generate_json(Game_info info);
    DiamondsTester_config config;
    DiamondsTester_stats stats;

    void init(Game_info info);

    void play(unsigned long long plays);

    
#ifdef LOG_PLAYS
    //Random logs
    rnd_log randomLogs;
#endif


private:
#ifdef LOG_PROTO

	vector<json> whole_proto_play;// un play es un vector que tiene el base y los fgs ;
    void log_proto_play(string expected_command, bool condition = true);
    bool got_previous_play;
    string command;
    json log_paytable();
    json log_lines();
    json log_symbols();

#endif // LOG_PROTO
    unsigned bet_for_cap;
    unsigned plays_to_print;

	const map<string, string> spinTypes = {
		{"basegame", "Base Game"},
		{"freespins", "Free Spins"}
	};
    enum Symbols {
        WI = 0,
        H1 = 1,
        M1 = 2,
        M2 = 3,
        M3 = 4,
        L1 = 5,
        L2 = 6,
        L3 = 7,
        L4 = 8,
        FS = 9,
        B = 10,
        WP = 11,
        FSP = 12,
        BP = 13
    };
    enum Pot {
        POT_NONE = -1,
        POT_WILD = WP,
        POT_FREE_SPINS = FSP,
        POT_BELL = BP
    };
    struct WildPotTables
    {
        Weighted_values* reelSets;
        Weighted_values* wildsNumber;
        Weighted_values* forcedWilds;
        Weighted_values* wildsReel;
        Weighted_values* wildMultipliers;
        Weighted_values* forceMultiplier;
    };
    struct ColossalBell {
        int col;
        int row;
        int width;
        int height;
    };
    struct BellPotTables
    {
        Weighted_values* adjacent;
        Weighted_values* notAdjacent;

        Weighted_values* prize4;
        Weighted_values* prize6;
        Weighted_values* prize8;
        Weighted_values* prize9;
        Weighted_values* prize10;
        Weighted_values* prize12;
        Weighted_values* prize15;
    };

    Pot addPotSymbol();
    bool drawPotTrigger(Pot pot);

    unsigned playWildPot(unsigned scenario);
    WildPotTables getWildPotTables(unsigned scenario);

    unsigned playBellPot(unsigned scenario);
    void colossalBell(std::vector<ColossalBell>& blocks);
    BellPotTables getBellPotTables(unsigned scenario);

    unsigned playFreeSpins();
    Pot addPotSymbolFS(bool guaranteed);
    bool drawPotTriggerFS(Pot pot);
};

