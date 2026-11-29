class CfgSlots
{
	class Slot_DZR_CR_AmmoBox
	{
		name = "DZR_CR_AmmoBox";
		displayName = "$STR_DZR_CR_SLOT_AMMO";
		ghostIcon = "set:dzr_cr_hpicons image:HP_AmmoBox";
	};
	class Slot_DZR_CR_WeaponCrate
	{
		name = "DZR_CR_WeaponCrate";
		displayName = "$STR_DZR_CR_SLOT_WEAPONS";
		ghostIcon = "set:dayz_inventory image:woodcrate";
	};
	class Slot_DZR_CR_BlueBarrel
	{
		name = "DZR_CR_BlueBarrel";
		displayName = "$STR_DZR_CR_SLOT_BLUE";
		ghostIcon = "set:dayz_inventory image:barrel";
	};
	class Slot_DZR_CR_YellowBarrel
	{
		name = "DZR_CR_YellowBarrel";
		displayName = "$STR_DZR_CR_SLOT_YELLOW";
		ghostIcon = "set:dayz_inventory image:barrel";
	};
	class Slot_DZR_CR_FireBarrel
	{
		name = "DZR_CR_FireBarrel";
		displayName = "$STR_DZR_CR_SLOT_FIRE";
		ghostIcon = "set:dayz_inventory image:barrel";
	};
	class Slot_DZR_CR_FirewoodStorage
	{
		name = "DZR_CR_FirewoodStorage";
		displayName = "$STR_DZR_CR_SLOT_FIREWOOD";
		ghostIcon = "set:dayz_inventory image:firewood";
	};
	#include "CfgHPAttachmentSlots.hpp"
};

class CfgVehicles
{
	class Inventory_Base;
	class Container_Base;
	class AmmoBox: Container_Base
	{
		inventorySlot[] += {"DZR_CR_AmmoBox"};
	};
	class WoodenCrate: Container_Base
	{
		inventorySlot[] += {"DZR_CR_WeaponCrate"};
	};
	class Barrel_ColorBase;
	class Barrel_Blue: Barrel_ColorBase
	{
		inventorySlot[] += {"DZR_CR_BlueBarrel"};
	};
	class Barrel_Yellow: Barrel_ColorBase
	{
		inventorySlot[] += {"DZR_CR_YellowBarrel"};
	};
	class BarrelHoles_ColorBase;
	class BarrelHoles_Red: BarrelHoles_ColorBase
	{
		inventorySlot[] += {"DZR_CR_FireBarrel"};
	};
	class DZR_CR_FirewoodStorage: Container_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_SLOT_FIREWOOD";
		model = "DayZRecycling26\DZR_CR\models\storage\dzr_cr_firewoodstorage.p3d";
		inventorySlot[] = {"DZR_CR_FirewoodStorage"};
		weight = 10000;
		itemSize[] = {10,10};
		class AnimationSources
		{
			class wood_layer_1
			{
				source = "user";
				animPeriod = 0.01;
				initPhase = 1;
			};
			class wood_layer_2: wood_layer_1 {};
			class wood_layer_3: wood_layer_1 {};
			class wood_layer_4: wood_layer_1 {};
		};
		class Cargo
		{
			itemsCargoSize[] = {10,20};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};
	};
	#include "CfgHPAttachmentItems.hpp"
	class DZR_CR_Workbench: Container_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_WORKBENCH";
		descriptionShort = "$STR_DZR_CR_WORKBENCH_DESC";
		model = "DayZRecycling26\DZR_CR\models\table\dzr_cr_table.p3d";
		physLayer = "item_large";
		weight = 10000;
		itemSize[] = {10,10};
		soundImpactType = "metal";
		attachments[] =
		{
			"DZR_CR_HP_Anvil","DZR_CR_HP_Drill","DZR_CR_HP_Grinder","DZR_CR_HP_File",
			"DZR_CR_HP_Oiler","DZR_CR_HP_Vise","DZR_CR_HP_SolderingIron",
			"DZR_CR_HP_Wrench","DZR_CR_HP_WoodAxe","DZR_CR_HP_SledgeHammer",
			"Material_MetalSheets","DZR_CR_HP_Shovel","DZR_CR_HP_Screwdriver",
			"DZR_CR_HP_Pliers","DZR_CR_HP_Pipewrench","DZR_CR_HP_Pickaxe","DZR_CR_HP_Pipe",
			"DZR_CR_HP_LugWrench","DZR_CR_HP_Hatchet","DZR_CR_HP_HandSaw","DZR_CR_HP_Hammer",
			"DZR_CR_HP_Hacksaw","DZR_CR_HP_FirefighterAxe","DZR_CR_HP_FarmingHoe",
			"DZR_CR_HP_Crowbar","Material_L1_Nails",
			"DZR_CR_BlueBarrel","DZR_CR_YellowBarrel","DZR_CR_FireBarrel",
			"DZR_CR_AmmoBox","DZR_CR_WeaponCrate","DZR_CR_FirewoodStorage"
		};
		class Cargo
		{
			itemsCargoSize[] = {10,50};
			openable = 0;
			allowOwnedCargoManipulation = 1;
		};

	};
	class DZR_CR_WorkbenchKit: Inventory_Base
	{
		scope = 2;
		displayName = "$STR_DZR_CR_WORKBENCH_KIT";
		descriptionShort = "$STR_DZR_CR_WORKBENCH_KIT_DESC";
		model = "DayZRecycling26\DZR_CR\models\box\dzr_cr_box.p3d";
		projectionTypename = "DZR_CR_WorkbenchKitPlacing";
		weight = 10000;
		itemSize[] = {9,5};
		itemBehaviour = 0;
		soundImpactType = "metal";
	};
	class DZR_CR_WorkbenchKitPlacing: DZR_CR_WorkbenchKit
	{
		scope = 2;
		model = "DayZRecycling26\DZR_CR\models\table\dzr_cr_table.p3d";
	};
};

#include "CfgAttachmentProxies.hpp"
