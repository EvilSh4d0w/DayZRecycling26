// Composting recipe validation and server-side completion.
class DZR26_CompostPlan
{
	ref array<ItemBase> ItemsToConsume = new array<ItemBase>();
	int OutputQuantity;
	bool UsesWater;
};

class DZR26_CompostRecipe
{
	static ref DZR26_CompostPlan CreatePlan(Barrel_ColorBase barrel, ItemBase tool)
	{
		if (!DZR26_CompostConfig.IsOperational())
			return null;
		if (!barrel || !barrel.IsOpen() || !IsValidTool(tool))
			return null;

		if (barrel.GetInventory().AttachmentCount() > 0)
			return null;

		CargoBase cargo = barrel.GetInventory().GetCargo();
		if (!cargo)
			return null;

		int cargoArea = cargo.GetWidth() * cargo.GetHeight();
		if (cargoArea <= 0)
			return null;

		DZR26_CompostSettings settings = DZR26_CompostConfig.GetSettings();
		ref DZR26_CompostPlan plan = new DZR26_CompostPlan();
		ref array<ItemBase> foods = new array<ItemBase>();
		ItemBase lard;
		ItemBase guts;
		ItemBase bones;
		int smallGutsCount;
		int foodArea;
		int recipeArea;
		float totalFoodQuantity;
		float totalFoodMaximum;

		for (int i = 0; i < cargo.GetItemCount(); i++)
		{
			ItemBase item = ItemBase.Cast(cargo.GetItem(i));
			if (!item)
				return null;

			string itemType = item.GetType();
			if (itemType == DZR26_CompostSettings.LARD_CLASS)
			{
				if (lard)
					return null;

				lard = item;
				recipeArea += GetItemArea(item);
				continue;
			}

			if (itemType == DZR26_CompostSettings.GUTS_CLASS)
			{
				if (guts)
					return null;

				guts = item;
				recipeArea += GetItemArea(item);
				continue;
			}

			if (itemType == DZR26_CompostSettings.SMALL_GUTS_CLASS)
			{
				smallGutsCount++;
				if (smallGutsCount > 2)
					return null;

				recipeArea += GetItemArea(item);
				plan.ItemsToConsume.Insert(item);
				continue;
			}

			if (itemType == DZR26_CompostSettings.BONE_CLASS)
			{
				if (bones)
					return null;

				bones = item;
				recipeArea += GetItemArea(item);
				continue;
			}

			if (!DZR26_CompostConfig.IsAllowedFoodClass(itemType))
				return null;

			Edible_Base food = Edible_Base.Cast(item);
			if (!food || food.IsCorpse() || item.IsKindOf("Cannabis"))
				return null;

			FoodStageType foodStage = food.GetFoodStageType();
			if (foodStage != FoodStageType.ROTTEN && foodStage != FoodStageType.BURNED)
				return null;

			float itemMaximum = food.GetQuantityMax();
			float itemQuantity = food.GetQuantity();
			if (itemMaximum <= 0 || itemQuantity < 0 || itemQuantity > itemMaximum)
				return null;

			int itemArea = GetItemArea(item);
			if (itemArea <= 0)
				return null;

			foods.Insert(food);
			plan.ItemsToConsume.Insert(item);
			foodArea += itemArea;
			totalFoodQuantity += itemQuantity;
			totalFoodMaximum += itemMaximum;
		}

		if (!lard || (!guts && smallGutsCount != 2) || (guts && smallGutsCount != 0) || foods.Count() == 0)
			return null;

		if (lard.GetQuantityMax() <= 0 || lard.GetQuantity() < lard.GetQuantityMax() * DZR26_CompostSettings.MINIMUM_LARD_RATIO)
			return null;

		if (bones)
		{
			float boneQuantity = bones.GetQuantity();
			if (boneQuantity < 0 || boneQuantity > DZR26_CompostSettings.BONE_STACK_MAXIMUM || boneQuantity != Math.Round(boneQuantity))
				return null;

			plan.ItemsToConsume.Insert(bones);
		}

		if (recipeArea <= 0 || recipeArea >= cargoArea)
			return null;

		int foodCargoArea = cargoArea - recipeArea;
		if (foodArea * 200 < foodCargoArea * DZR26_CompostSettings.MINIMUM_FOOD_CARGO_PERCENT)
			return null;

		plan.ItemsToConsume.Insert(lard);
		if (guts)
			plan.ItemsToConsume.Insert(guts);

		plan.UsesWater = UsesWater(barrel);

		float baseYield;
		if (plan.UsesWater)
			baseYield = DZR26_CompostSettings.WET_BASE_YIELD_GRAMS;
		else
			baseYield = DZR26_CompostSettings.DRY_BASE_YIELD_GRAMS;

		int boneCount;
		if (bones)
			boneCount = Math.Round(bones.GetQuantity());

		int missingBones = Math.Max(0, DZR26_CompostSettings.BONE_STACK_MAXIMUM - boneCount);
		int bonePenalty = Math.Min(100, missingBones * DZR26_CompostSettings.BONE_PENALTY_PERCENT_PER_MISSING);
		baseYield *= (100 - bonePenalty) / 100.0;

		float foodQuantityFactor = totalFoodQuantity / totalFoodMaximum;
		float foodFillFactor = Math.Min(1.0, foodArea * 100.0 / (foodCargoArea * DZR26_CompostSettings.MINIMUM_FOOD_CARGO_PERCENT));
		float toolYieldFactor = 1.0;
		if (tool.GetType() == "Shovel")
			toolYieldFactor = 0.95;
		else if (tool.GetType() == "FieldShovel")
			toolYieldFactor = 0.90;

		plan.OutputQuantity = Math.Ceil(baseYield * foodQuantityFactor * foodFillFactor * toolYieldFactor);
		if (plan.OutputQuantity <= 0 || plan.OutputQuantity > DZR26_CompostSettings.WET_BASE_YIELD_GRAMS)
			return null;

		return plan;
	}

