class CfgSlots
{
	class Slot_DZR_CR_AmmoBox
	{
		name = "DZR_CR_AmmoBox";
		displayName = "$STR_DZR_CR_SLOT_AMMO";
		ghostIcon = "set:dayz_inventory image:cat_common_cargo";
	};
	class Slot_DZR_CR_WeaponCrate
	{
		name = "DZR_CR_WeaponCrate";
		displayName = "$STR_DZR_CR_SLOT_WEAPONS";
		ghostIcon = "set:dayz_inventory image:cat_common_cargo";
	};
	class Slot_DZR_CR_BlueBarrel
	{
		name = "DZR_CR_BlueBarrel";
		displayName = "$STR_DZR_CR_SLOT_BLUE";
		ghostIcon = "set:dayz_inventory image:cat_common_cargo";
	};
	class Slot_DZR_CR_YellowBarrel
	{
		name = "DZR_CR_YellowBarrel";
		displayName = "$STR_DZR_CR_SLOT_YELLOW";
		ghostIcon = "set:dayz_inventory image:cat_common_cargo";
	};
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
		attachments[] = {"DZR_CR_AmmoBox","DZR_CR_WeaponCrate","DZR_CR_BlueBarrel","DZR_CR_YellowBarrel"};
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
