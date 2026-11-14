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
			"DZ_Gear_Consumables",
			"DZ_Gear_Drinks"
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
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/Composting",
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/PackagingRecycling",
					// DE: Konfigurations- und REST-Datenklassen des Discord-Moduls.
					// EN: Discord module configuration and REST payload classes.
					"DayZRecycling26/Scripts/3_Game/DayZRecycling26/DZ_p2p_DC_com"
				};
			};

			class worldScriptModule
			{
				value = "";
				files[] =
				{
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/Composting",
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/PackagingRecycling",
					// DE: Serverpruefung, PlayerBase-RPC und Webhook-Versand.
					// EN: Server validation, PlayerBase RPC handling, and webhook delivery.
					"DayZRecycling26/Scripts/4_World/DayZRecycling26/DZ_p2p_DC_com"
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
