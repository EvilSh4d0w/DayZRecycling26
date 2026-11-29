class DZR_CR_FirewoodStorage : Container_Base
{
	protected int m_DZR_CR_WoodStage;

	void DZR_CR_FirewoodStorage()
	{
		RegisterNetSyncVariableInt("m_DZR_CR_WoodStage", 0, 4);
	}

	override void EEInit()
	{
		super.EEInit();
		DZR_CR_UpdateWoodVisual();
		if (GetGame().IsServer())
			DZR_CR_QueueWoodUpdate();
	}

	void ~DZR_CR_FirewoodStorage()
	{
		if (GetGame())
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_UpdateWoodStock);
	}

	override void EEOnAfterLoad()
	{
		super.EEOnAfterLoad();
		DZR_CR_QueueWoodUpdate();
	}

	override void OnAttachmentQuantityChangedEx(ItemBase item, float delta)
	{
		super.OnAttachmentQuantityChangedEx(item, delta);
		if (item && item.IsKindOf("Firewood"))
			DZR_CR_QueueWoodUpdate();
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		DZR_CR_UpdateWoodVisual();
	}

	protected void DZR_CR_UpdateWoodVisual()
	{
		if (m_DZR_CR_WoodStage >= 1)
			SetAnimationPhase("wood_layer_1", 0);
		else
			SetAnimationPhase("wood_layer_1", 1);
		if (m_DZR_CR_WoodStage >= 2)
			SetAnimationPhase("wood_layer_2", 0);
		else
			SetAnimationPhase("wood_layer_2", 1);
		if (m_DZR_CR_WoodStage >= 3)
			SetAnimationPhase("wood_layer_3", 0);
		else
			SetAnimationPhase("wood_layer_3", 1);
		if (m_DZR_CR_WoodStage >= 4)
			SetAnimationPhase("wood_layer_4", 0);
		else
			SetAnimationPhase("wood_layer_4", 1);
	}

	void DZR_CR_QueueWoodUpdate()
	{
		if (!GetGame().IsServer() || IsSetForDeletion())
			return;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_UpdateWoodStock);
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_UpdateWoodStock, 100, false);
	}

	protected void DZR_CR_UpdateWoodStock()
	{
		if (!GetGame().IsServer() || IsSetForDeletion())
			return;

		CargoBase cargo = GetInventory().GetCargo();
		float quantity;
		float stackMax;
		if (cargo)
		{
			for (int i = 0; i < cargo.GetItemCount(); i++)
			{
				ItemBase wood = ItemBase.Cast(cargo.GetItem(i));
				if (wood && wood.IsKindOf("Firewood"))
				{
					quantity += wood.GetQuantity();
					stackMax = wood.GetQuantityMax();
				}
			}
		}

		int stage;
		// Vanilla firewood occupies 5x2 cells; this cargo holds 20 full stacks.
		if (quantity > 0 && stackMax > 0)
			stage = Math.Clamp(Math.Ceil(quantity * 4 / (stackMax * 20)), 1, 4);

		if (stage != m_DZR_CR_WoodStage)
		{
			m_DZR_CR_WoodStage = stage;
			DZR_CR_UpdateWoodVisual();
			SetSynchDirty();
		}
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(GetHierarchyParent());
		if (workbench && !workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"))
			return false;
		return super.CanReceiveItemIntoCargo(item) && item && item.IsKindOf("Firewood");
	}

	override bool CanDetachAttachment(EntityAI parent)
	{
		if (parent && parent.IsInherited(DZR_CR_Workbench))
			return false;
		return super.CanDetachAttachment(parent);
	}
}

