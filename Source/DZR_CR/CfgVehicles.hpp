class CfgVehicles
{
	class Inventory_Base;
	class Container_Base;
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
