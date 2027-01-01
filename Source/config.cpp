class CfgPatches
{
	class DayZRecycling26
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts",
			"DZ_Gear_Containers",
			"DZ_Gear_Camping",
			"DZ_Gear_Cooking",
			"DZ_Gear_Food",
			"DZ_Gear_Consumables",
			"DZ_Gear_Drinks",
			"DZ_Gear_Tools",
			"DZ_Weapons_Melee",
			"DZ_Weapons_Melee_Blade",
			"DZ_Weapons_Melee_Blunt"
		};
		author = "EvilSh4d0w";
		name = "DayZ Recycling 26";
		url = "https://github.com/EvilSh4d0w/DayZRecycling26";
	};
};

class CfgMods
{
	class DayZRecycling26
	{
		dir = "DayZRecycling26";
		name = "DayZ Recycling 26";
		type = "mod";
		inputs = "DayZRecycling26/DZR_CR/inputs.xml";
		dependencies[] =
		{
			"Game",
			"World",
			"Mission"
		};

		class defs
		{
			class imageSets
			{
				files[] = {"DayZRecycling26/DZR_CR/data/gui/dzr_cr_hpicons.imageset"};
			};
			class gameScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/Composting",
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/PackagingRecycling",
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/DZ_IgC_DC_spy",
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/DZR_CR"
				};
			};

			class worldScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/Composting",
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/PackagingRecycling",
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/DZ_IgC_DC_spy",
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/DZR_CR"
				};
			};

			class missionScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/Scripts/5_Mission/DayZRecycling26"
				};
			};
		};
	};
};

#include "DZR_CR\CfgVehicles.hpp"