	static bool IsValidTool(ItemBase item)
	{
		if (!item || item.IsRuined())
			return false;

		string itemType = item.GetType();
		return itemType == "Shovel" || itemType == "FieldShovel" || itemType == "Pitchfork";
	}

	static bool UsesWater(Barrel_ColorBase barrel)
	{
		return barrel && barrel.GetLiquidType() == LIQUID_WATER && barrel.GetQuantity() >= DZR26_CompostConfig.GetSettings().WaterRequiredMl;
	}

	protected static int GetItemArea(ItemBase item)
	{
		vector itemSize = item.ConfigGetVector("itemSize");
		return itemSize[0] * itemSize[1];
	}

	static bool Complete(PlayerBase player, Barrel_ColorBase barrel, ItemBase tool)
	{
		if (!GetGame().IsServer() || !player || !barrel || !IsValidTool(tool) || player.GetItemInHands() != tool)
			return false;

		DZR26_CompostPlan plan = CreatePlan(barrel, tool);
		if (!plan)
			return false;

		DZR26_CompostSettings settings = DZR26_CompostConfig.GetSettings();
		float toolWear;
		float barrelWear;
		string toolType = tool.GetType();
		if (toolType == "Shovel")
		{
			toolWear = settings.ShovelWearDry;
			barrelWear = settings.ShovelBarrelWearDry;
			if (plan.UsesWater)
			{
				toolWear = settings.ShovelWearWet;
				barrelWear = settings.ShovelBarrelWearWet;
			}
		}
		else if (toolType == "FieldShovel")
		{
			toolWear = settings.FieldShovelWearDry;
			barrelWear = settings.FieldShovelBarrelWearDry;
			if (plan.UsesWater)
			{
				toolWear = settings.FieldShovelWearWet;
				barrelWear = settings.FieldShovelBarrelWearWet;
			}
		}
		else if (toolType == "Pitchfork")
		{
			toolWear = settings.PitchforkWearDry;
			barrelWear = settings.PitchforkBarrelWearDry;
			if (plan.UsesWater)
			{
				toolWear = settings.PitchforkWearWet;
				barrelWear = settings.PitchforkBarrelWearWet;
			}
		}
		else
		{
			return false;
		}

		// Spawn output at player position instead of barrel position
		ItemBase output = ItemBase.Cast(GetGame().CreateObjectEx(DZR26_CompostSettings.OUTPUT_CLASS, player.GetPosition(), ECE_PLACE_ON_SURFACE));
		if (!output)
			output = ItemBase.Cast(player.GetInventory().CreateInInventory(DZR26_CompostSettings.OUTPUT_CLASS));

		if (!output)
		{
			player.MessageStatus("#STR_DZR26_NO_OUTPUT_SPACE");
			Print("[DayZRecycling26] Composting stopped: output could not be created on the ground or in player inventory.");
			return false;
		}

		output.SetQuantity(plan.OutputQuantity);

		foreach (ItemBase itemToConsume : plan.ItemsToConsume)
		{
			if (itemToConsume)
				itemToConsume.Delete();
		}

		if (plan.UsesWater)
			barrel.SetQuantity(barrel.GetQuantity() - settings.WaterConsumedMl);

		if (settings.WearEnabled)
		{
			tool.AddHealth("", "", -toolWear);
			barrel.AddHealth("", "", -barrelWear);
		}
		return true;
	}
};
