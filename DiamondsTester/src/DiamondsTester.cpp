#include "DiamondsTester.h"
#include <filesystem>
#include <algorithm>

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

DiamondsTester::Pot DiamondsTester::addPotSymbol()
{
	Pot pot = static_cast<Pot>(config.add_pot_symbol.sample(rng));

	if (pot == -1)
		return pot;

	unsigned reel = random(nreels);
	unsigned row = random(nrows);

	screen[row][reel] = pot;

	return pot;
}

bool DiamondsTester::drawPotTrigger(Pot pot)
{
	switch (pot) {
	case POT_WILD:
		return config.trigger_pot_0.sample(rng) == 1;

	case POT_FREE_SPINS:
		return config.trigger_pot_1.sample(rng) == 1;

	case POT_BELL:
		return config.trigger_pot_2.sample(rng) == 1;

	default:
		return false;
	}
}

DiamondsTester::WildPotTables DiamondsTester::getWildPotTables(unsigned scenario)
{
	switch (scenario) {
	case 1:
		return {
			&config.w_reel_sets_wilds_1,
			&config.wilds_number_1,
			&config.forced_wilds_distr_1,
			&config.wilds_reel_1,
			&config.wild_multipliers_1,
			&config.force_multiplier_1
		};

	case 2:
		return {
			&config.w_reel_sets_wilds_2,
			&config.wilds_number_2,
			&config.forced_wilds_distr_2,
			&config.wilds_reel_2,
			&config.wild_multipliers_2,
			&config.force_multiplier_2
		};

	case 3:
		return {
			&config.w_reel_sets_wilds_3,
			&config.wilds_number_3,
			&config.forced_wilds_distr_3,
			&config.wilds_reel_3,
			&config.wild_multipliers_3,
			&config.force_multiplier_3
		};

	default:
		throw std::invalid_argument("Wild Pot scenario invalido");
	}
}

unsigned DiamondsTester::playWildPot(unsigned scenario)
{
	WildPotTables tables = getWildPotTables(scenario);

	const int forcedReels[3][2] = {
		{ 0, 1 },
		{ 1, 2 },
		{ 0, 2 }
	};

	clear_screen();
	reset_symbol_multipliers();

	unsigned reelSet = tables.reelSets->sample(rng);

	config.reel_sets[reelSet].spin(rng);
	drop_new_symbols(config.reel_sets[reelSet]);

	unsigned totalWilds = tables.wildsNumber->sample(rng);

	unsigned sortLine = random(10);

	unsigned index = tables.forcedWilds->sample(rng);

	unsigned wildsPlaced = 0;

	unsigned wildCols[15]{};
	unsigned wildRows[15]{};

	bool allWildsX1 = true;

	// Place the two forced Wilds
	for (unsigned i = 0; i < 2; ++i)
	{
		unsigned reel = forcedReels[index][i];
		unsigned row = config.paylines.lines[sortLine][reel];

		unsigned multiplier = tables.wildMultipliers->sample(rng);

		screen[row][reel] = WI;

		if (multiplier > 1)
		{
			symbol_multipliers[row][reel] = multiplier;
			allWildsX1 = false;
		}

		wildCols[wildsPlaced] = reel;
		wildRows[wildsPlaced] = row;

		++wildsPlaced;
	}
	// Place Wilds remaining
	while (wildsPlaced < totalWilds)
	{
		unsigned reel = tables.wildsReel->sample(rng);

		bool hasSpace = false;

		for (unsigned r = 0; r < nrows; ++r)
		{
			if (screen[r][reel] != WI)
			{
				hasSpace = true;
				break;
			}
		}

		if (!hasSpace)
			continue;

		unsigned row;

		do {
			row = random(nrows);
		} while (screen[row][reel] == WI);

		unsigned multiplier = tables.wildMultipliers->sample(rng);

		screen[row][reel] = WI;

		if (multiplier > 1)
		{
			symbol_multipliers[row][reel] = multiplier;
			allWildsX1 = false;
		}

		wildCols[wildsPlaced] = reel;
		wildRows[wildsPlaced] = row;

		++wildsPlaced;
	}
	// Guarantee at least one multiplier > x1
	if (allWildsX1)
	{
		unsigned chosen = random(wildsPlaced);

		unsigned multiplier = tables.forceMultiplier->sample(rng);

		symbol_multipliers[wildRows[chosen]][wildCols[chosen]] = multiplier;
	}
	return get_lines_win_with_multiplier(config, additive);
}

