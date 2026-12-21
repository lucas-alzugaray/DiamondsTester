#include "DiamondsTester.h"
#include <filesystem>

void DiamondsTester::generate_json(Game_info info)
{
	json j;

	//Config
	j["config"] = config.json_config;

	//Info
	info.json_info["seed"] = rng_seed;
	j["info"] = info.json_info;

	//Stats
	j["stats"] = stats.stats_to_json(stake);

	//Save JSON
	time_t finish_time = time(NULL);

	string rtp = to_string(stats.total_payout * 1.0 / stats.plays / info.bet);

	//If folder "results" does not exist then create it.
	if (!std::filesystem::exists(info.folder_results))
		std::filesystem::create_directory(info.folder_results);

	std::ofstream o(info.folder_results + "/_rtp_" + rtp + "__" + to_string(finish_time) +
		"__" + info.game_name + "_v" + info.version + ".json");
	o << std::setw(2) << j << std::endl;
}

void DiamondsTester::init(Game_info info)
{	
	config.init(info);
	Slot::init(info.n_reels, info.number_of_trackers, info.number_of_rows, info.bet, (unsigned)config.symbols_list.size());
	
	if(info.type == "Paylines")
		Slot::generate_all_symbols_combinations(config, 0);

	//Load reel sizes...
	for (int i = 0; i < (int)info.reel_heights.size(); i++)
	{
		reels_heights[i] = info.reel_heights[i];
	}

	//Sessions info
	stats.starting_balance = info.starting_balance;
	stats.current_balance = info.starting_balance;

	bet_for_cap = info.bet_for_cap;
	plays_to_print = info.plays_to_print;

#ifdef LOG_PLAYS
	randomLogs.init(info);
#endif // LOG_PLAYS

}

void DiamondsTester::play(unsigned long long plays)
{
	unsigned using_reel_set;

	//Base game
	unsigned long long base_win;
	unsigned long long new_win;

	//Total win for each play.
	unsigned total_win;

#ifdef LOG_PROTO
	json output;
	output["status"] = "ready";
	output["bet"] = bet_for_cap;
	output["spinTypes"] = spinTypes;
	output["paytable"] = log_paytable();
	output["lines"] = log_lines();
	output["symbols"] = log_symbols();
	cout << output.dump() << "\n";
	got_previous_play = true;
	output.clear();


	std::regex pattern(R"(oak-(\d+)-(\d+))");
	std::smatch matches;
#endif
	for (unsigned long long iter = 0; iter < plays; iter++)
	{
		//Start play iteration...
		if (iter > 0 && !(iter % plays_to_print))
		{
#ifndef LOG_PROTO
#ifdef _WIN32
			system("CLS");
			cout << endl << "Play mode: " << info.mode << endl;
			stats.print_stats(stake);
#endif 
#endif 
		}

#ifdef LOG_PROTO
		if(got_previous_play){
			while (getline(cin, command)) {
				if (spinTypes.contains(command))
				{
					got_previous_play = false;
					break;
				}
				else if (std::regex_search(command, matches, pattern)) {
					type = std::stoi(matches[1]);
					amount = std::stoi(matches[2]);
					got_previous_play = false;
					break;
				}
				else {
					string error_message = "Invalid command received: " + command;
					output.clear();
					output["status"] = error_message;
					std::cout << output.dump() << "\n";
					std::cout.flush();
				}
			}
		}
#endif
		//Reset
		base_win = 0;
		new_win = 0;
		total_win = 0;

		//Resets all elements in "screen"...(sets  screen[i][j] = -1)
		clear_screen();

		//Choose a reel set for base game.
		using_reel_set = config.w_reel_sets_main.sample(rng);

		//Pick the stop for each reel and fill in the screen with symbols from the reel set.
		config.reel_sets[using_reel_set].spin(rng);
		drop_new_symbols(config.reel_sets[using_reel_set]);


		//...write game logic here



		//Stats
		stats.count_stats_play(total_win, stake);


#ifdef LOG_PROTO
		//if (command == "basegame" || (found_oak)) {
		//	output = whole_proto_play;
		//	std::cout << output.dump() << "\n";
		//	std::cout.flush();
		//	whole_proto_play.clear();
		//	got_previous_play = true;
		//	found_oak = false;
		//	type = -10;
		//	amount = -10;
		//}

		log_proto_play("basegame");

		//ejemplo del log de un spin usando una condicion, 
		//si se cumple que 1 < random(100000) se loguea el spin
		log_proto_play("freespins", 1 < random(100000)); 

#endif


	}

#ifndef LOG_PROTO
	//Save simulation data into json file
	generate_json(info);

	//Clear screen and print simulation stats
	system("CLS");
	cout << endl << "Play mode: " << info.mode << endl;
	stats.print_stats(stake);
#endif
}

#ifdef LOG_PROTO
void DiamondsTester::log_proto_play(string expected_command, bool condition)
{
	json output;
	if (command == expected_command && (condition)) {
		output = whole_proto_play;
		std::cout << output.dump() << "\n";
		std::cout.flush();
		whole_proto_play.clear();
		got_previous_play = true;
		found_oak = false;
		type = -10;
		amount = -10;
	}
}

json DiamondsTester::log_paytable()
{
	json output = json::array();

	for (unsigned symbol_id = 0; symbol_id < config.paytable.size(); symbol_id++)
	{
		json payouts;
		for (unsigned n_symbols = 1; n_symbols < config.paytable[symbol_id].size(); n_symbols++)
			if (config.paytable[symbol_id][n_symbols] > 0)
				payouts[to_string(n_symbols)] = config.paytable[symbol_id][n_symbols];

		output.push_back({ {"id", symbol_id}, {"payouts", payouts} });
	}

	return output;
}
json DiamondsTester::log_lines()
{
	json output = json::array();

	for (unsigned line_id = 0; line_id < config.paylines.lines.size(); line_id++)
		output.push_back({ {"id", line_id}, {"positions", config.paylines.lines[line_id]} });

	return output;
}
json DiamondsTester::log_symbols() //usado para enviar la correspondencia entre id de simbolo y nombre de simbolo al front
{
	json output = json::array();
	for (unsigned symbol_id = 0; symbol_id < config.symbols_list.size(); symbol_id++)
		output.push_back({ {"id", symbol_id}, {"name", config.symbols_list[symbol_id].symbol_name}, {"short_name", config.symbols_list[symbol_id].short_name} });

	return output;
}
#endif

