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
	};
	class DZR_CR_WorkbenchKit: Inventory_Base
	{
		scope = 0;
		model = "DayZRecycling26\DZR_CR\models\box\dzr_cr_box.p3d";
	};
};