void DiamondsTester::colossalBell(std::vector<ColossalBell>& blocks)
{
	const int COLS = nreels;
	const int ROWS = nrows;
	const int sizes[][2] = {
		{ 5, 3 },{ 4, 3 },{ 5, 2 },
		{ 3, 3 },{ 4, 2 },{ 2, 3 },
		{ 3, 2 },{ 2, 2 },{ 1, 3 },
		{ 1, 2 }
	};

	// Autocontenidos?
	auto contains = [](const ColossalBell& outer,
		const ColossalBell& inner) {
			return inner.col >= outer.col &&
				inner.row >= outer.row &&
				inner.col + inner.width <= outer.col + outer.width &&
				inner.row + inner.height <= outer.row + outer.height;
		};

	// Hay overlap?
	auto overlaps = [](const ColossalBell& a,
		const ColossalBell& b) {
			return a.col < b.col + b.width &&
				b.col < a.col + a.width &&
				a.row < b.row + b.height &&
				b.row < a.row + a.height;
		};

	auto valid = [&](const ColossalBell& candidate) {
		for (int col = candidate.col;
			col < candidate.col + candidate.width; ++col) {
			for (int row = candidate.row;
				row < candidate.row + candidate.height; ++row) {
				if (screen[row][col] != B) {
					return false;
				}
			}
		}

		for (const ColossalBell& block : blocks) {
			if (overlaps(candidate, block) &&
				!contains(candidate, block)) {
				return false;
			}
		}

		return true;
		};

	// Instala un bloque candidato, reemplazando el bloque en growingIndex o agregando uno nuevo.
	auto install = [&](const ColossalBell& candidate, int growingIndex) {
		std::vector<ColossalBell> updated;

		for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
			if (i == growingIndex) {
				updated.push_back(candidate);
			}
			else if (!contains(candidate, blocks[i])) {
				updated.push_back(blocks[i]);
			}
		}

		if (growingIndex == -1) {
			updated.push_back(candidate);
		}

		blocks = updated;
		};

	// Agrando existentes
	std::vector<ColossalBell> growthOrder = blocks;

	std::stable_sort(
		growthOrder.begin(), growthOrder.end(),
		[](const ColossalBell& a, const ColossalBell& b) {
			return a.width * a.height > b.width * b.height;
		}
	);

	for (const ColossalBell& original : growthOrder) {
		int index = -1;

		for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
			const ColossalBell& block = blocks[i];

			if (block.col == original.col &&
				block.row == original.row &&
				block.width == original.width &&
				block.height == original.height) {
				index = i;
				break;
			}
		}

		if (index == -1) {
			continue;
		}

		bool grown = false;

		for (const auto& size : sizes) {
			int width = size[0];
			int height = size[1];

			if (width < original.width ||
				height < original.height ||
				width * height <= original.width * original.height) {
				continue;
			}

			for (int row = 0; row <= ROWS - height && !grown; ++row) {
				for (int col = 0; col <= COLS - width; ++col) {
					ColossalBell candidate{ col, row, width, height };

					if (contains(candidate, original) && valid(candidate)) {
						install(candidate, index);
						grown = true;
						break;
					}
				}
			}

			if (grown) {
				break;
			}
		}
	}

	// Formar nuevos bloques
	for (const auto& size : sizes) {
		int width = size[0];
		int height = size[1];

		for (int row = 0; row <= ROWS - height; ++row) {
			for (int col = 0; col <= COLS - width; ++col) {
				ColossalBell candidate{ col, row, width, height };

				if (!valid(candidate)) {
					continue;
				}

				bool alreadyExists = false;

				for (const ColossalBell& block : blocks) {
					if (contains(block, candidate)) {
						alreadyExists = true;
						break;
					}
				}

				if (!alreadyExists) {
					install(candidate, -1);
				}
			}
		}
	}
}

