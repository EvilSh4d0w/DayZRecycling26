class DZR26_PackagingPlan
{
	ref array<ItemBase> ItemsToConsume = new array<ItemBase>();
	ref array<string> OutputClasses = new array<string>();
	int LimeOutputGrams;
	float WaterRequiredMl;
	bool HasLime;
}

class DZR26_PackagingRecipe
{
	static ref DZR26_PackagingPlan CreatePlan(Barrel_ColorBase barrel)
	{
		if (!DZR26_PackagingConfig.IsOperational() || !barrel || !barrel.IsOpen())
			return null;
		if (barrel.GetInventory().AttachmentCount() > 0)
			return null;

		CargoBase cargo = barrel.GetInventory().GetCargo();
		if (!cargo || cargo.GetItemCount() <= 0)
			return null;

		DZR26_PackagingSettings settings = DZR26_PackagingConfig.GetSettings();
		ref DZR26_PackagingPlan plan = new DZR26_PackagingPlan();
		ref array<ItemBase> lardItems = new array<ItemBase>();
		ref array<ItemBase> gutsItems = new array<ItemBase>();
		ref array<ItemBase> smallGuts = new array<ItemBase>();
		float totalCurrentQuantity;
		float totalMaximumQuantity;

		for (int i = 0; i < cargo.GetItemCount(); i++)
		{
			ItemBase item = ItemBase.Cast(cargo.GetItem(i));
			if (!item)
				return null;

			string itemType = item.GetType();
			int recipeIndex = DZR26_PackagingConfig.GetInputIndex(itemType);
			if (recipeIndex >= 0)
			{
				float itemMaximum = item.GetQuantityMax();
				float itemQuantity = item.GetQuantity();
				if (!(itemMaximum > 0) || itemMaximum > 1000000000 || !(itemQuantity >= 0) || itemQuantity > itemMaximum)
					return null;
				if (totalMaximumQuantity > 1000000000 - itemMaximum || totalCurrentQuantity > 25000000 - itemQuantity)
					return null;

				string outputClass = DZR26_PackagingConfig.GetOutputClass(recipeIndex);
				if (outputClass == "")
					return null;

				totalMaximumQuantity += itemMaximum;
				totalCurrentQuantity += itemQuantity;
				plan.ItemsToConsume.Insert(item);
				plan.OutputClasses.Insert(outputClass);
				continue;
			}

			if (itemType == settings.LardClass)
			{
				lardItems.Insert(item);
				continue;
			}
			if (itemType == settings.GutsClass)
			{
				gutsItems.Insert(item);
				continue;
			}
			if (itemType == settings.SmallGutsClass)
			{
				smallGuts.Insert(item);
				continue;
			}

			return null;
		}

		if (plan.ItemsToConsume.Count() == 0 || !(totalMaximumQuantity > 0))
			return null;
		bool hasIngredients = lardItems.Count() > 0 || gutsItems.Count() > 0 || smallGuts.Count() > 0;
		bool hasLardAndGuts = lardItems.Count() == 1 && gutsItems.Count() == 1 && smallGuts.Count() == 0;
		bool hasLardAndSmallGuts = lardItems.Count() == 1 && gutsItems.Count() == 0 && smallGuts.Count() == 2;

		if (hasIngredients && !hasLardAndGuts && !hasLardAndSmallGuts)
			return null;

		if (hasIngredients)
		{
			if (!(totalCurrentQuantity > 0))
				return null;

			float limeOutput = Math.Ceil(totalCurrentQuantity / 2.0);
			if (!(limeOutput > 0) || limeOutput > 25000000)
				return null;

			plan.LimeOutputGrams = limeOutput;
			plan.HasLime = true;
			plan.ItemsToConsume.Insert(lardItems[0]);
			if (hasLardAndGuts)
			{
				plan.ItemsToConsume.Insert(gutsItems[0]);
			}
			else
			{
				plan.ItemsToConsume.Insert(smallGuts[0]);
				plan.ItemsToConsume.Insert(smallGuts[1]);
			}
		}

		// Water consumption is 100% of the total quantity of opened cans and boxes used
		plan.WaterRequiredMl = totalMaximumQuantity;
		if (!(plan.WaterRequiredMl > 0) || barrel.GetLiquidType() != LIQUID_WATER || !(barrel.GetQuantity() >= plan.WaterRequiredMl))
			return null;

		int limeItemCount;
		if (plan.HasLime)
			limeItemCount = Math.Ceil(plan.LimeOutputGrams / 5000.0);
		if (limeItemCount > 2500)
			return null;

		return plan;
	}

