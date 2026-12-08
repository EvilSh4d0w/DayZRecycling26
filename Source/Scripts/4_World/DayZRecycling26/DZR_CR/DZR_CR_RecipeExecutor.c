class DZR_CR_RecipeInputUse
{
	ItemBase Item;
	int Amount;
	bool HasQuantity;
}

class DZR_CR_RecipeToolUse
{
	ItemBase Item;
	float WearHP;
}

class DZR_CR_RecipePlan
{
	ref array<ref DZR_CR_RecipeInputUse> ConsumedInputs;
	ref array<ref DZR_CR_RecipeToolUse> Tools;

	void DZR_CR_RecipePlan()
	{
		ConsumedInputs = new array<ref DZR_CR_RecipeInputUse>;
		Tools = new array<ref DZR_CR_RecipeToolUse>;
	}

	void AddConsumedInput(ItemBase item, int amount, bool hasQuantity)
	{
		foreach (DZR_CR_RecipeInputUse existingUse : ConsumedInputs)
		{
			if (existingUse.Item == item)
			{
				existingUse.Amount += amount;
				return;
			}
		}

		DZR_CR_RecipeInputUse newUse = new DZR_CR_RecipeInputUse;
		newUse.Item = item;
		newUse.Amount = amount;
		newUse.HasQuantity = hasQuantity;
		ConsumedInputs.Insert(newUse);
	}
}

class DZR_CR_RecipeExecutor
{
	static bool BuildPlan(DZR_CR_Workbench workbench, DZR_CR_Recipe recipe, out DZR_CR_RecipePlan plan, out string errorMessage)
	{
		plan = null;
		if (!workbench || !recipe || recipe.OperationType == "Repair")
		{
			errorMessage = "Reparaturrezepte sind noch nicht verfügbar.";
			return false;
		}

		plan = new DZR_CR_RecipePlan;
		ref array<EntityAI> cargoItems = new array<EntityAI>;
		ref array<EntityAI> visitedContainers = new array<EntityAI>;
		AddCargoItems(workbench, cargoItems, visitedContainers);
		ref array<int> reservedUnits = new array<int>;
		for (int reserveIndex = 0; reserveIndex < cargoItems.Count(); reserveIndex++)
			reservedUnits.Insert(0);

		foreach (DZR_CR_RecipeComponent component : recipe.CraftComponents)
		{
			int remainingAmount = component.Amount;
			for (int itemIndex = 0; itemIndex < cargoItems.Count() && remainingAmount > 0; itemIndex++)
			{
				ItemBase candidate = ItemBase.Cast(cargoItems.Get(itemIndex));
				if (!candidate || !candidate.IsKindOf(component.Classname))
					continue;

				bool hasQuantity = candidate.HasQuantity();
				int availableAmount = 1;
				if (hasQuantity)
					availableAmount = candidate.GetQuantity();
				availableAmount -= reservedUnits.Get(itemIndex);
				if (availableAmount <= 0)
					continue;

				int allocatedAmount = remainingAmount;
				if (allocatedAmount > availableAmount)
					allocatedAmount = availableAmount;
				reservedUnits.Set(itemIndex, reservedUnits.Get(itemIndex) + allocatedAmount);
				remainingAmount -= allocatedAmount;
				if (component.Destroy)
					plan.AddConsumedInput(candidate, allocatedAmount, hasQuantity);
			}

			if (remainingAmount > 0)
			{
				errorMessage = "Es fehlen Zutaten: " + component.Classname;
				plan = null;
				return false;
			}
		}

		ref array<ItemBase> usedTools = new array<ItemBase>;
		if (recipe.ToolAttachmentsNeed)
		{
			foreach (DZR_CR_RecipeTool tool : recipe.ToolAttachmentsNeed)
			{
				int remainingTools = tool.Amount;
				for (int attachmentIndex = 0; attachmentIndex < workbench.GetInventory().AttachmentCount() && remainingTools > 0; attachmentIndex++)
				{
					ItemBase toolItem = ItemBase.Cast(workbench.GetInventory().GetAttachmentFromIndex(attachmentIndex));
					if (!toolItem || !toolItem.IsKindOf(tool.Classname) || usedTools.Find(toolItem) != -1 || toolItem.IsRuined())
						continue;
					if (toolItem.GetHealth("", "") <= tool.WearHP)
						continue;

					usedTools.Insert(toolItem);
					DZR_CR_RecipeToolUse toolUse = new DZR_CR_RecipeToolUse;
					toolUse.Item = toolItem;
					toolUse.WearHP = tool.WearHP;
					plan.Tools.Insert(toolUse);
					remainingTools--;
				}

				if (remainingTools > 0)
				{
					errorMessage = "Werkzeug fehlt oder hat nicht genug Haltbarkeit: " + tool.Classname;
					plan = null;
					return false;
				}
			}
		}

		if (recipe.AttachmentsNeed)
		{
			foreach (string requiredAttachment : recipe.AttachmentsNeed)
			{
				bool foundAttachment = false;
				for (int requiredIndex = 0; requiredIndex < workbench.GetInventory().AttachmentCount(); requiredIndex++)
				{
					EntityAI attachment = workbench.GetInventory().GetAttachmentFromIndex(requiredIndex);
					if (attachment && attachment.IsKindOf(requiredAttachment))
					{
						foundAttachment = true;
						break;
					}
				}

				if (!foundAttachment)
				{
					errorMessage = "Benötigter Werkbankanbau fehlt: " + requiredAttachment;
					plan = null;
					return false;
				}
			}
		}

		errorMessage = "";
		return true;
	}

