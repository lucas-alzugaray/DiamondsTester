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

};