DiamondsTester::BellPotTables DiamondsTester::getBellPotTables(unsigned scenario)
{
	switch (scenario) {
	case 1:
		return {
			&config.add_bell_symbol_adjacent_1,
			&config.add_bell_symbol_not_adjacent_1,
			&config.bell_prize_4_1,
			&config.bell_prize_6_1,
			&config.bell_prize_8_1,
			&config.bell_prize_9_1,
			&config.bell_prize_10_1,
			&config.bell_prize_12_1,
			&config.bell_prize_15_1
		};

	case 2:
		return {
			&config.add_bell_symbol_adjacent_2,
			&config.add_bell_symbol_not_adjacent_2,
			&config.bell_prize_4_2,
			&config.bell_prize_6_2,
			&config.bell_prize_8_2,
			&config.bell_prize_9_2,
			&config.bell_prize_10_2,
			&config.bell_prize_12_2,
			&config.bell_prize_15_2
		};

	case 3:
		return {
			&config.add_bell_symbol_adjacent_3,
			&config.add_bell_symbol_not_adjacent_3,
			&config.bell_prize_4_3,
			&config.bell_prize_6_3,
			&config.bell_prize_8_3,
			&config.bell_prize_9_3,
			&config.bell_prize_10_3,
			&config.bell_prize_12_3,
			&config.bell_prize_15_3
		};

	default:
		throw std::invalid_argument("Bell Pot scenario invalido");
	}
}

unsigned DiamondsTester::playBellPot(unsigned scenario)
{
	BellPotTables tables = getBellPotTables(scenario);

	clear_screen();

	std::vector<ColossalBell> blocks;

	// Bells Iniciales 
	unsigned initialBells = config.initial_bells_number.sample(rng);

	unsigned placed = 0;

	while (placed < initialBells)
	{
		unsigned col = random(nreels);
		unsigned row = random(nrows);

		if (screen[row][col] == B)
			continue;

		screen[row][col] = B;

		++placed;
	}

	colossalBell(blocks);

	// Bell Spins
	unsigned bellSpins = config.n_bell_spins.values[0];

	for (unsigned spin = 0; spin < bellSpins; ++spin)
	{
		auto before = screen;

		unsigned bellCount = count_scatters(B);

		if (bellCount == nreels * nrows)
			continue;

		// Probabilidades de colocar Bells adyacentes y no adyacentes
		unsigned adjacentChance = 0;
		unsigned notAdjacentChance = 0;

		for (unsigned i = 0; i < tables.adjacent->values.size(); ++i)
		{
			if (tables.adjacent->values[i] == bellCount)
			{
				adjacentChance = tables.adjacent->weights[i];
				notAdjacentChance = tables.notAdjacent->weights[i];
				break;
			}
		}

		// Nuevos Bells
		for (unsigned col = 0; col < nreels; ++col)
		{
			for (unsigned row = 0; row < nrows; ++row)
			{
				if (before[row][col] == B)
					continue;

				bool adjacent = false;

				if (col > 0 && before[row][col - 1] == B)
					adjacent = true;

				if (col < nreels - 1 && before[row][col + 1] == B)
					adjacent = true;

				if (row > 0 && before[row - 1][col] == B)
					adjacent = true;

				if (row < nrows - 1 && before[row + 1][col] == B)
					adjacent = true;

				unsigned chance = adjacent
					? adjacentChance
					: notAdjacentChance;

				if (random(100) < chance)
					screen[row][col] = B;
			}
		}

		colossalBell(blocks);
	}

	// Calculo prizes
	bool covered[3][5]{};

	unsigned totalPrize = 0;

	for (const ColossalBell& block : blocks)
	{
		unsigned prize = 0;

		unsigned area = block.width * block.height;

		switch (area) {
		case 2:
			prize = config.bell_prize_2_1.values[0];
			break;

		case 3:
			prize = config.bell_prize_3_1.values[0];
			break;

		case 4:
			prize = tables.prize4->sample(rng);
			break;

		case 6:
			prize = tables.prize6->sample(rng);
			break;

		case 8:
			prize = tables.prize8->sample(rng);
			break;

		case 9:
			prize = tables.prize9->sample(rng);
			break;

		case 10:
			prize = tables.prize10->sample(rng);
			break;

		case 12:
			prize = tables.prize12->sample(rng);
			break;

		case 15:
			prize = tables.prize15->sample(rng);
			break;
		}

		totalPrize += prize;

		// Marco pos covered
		for (int col = block.col;
			col < block.col + block.width; ++col)
		{
			for (int row = block.row;
				row < block.row + block.height; ++row)
			{
				covered[row][col] = true;
			}
		}
	}

	// Pago 1x1 Bells
	for (unsigned col = 0; col < nreels; ++col)
	{
		for (unsigned row = 0; row < nrows; ++row)
		{
			if (screen[row][col] == B && !covered[row][col])
				totalPrize += config.bell_prize_1_1.values[0];
		}
	}

	return totalPrize;
}

