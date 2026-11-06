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
			"DZ_Gear_Food",
			"DZ_Gear_Consumables"
		};
		author = "Evilshadow";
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
		dependencies[] =
		{
			"Game",
			"World",
			"Mission"
		};

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/scripts/3_game"
				};
			};

			class worldScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/scripts/4_world"
				};
			};

			class missionScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/scripts/5_mission"
				};
			};
		};
	};
};