	static bool CreateOutputs(DZR_CR_Workbench workbench, DZR_CR_Recipe recipe, out array<EntityAI> outputs, out string errorMessage)
	{
		outputs = new array<EntityAI>;
		if (recipe.Results && recipe.Results.Count() > 0)
		{
			foreach (DZR_CR_RecipeResult result : recipe.Results)
			{
				if (!CreateResult(workbench, result.Classname, result.Amount, outputs, errorMessage))
				{
					DeleteOutputs(outputs);
					return false;
				}
			}
		}
		else if (!CreateResult(workbench, recipe.Result, recipe.ResultCount, outputs, errorMessage))
		{
			DeleteOutputs(outputs);
			return false;
		}

		return true;
	}

	static bool ApplyPlan(DZR_CR_Workbench workbench, DZR_CR_RecipePlan plan, out string errorMessage)
	{
		foreach (DZR_CR_RecipeInputUse inputUse : plan.ConsumedInputs)
		{
			if (!inputUse || !inputUse.Item || inputUse.Item.IsSetForDeletion() || !IsInsideWorkbench(workbench, inputUse.Item))
			{
				errorMessage = "Eine benötigte Zutat ist nicht mehr in der Werkbank.";
				return false;
			}
			if (inputUse.HasQuantity && inputUse.Item.GetQuantity() < inputUse.Amount)
			{
				errorMessage = "Die Menge einer benötigten Zutat hat sich geändert.";
				return false;
			}
		}

		foreach (DZR_CR_RecipeToolUse toolUse : plan.Tools)
		{
			if (!toolUse || !toolUse.Item || toolUse.Item.IsSetForDeletion() || toolUse.Item.GetHierarchyParent() != workbench || toolUse.Item.IsRuined() || toolUse.Item.GetHealth("", "") <= toolUse.WearHP)
			{
				errorMessage = "Ein benötigtes Werkzeug ist nicht mehr verwendbar.";
				return false;
			}
		}

		foreach (DZR_CR_RecipeInputUse consumedInput : plan.ConsumedInputs)
		{
			if (consumedInput.HasQuantity)
			{
				float remainingQuantity = consumedInput.Item.GetQuantity() - consumedInput.Amount;
				if (remainingQuantity <= 0)
					consumedInput.Item.DeleteSafe();
				else
					consumedInput.Item.SetQuantity(remainingQuantity);
			}
			else
				consumedInput.Item.DeleteSafe();
		}

		foreach (DZR_CR_RecipeToolUse wornTool : plan.Tools)
		{
			float remainingHealth = wornTool.Item.GetHealth("", "") - wornTool.WearHP;
			wornTool.Item.SetHealth("", "", remainingHealth);
		}

		errorMessage = "";
		return true;
	}

	static void DeleteOutputs(array<EntityAI> outputs)
	{
		if (!outputs)
			return;
		foreach (EntityAI output : outputs)
		{
			if (output && !output.IsSetForDeletion())
				GetGame().ObjectDelete(output);
		}
		outputs.Clear();
	}

	protected static bool CreateResult(DZR_CR_Workbench workbench, string className, int amount, array<EntityAI> outputs, out string errorMessage)
	{
		int remainingAmount = amount;
		while (remainingAmount > 0)
		{
			int outputIndex = outputs.Count();
			float offsetX = -0.25 + Math.ModFloat(outputIndex, 3) * 0.25;
			int rowIndex = outputIndex / 3;
			float offsetZ = -0.2 + Math.ModFloat(rowIndex, 3) * 0.2;
			vector outputPosition = workbench.ModelToWorld(Vector(offsetX, 0.9, offsetZ));
			Object createdObject = GetGame().CreateObjectEx(className, outputPosition, ECE_CREATEPHYSICS);
			ItemBase createdItem = ItemBase.Cast(createdObject);
			if (!createdItem)
			{
				if (createdObject)
					GetGame().ObjectDelete(createdObject);
				errorMessage = "Das Ergebnis konnte nicht auf der Werkbank erzeugt werden: " + className;
				return false;
			}

			if (createdItem.HasQuantity())
			{
				int stackCapacity = createdItem.GetQuantityMax();
				if (stackCapacity < 1)
				{
					GetGame().ObjectDelete(createdItem);
					errorMessage = "Ungültige Stapelgröße für das Ergebnis: " + className;
					return false;
				}
				int stackAmount = remainingAmount;
				if (stackAmount > stackCapacity)
					stackAmount = stackCapacity;
				createdItem.SetQuantity(stackAmount);
				remainingAmount -= stackAmount;
			}
			else
				remainingAmount--;

			outputs.Insert(createdItem);
		}

		errorMessage = "";
		return true;
	}

	protected static void AddCargoItems(EntityAI container, array<EntityAI> items, array<EntityAI> visitedContainers)
	{
		if (!container || visitedContainers.Find(container) != -1)
			return;
		visitedContainers.Insert(container);

		GameInventory inventory = container.GetInventory();
		if (!inventory)
			return;

		CargoBase cargo = inventory.GetCargo();
		if (cargo)
		{
			for (int cargoIndex = 0; cargoIndex < cargo.GetItemCount(); cargoIndex++)
			{
				EntityAI cargoItem = cargo.GetItem(cargoIndex);
				if (!cargoItem)
					continue;
				items.Insert(cargoItem);
				AddCargoItems(cargoItem, items, visitedContainers);
			}
		}

		for (int attachmentIndex = 0; attachmentIndex < inventory.AttachmentCount(); attachmentIndex++)
			AddCargoItems(inventory.GetAttachmentFromIndex(attachmentIndex), items, visitedContainers);
	}

	protected static bool IsInsideWorkbench(DZR_CR_Workbench workbench, EntityAI item)
	{
		EntityAI parent = item;
		while (parent)
		{
			if (parent == workbench)
				return true;
			parent = parent.GetHierarchyParent();
		}
		return false;
	}
}