DiamondsTester::Pot DiamondsTester::addPotSymbolFS(bool guaranteed)
{
	Pot pot;

	if (guaranteed)
		pot = static_cast<Pot>(config.force_pot_fs.sample(rng));
	else
		pot = static_cast<Pot>(config.add_pot_symbol_fs.sample(rng));

	if (pot != POT_NONE)
	{
		unsigned col = random(nreels);
		unsigned row = random(nrows);

		screen[row][col] = pot;
	}

	return pot;
}

bool DiamondsTester::drawPotTriggerFS(Pot pot)
{
	switch (pot) {
	case POT_WILD:
		return config.trigger_pot_fs_0.sample(rng) == 1;

	case POT_BELL:
		return config.trigger_pot_fs_2.sample(rng) == 1;

	default:
		return false;
	}
}

unsigned DiamondsTester::playFreeSpins()
{
	unsigned totalSpins = config.fs_number.sample(rng);
	unsigned scenario = config.fs_scenario.sample(rng);

	// Maximo de activaciones segun escenario
	Weighted_values* maxActivations = nullptr;

	switch (scenario) {
	case 1:
		maxActivations = &config.max_activations_by_scenario_1;
		break;

	case 2:
		maxActivations = &config.max_activations_by_scenario_2;
		break;

	case 3:
		maxActivations = &config.max_activations_by_scenario_3;
		break;

	default:
		throw std::invalid_argument("FS scenario invalido");
	}

	unsigned maxWild = maxActivations->weights[0];
	unsigned maxBell = maxActivations->weights[2];

	unsigned wildActivations = 0;
	unsigned bellActivations = 0;

	// Sorteo el spin garantizado
	unsigned guaranteedSpin = random(totalSpins);

	unsigned totalPayout = 0;

	for (unsigned spin = 0; spin < totalSpins; ++spin)
	{
		clear_screen();

		unsigned reelSet = config.w_reel_sets_fs.sample(rng);

		config.reel_sets[reelSet].spin(rng);
		drop_new_symbols(config.reel_sets[reelSet]);

		bool guaranteed = (spin == guaranteedSpin);

		Pot pot = addPotSymbolFS(guaranteed);

		bool triggered = false;

		// Reviso maximo de activaciones
		if (pot == POT_WILD && wildActivations < maxWild)
		{
			triggered = guaranteed || drawPotTriggerFS(pot);
		}
		else if (pot == POT_BELL && bellActivations < maxBell)
		{
			triggered = guaranteed || drawPotTriggerFS(pot);
		}

		totalPayout += get_lines_win(config);

		// Ejecutar el pot, si se activo, sumar su premio.
		if (triggered)
		{
			if (pot == POT_WILD)
			{
				totalPayout += playWildPot(scenario);
				++wildActivations;
			}
			else if (pot == POT_BELL)
			{
				totalPayout += playBellPot(scenario);
				++bellActivations;
			}
		}
	}

	return totalPayout;
}

void DiamondsTester::play(unsigned long long plays)
{
	unsigned using_reel_set;

	//Base game
	unsigned long long base_win;
	unsigned long long new_win;

	//Total win for each play.
	unsigned long long total_win;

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
		Pot pot = addPotSymbol();

		bool triggered = drawPotTrigger(pot);

		base_win = get_lines_win(config);

		total_win = base_win;

		// Play triggered Pot
		if (triggered)
		{
			switch (pot) {
			case POT_WILD:
				total_win += playWildPot(1);
				break;

			case POT_FREE_SPINS:
				total_win += playFreeSpins();
				break;

			case POT_BELL:
				total_win += playBellPot(1);
				break;

			default:
				break;
			}
		}


		// cap
		stats.total_payout_without_cap += total_win;
		cap_wins(total_win);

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

