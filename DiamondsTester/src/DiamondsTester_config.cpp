#include "DiamondsTester_config.h"

void DiamondsTester_config::init(Game_info info)
{
	Slot_config::init(info);
		
	#define config(name, type) name.init(info.folder_config + "/" + #name + ".csv");
		CONFIGS
	#undef config

	#define config(name, type) json_config[#name] = name.to_json();;
			CONFIGS
	#undef config
}
