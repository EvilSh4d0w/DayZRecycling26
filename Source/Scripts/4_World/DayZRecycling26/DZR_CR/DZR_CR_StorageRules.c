class DZR_CR_StorageRules
{
	static bool CanAccessWorkbenchInventory(EntityAI entity)
	{
		if (!entity)
			return true;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(entity.GetHierarchyRoot());
		return !workbench || workbench.DZR_CR_CanAccessInventory();
	}

	static bool IsTool(EntityAI item)
	{
		return item.IsInherited(ToolBase) || item.IsKindOf("Shovel") || item.IsKindOf("FieldShovel") || item.IsKindOf("FarmingHoe") || item.IsKindOf("Pitchfork");
	}

	static bool IsAmmo(EntityAI item)
	{
		if (item.IsAmmoPile())
			return true;

		return item.IsKindOf("Box_Base") && item.GetType().IndexOf("AmmoBox_") == 0;
	}

	static bool IsWeaponAttachment(EntityAI item)
	{
		array<string> slots = new array<string>;
		item.ConfigGetTextArray("inventorySlot", slots);
		foreach (string slot : slots)
		{
			slot.ToLower();
			if (slot.IndexOf("weapon") == 0 || slot.IndexOf("pistoloptic") == 0 || slot.IndexOf("pistolmuzzle") == 0 || slot.IndexOf("pistolflashlight") == 0 || slot == "suppressorimpro")
				return true;
		}

		return false;
	}

	static bool IsMeleeWeapon(EntityAI item)
	{
		if (IsTool(item))
			return false;

		if (item.IsKindOf("MeleeItemBase"))
			return true;

		array<string> slots = new array<string>;
		item.ConfigGetTextArray("inventorySlot", slots);
		foreach (string slot : slots)
		{
			slot.ToLower();
			if (slot == "melee")
				return true;
		}
		return false;
	}

	static bool IsWorkbenchCargoAllowed(EntityAI item)
	{
		if (!item || !item.GetInventory())
			return false;

		if (item.GetInventory().GetCargo() || item.IsContainer())
			return false;

		if (item.IsWeapon() || item.IsMagazine() || IsAmmo(item))
			return false;

		if (item.IsKindOf("Pickaxe") || item.IsKindOf("SledgeHammer"))
			return true;

		if (IsMeleeWeapon(item))
			return false;

		return IsTool(item) || !IsWeaponAttachment(item);
	}

	static bool IsWeaponAllowed(Weapon weapon)
	{
		if (!weapon)
			return false;

		for (int i = 0; i < weapon.GetMuzzleCount(); i++)
		{
			if (weapon.HasInternalMagazine(i) && weapon.GetInternalMagazineCartridgeCount(i) > 0)
				return false;

			Magazine magazine = weapon.GetMagazine(i);
			if (magazine && magazine.GetAmmoCount() > 0)
				return false;
		}

		return true;
	}

	static bool IsWeaponCargoAllowed(EntityAI item)
	{
		if (!item)
			return false;

		if (item.IsWeapon())
			return IsWeaponAllowed(Weapon.Cast(item));

		Magazine magazine = Magazine.Cast(item);
		if (magazine)
			return !magazine.IsAmmoPile() && magazine.GetAmmoCount() == 0;

		return IsMeleeWeapon(item) || (!IsTool(item) && IsWeaponAttachment(item));
	}

	static bool IsBoxCargoAllowed(EntityAI box, EntityAI item)
	{
		if (!box || !item)
			return false;

		if (box.IsKindOf("AmmoBox"))
			return IsAmmo(item);

		if (box.IsKindOf("WoodenCrate"))
			return IsWeaponCargoAllowed(item);

		return true;
	}

	static bool CanAttachBox(EntityAI box)
	{
		if (!box || !box.GetInventory())
			return false;

		CargoBase cargo = box.GetInventory().GetCargo();
		if (!cargo)
			return false;

		for (int i = 0; i < cargo.GetItemCount(); i++)
		{
			if (!IsBoxCargoAllowed(box, cargo.GetItem(i)))
				return false;
		}
		return true;
	}

	static bool IsInWeaponCrate(EntityAI item)
	{
		if (!item)
			return false;

		EntityAI parent = item.GetHierarchyParent();
		while (parent)
		{
			if (parent.IsKindOf("WoodenCrate") && parent.GetHierarchyParent() && parent.GetHierarchyParent().IsInherited(DZR_CR_Workbench))
				return true;
			parent = parent.GetHierarchyParent();
		}
		return false;
	}
}

modded class ItemBase
{
	override bool AreChildrenAccessible()
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(this) && super.AreChildrenAccessible();
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(this) && super.CanReceiveItemIntoCargo(item);
	}

	override bool CanReleaseCargo(EntityAI cargo)
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(this) && super.CanReleaseCargo(cargo);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(this) && super.CanReleaseAttachment(attachment);
	}

	override bool CanDetachAttachment(EntityAI parent)
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(parent) && super.CanDetachAttachment(parent);
	}
}

modded class Container_Base
{
	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (!super.CanReceiveItemIntoCargo(item))
			return false;

		if (IsInherited(DZR_CR_Workbench))
			return DZR_CR_StorageRules.IsWorkbenchCargoAllowed(item);

		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench))
			return DZR_CR_StorageRules.IsBoxCargoAllowed(this, item);

		return true;
	}
}

modded class Weapon_Base
{
	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		if (DZR_CR_StorageRules.IsInWeaponCrate(this))
		{
			Magazine magazine = Magazine.Cast(attachment);
			if (magazine && magazine.GetAmmoCount() > 0)
				return false;
		}
		return true;
	}
}

modded class MagazineStorage
{
	override bool CanBeCombined(EntityAI other_item, bool reservation_check = true, bool stack_max_limit = false)
	{
		if (DZR_CR_StorageRules.IsInWeaponCrate(this) && !IsAmmoPile())
			return false;

		return super.CanBeCombined(other_item, reservation_check, stack_max_limit);
	}
}
