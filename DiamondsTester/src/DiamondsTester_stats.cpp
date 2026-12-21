#include "DiamondsTester_stats.h"

json DiamondsTester_stats::stats_to_json(unsigned stake)
{
	json resp;

	resp = Game_statistics::stats_to_json(stake);

	#define stats(name, type) resp[#name] = name;
		STATS
	#undef stats 

	#define stats_container(name, type) resp[#name] = name;
		STATS_CONTAINER
	#undef stats_container

	return resp;
}

void DiamondsTester_stats::print_stats(unsigned apuesta)
{
	/* SACAR COMENTARIO PARA IMPRIMIR TODAS LAS STATS
#define stats(stats) cout << #stats << ": " << stats << "\n";
	STATS
#undef stats
*/
	Game_statistics::print_stats(apuesta);


}