	static bool IsValidTool(ItemBase item)
	{
		if (!item || item.IsRuined())
			return false;

		string itemType = item.GetType();
		return itemType == "Crowbar" || itemType == "Broom" || itemType == "Broom_Birch";
	}

	static float GetActionDuration(ItemBase tool)
	{
		// Action duration per tool (hardcoded in seconds)
		if (!tool)
			return 90; // Crowbar default
		
		string toolType = tool.GetType();
		if (toolType == "Crowbar")
			return 90;
		else if (toolType == "Broom")
			return 180;
		else if (toolType == "Broom_Birch")
			return 180;
		
		return 90; // Fallback
	}

	static bool Complete(PlayerBase player, Barrel_ColorBase barrel, ItemBase tool)
	{
		if (!GetGame().IsServer() || !player || !barrel || !IsValidTool(tool) || player.GetItemInHands() != tool)
			return false;

		DZR26_PackagingPlan plan = CreatePlan(barrel);
		if (!plan)
			return false;

		ref array<ItemBase> createdOutputs = new array<ItemBase>();
		foreach (string packagingOutputClass : plan.OutputClasses)
		{
			if (!CreateOutput(player, barrel, packagingOutputClass, -1, createdOutputs))
			{
				RemoveCreatedOutputs(createdOutputs);
				player.MessageStatus("#STR_DZR26_NO_OUTPUT_SPACE");
				Print("[DayZRecycling26] Packaging recycling stopped: a returned package could not be created.");
				return false;
			}
		}

		if (plan.HasLime)
		{
			int remainingLime = plan.LimeOutputGrams;
			while (remainingLime > 0)
			{
				int itemQuantity = Math.Min(5000, remainingLime);
				if (!CreateOutput(player, barrel, DZR26_PackagingConfig.GetSettings().LimeClass, itemQuantity, createdOutputs))
				{
					RemoveCreatedOutputs(createdOutputs);
					player.MessageStatus("#STR_DZR26_NO_OUTPUT_SPACE");
					Print("[DayZRecycling26] Packaging recycling stopped: Garden Lime output could not be created.");
					return false;
				}
				remainingLime -= itemQuantity;
			}
		}

		foreach (ItemBase itemToConsume : plan.ItemsToConsume)
		{
			if (itemToConsume)
				itemToConsume.Delete();
		}

		barrel.SetQuantity(barrel.GetQuantity() - plan.WaterRequiredMl);
		DZR26_PackagingSettings settings = DZR26_PackagingConfig.GetSettings();
		if (settings.WearEnabled)
		{
			float toolWear = settings.CrowbarWear;
			float barrelWear = settings.CrowbarBarrelWear;
			string toolType = tool.GetType();
			if (toolType == "Broom")
			{
				toolWear = settings.BroomWear;
				barrelWear = settings.BroomBarrelWear;
			}
			else if (toolType == "Broom_Birch")
			{
				toolWear = settings.BroomBirchWear;
				barrelWear = settings.BroomBirchBarrelWear;
			}

			tool.AddHealth("", "", -toolWear);
			barrel.AddHealth("", "", -barrelWear);
		}

		return true;
	}

	protected static bool CreateOutput(PlayerBase player, Barrel_ColorBase barrel, string outputClass, int quantity, array<ItemBase> createdOutputs)
	{
		Object outputObject = GetGame().CreateObjectEx(outputClass, barrel.GetPosition(), ECE_PLACE_ON_SURFACE);
		ItemBase output = ItemBase.Cast(outputObject);
		if (!output && outputObject)
			outputObject.Delete();

		if (!output)
			output = ItemBase.Cast(player.GetInventory().CreateInInventory(outputClass));
		if (!output)
			return false;

		if (quantity >= 0)
			output.SetQuantity(quantity);

		createdOutputs.Insert(output);
		return true;
	}

	protected static void RemoveCreatedOutputs(array<ItemBase> createdOutputs)
	{
		foreach (ItemBase output : createdOutputs)
		{
			if (output)
				output.Delete();
		}
	}
}