modded class Firewood
{
	override void EEItemLocationChanged(notnull InventoryLocation oldLoc, notnull InventoryLocation newLoc)
	{
		super.EEItemLocationChanged(oldLoc, newLoc);
		if (!GetGame().IsServer())
			return;

		DZR_CR_FirewoodStorage oldStorage = DZR_CR_FirewoodStorage.Cast(oldLoc.GetParent());
		DZR_CR_FirewoodStorage newStorage = DZR_CR_FirewoodStorage.Cast(newLoc.GetParent());
		if (oldStorage)
			oldStorage.DZR_CR_QueueWoodUpdate();
		if (newStorage && newStorage != oldStorage)
			newStorage.DZR_CR_QueueWoodUpdate();
	}

	override void EEOnAfterLoad()
	{
		super.EEOnAfterLoad();
		DZR_CR_FirewoodStorage storage = DZR_CR_FirewoodStorage.Cast(GetHierarchyParent());
		if (storage)
			storage.DZR_CR_QueueWoodUpdate();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		DZR_CR_FirewoodStorage storage = DZR_CR_FirewoodStorage.Cast(parent);
		if (storage)
			storage.DZR_CR_QueueWoodUpdate();
	}
}

modded class BarrelHoles_Red
{
	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!DZR_CR_StorageRules.CanAccessWorkbenchInventory(this))
			return false;

		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench))
		{
			if (slotId == InventorySlots.GetSlotIdFromString("DirectCookingA") || slotId == InventorySlots.GetSlotIdFromString("DirectCookingB") || slotId == InventorySlots.GetSlotIdFromString("DirectCookingC"))
			{
				if (!attachment || !attachment.IsInherited(Pot))
					return false;
			}
			else if (slotId == InventorySlots.GetSlotIdFromString("SmokingA") || slotId == InventorySlots.GetSlotIdFromString("SmokingB") || slotId == InventorySlots.GetSlotIdFromString("SmokingC") || slotId == InventorySlots.GetSlotIdFromString("SmokingD"))
			{
				return false;
			}
		}

		return super.CanReceiveAttachment(attachment, slotId);
	}

	override bool CanDisplayAttachmentCategory(string category_name)
	{
		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench) && category_name == "Smoking" && !SmokingSlotsInUse())
			return false;
		return super.CanDisplayAttachmentCategory(category_name);
	}

	override protected void CookOnDirectSlot(ItemBase slot_item, float temp_equip, float temp_ext)
	{
		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench) && (!slot_item || !slot_item.IsInherited(Pot)))
			return;
		super.CookOnDirectSlot(slot_item, temp_equip, temp_ext);
	}

	override protected void SmokeOnSmokingSlot(ItemBase slot_item, float temp_equip, float temp_ext)
	{
		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench))
			return;
		super.SmokeOnSmokingSlot(slot_item, temp_equip, temp_ext);
	}

	override bool CanReleaseCargo(EntityAI cargo)
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(this) && super.CanReleaseCargo(cargo);
	}

	override bool CanBeIgnitedBy(EntityAI igniter = null)
	{
		EntityAI parent = GetHierarchyParent();
		if (parent && parent.IsInherited(DZR_CR_Workbench))
			return HasAnyKindling() && !IsBurning() && IsOpen();

		return super.CanBeIgnitedBy(igniter);
	}

	override bool CanDetachAttachment(EntityAI parent)
	{
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(parent);
		if (workbench)
		{
			DZR_CR_FirewoodStorage storage = workbench.DZR_CR_GetFirewoodStorage();
			if (IsBurning() || (storage && storage.GetInventory().GetCargo().GetItemCount() > 0))
				return false;
		}

		return super.CanDetachAttachment(parent);
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench))
			return false;
		return super.CanReceiveItemIntoCargo(item);
	}

	override bool CanDisplayCargo()
	{
		if (GetHierarchyParent() && GetHierarchyParent().IsInherited(DZR_CR_Workbench))
		{
			CargoBase cargo = GetInventory().GetCargo();
			if (!cargo || cargo.GetItemCount() == 0)
				return false;
		}
		return super.CanDisplayCargo();
	}
}

modded class Barrel_ColorBase
{
	override bool CanReleaseCargo(EntityAI cargo)
	{
		return DZR_CR_StorageRules.CanAccessWorkbenchInventory(this) && super.CanReleaseCargo(cargo);
	}
}
