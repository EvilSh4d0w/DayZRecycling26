	class DZR_CR_HP_Anvil: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_ANVIL";
		model = "DayZRecycling26\DZR_CR\models\hp\anvil\dzr_cr_hp_anvil.p3d";
		inventorySlot[] = {"DZR_CR_HP_Anvil"};
		weight = 70;
		itemSize[] = {4,3};
	};
	class DZR_CR_HP_Drill: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_DRILL";
		model = "DayZRecycling26\DZR_CR\models\hp\drill\dzr_cr_hp_drill.p3d";
		inventorySlot[] = {"DZR_CR_HP_Drill"};
		weight = 70;
		itemSize[] = {4,6};
	};
	class DZR_CR_HP_Grinder: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_GRINDER";
		model = "DayZRecycling26\DZR_CR\models\hp\grinde\dzr_cr_hp_grinde.p3d";
		inventorySlot[] = {"DZR_CR_HP_Grinder"};
		weight = 20;
		itemSize[] = {6,4};
	};
	class DZR_CR_HP_File: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_FILE";
		model = "DayZRecycling26\DZR_CR\models\hp\napilnik\dzr_cr_hp_napilnik.p3d";
		inventorySlot[] = {"DZR_CR_HP_File"};
		weight = 1;
		itemSize[] = {1,2};
	};
	class DZR_CR_HP_Oiler: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_OILER";
		model = "DayZRecycling26\DZR_CR\models\hp\oiler\dzr_cr_hp_oiler.p3d";
		inventorySlot[] = {"DZR_CR_HP_Oiler"};
		weight = 2;
		itemSize[] = {3,3};
	};
	class DZR_CR_HP_SolderingIron: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_SOLDER";
		model = "DayZRecycling26\DZR_CR\models\hp\payalnik\dzr_cr_hp_payalnik.p3d";
		inventorySlot[] = {"DZR_CR_HP_SolderingIron"};
		weight = 5;
		itemSize[] = {3,3};
	};
	class DZR_CR_HP_Vise: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_VISE";
		model = "DayZRecycling26\DZR_CR\models\hp\vice\dzr_cr_hp_vise.p3d";
		inventorySlot[] = {"DZR_CR_HP_Vise"};
		weight = 50;
		itemSize[] = {6,4};
	};
	class DZR_CR_HP_Component: Inventory_Base
	{
		scope = 0;
		weight = 1;
		itemBehaviour = 0;
		class DamageSystem
		{
			class GlobalHealth
			{
				class Health
				{
					hitpoints = 250;
				};
			};
			class DamageZones {};
		};
	};
	class DZR_CR_HP_Battery: DZR_CR_HP_Component
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_BATTERY";
		model = "DayZRecycling26\DZR_CR\models\hp\battery\dzr_cr_hp_battery.p3d";
		itemSize[] = {1,1};
	};
	class DZR_CR_HP_CircuitBoard: DZR_CR_HP_Component
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_CIRCUIT";
		model = "DayZRecycling26\DZR_CR\models\hp\plata\dzr_cr_hp_plata.p3d";
		itemSize[] = {1,1};
	};
	class DZR_CR_HP_Tester: DZR_CR_HP_Component
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_TESTER";
		model = "DayZRecycling26\DZR_CR\models\hp\tester\dzr_cr_hp_tester.p3d";
		itemSize[] = {1,2};
	};
	class DZR_CR_HP_PipeComponent: DZR_CR_HP_Component
	{
		scope = 2;
		displayName = "$STR_DZR_CR_HP_PIPE_COMPONENT";
		model = "DayZRecycling26\DZR_CR\models\hp\tryba\dzr_cr_hp_pipe.p3d";
		hiddenSelections[] = {"zbytek"};
		hiddenSelectionsTextures[] = {"DayZRecycling26\DZR_CR\models\hp\tryba\data\metal_pipe_co.paa"};
		itemSize[] = {1,2};
	};
	class Crowbar: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Crowbar"};
	};
	class FarmingHoe: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_FarmingHoe"};
	};
	class FirefighterAxe: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_FirefighterAxe"};
	};
	class Hacksaw: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Hacksaw"};
	};
	class Hammer: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Hammer"};
	};
	class HandSaw: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_HandSaw"};
	};
	class Hatchet: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Hatchet"};
	};
	class LugWrench: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_LugWrench"};
	};
	class Pipe: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Pipe"};
	};
	class Pickaxe: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Pickaxe"};
	};
	class Pipewrench: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Pipewrench"};
	};
	class Pliers: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Pliers"};
	};
	class Screwdriver: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Screwdriver"};
	};
	class Shovel: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Shovel"};
	};
	class SledgeHammer: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_SledgeHammer"};
	};
	class WoodAxe: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_WoodAxe"};
	};
	class Wrench: Inventory_Base
	{
		inventorySlot[] += {"DZR_CR_HP_Wrench"};
	};
