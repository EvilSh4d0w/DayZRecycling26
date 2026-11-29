class DZR_CR_Workbench : Container_Base
{
	protected bool m_DZR_CR_Packing;
	protected bool m_DZR_CR_CreatingFirewoodStorage;
	protected bool m_DZR_CR_Open;

	void DZR_CR_Workbench()
	{
		RegisterNetSyncVariableBool("m_DZR_CR_Open");
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR_CR_ActionOpenWorkbench);
		AddAction(DZR_CR_ActionCloseWorkbench);
		AddAction(DZR_CR_ActionOpenFireBarrel);
		AddAction(DZR_CR_ActionCloseFireBarrel);
	}

	override void Open()
	{
		if (!GetGame().IsServer() || m_DZR_CR_Open)
			return;
		m_DZR_CR_Open = true;
		DZR_CR_SyncStorageBarrels();
		SetSynchDirty();
	}

	override void Close()
	{
		if (!GetGame().IsServer() || !m_DZR_CR_Open)
			return;
		m_DZR_CR_Open = false;
		DZR_CR_SyncStorageBarrels();
		SetSynchDirty();
	}

	protected void DZR_CR_SyncStorageBarrels()
	{
		if (!GetGame().IsServer() || IsSetForDeletion())
			return;

		DZR_CR_SyncStorageBarrel(Barrel_ColorBase.Cast(FindAttachmentBySlotName("DZR_CR_BlueBarrel")));
		DZR_CR_SyncStorageBarrel(Barrel_ColorBase.Cast(FindAttachmentBySlotName("DZR_CR_YellowBarrel")));
	}

	protected void DZR_CR_SyncStorageBarrel(Barrel_ColorBase barrel)
	{
		if (!barrel || barrel.IsOpen() == m_DZR_CR_Open)
			return;

		if (m_DZR_CR_Open)
			barrel.Open();
		else
			barrel.Close();
		barrel.SetSynchDirty();
	}

	override bool IsOpen()
	{
		return m_DZR_CR_Open;
	}

	bool DZR_CR_CanAccessInventory()
	{
		return m_DZR_CR_Open || m_DZR_CR_CreatingFirewoodStorage;
	}

	override bool IsInventoryVisible()
	{
		return IsOpen() && super.IsInventoryVisible();
	}

	override bool CanDisplayCargo()
	{
		return IsOpen() && super.CanDisplayCargo();
	}

	override bool CanDisplayAttachmentSlot(int slot_id)
	{
		return IsOpen() && super.CanDisplayAttachmentSlot(slot_id);
	}

	override bool CanDisplayAttachmentCargo(EntityAI attachment)
	{
		return IsOpen() && super.CanDisplayAttachmentCargo(attachment);
	}

	override bool IsTakeable()
	{
		return false;
	}

	override bool IsActionTargetVisible()
	{
		return true;
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return false;
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return false;
	}

	override bool CanPutAsAttachment(EntityAI parent)
	{
		return false;
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!DZR_CR_CanAccessInventory())
			return false;

		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		if (attachment && attachment.IsInherited(DZR_CR_FirewoodStorage) && !m_DZR_CR_CreatingFirewoodStorage)
			return false;

		BarrelHoles_Red fireBarrel = BarrelHoles_Red.Cast(attachment);
		if (fireBarrel)
		{
			CargoBase barrelCargo = fireBarrel.GetInventory().GetCargo();
			if (fireBarrel.IsBurning() || (barrelCargo && barrelCargo.GetItemCount() > 0))
				return false;
		}

		if (attachment && (attachment.IsKindOf("AmmoBox") || attachment.IsKindOf("WoodenCrate")))
			return DZR_CR_StorageRules.CanAttachBox(attachment);

		return true;
	}

	override void EEInit()
	{
		super.EEInit();
		if (GetGame().IsServer())
		{
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_EnsureFirewoodStorage, 1000, false);
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_SyncStorageBarrels, 1000, false);
		}
	}

	override void EEItemAttached(EntityAI item, string slot_name)
	{
		super.EEItemAttached(item, slot_name);
		if (!GetGame().IsServer())
			return;
		if (slot_name == "DZR_CR_FireBarrel")
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_EnsureFirewoodStorage, 1000, false);
		else if (slot_name == "DZR_CR_BlueBarrel" || slot_name == "DZR_CR_YellowBarrel")
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_SyncStorageBarrels, 100, false);
	}

	override void EEItemDetached(EntityAI item, string slot_name)
	{
		super.EEItemDetached(item, slot_name);
		if (!GetGame().IsServer() || slot_name != "DZR_CR_FireBarrel")
			return;

		DZR_CR_FirewoodStorage storage = DZR_CR_GetFirewoodStorage();
		if (storage && storage.GetInventory().GetCargo().GetItemCount() == 0)
			storage.DeleteSafe();
		else if (storage)
			Error("[DZR_CR] Fire barrel removed while firewood storage still contained items; storage was preserved.");
	}

	DZR_CR_FirewoodStorage DZR_CR_GetFirewoodStorage()
	{
		return DZR_CR_FirewoodStorage.Cast(FindAttachmentBySlotName("DZR_CR_FirewoodStorage"));
	}

	void DZR_CR_EnsureFirewoodStorage()
	{
		if (!GetGame().IsServer() || IsSetForDeletion() || !FindAttachmentBySlotName("DZR_CR_FireBarrel") || DZR_CR_GetFirewoodStorage())
			return;

		m_DZR_CR_CreatingFirewoodStorage = true;
		EntityAI storage = GetInventory().CreateAttachment("DZR_CR_FirewoodStorage");
		m_DZR_CR_CreatingFirewoodStorage = false;
		if (!storage)
			Error("[DZR_CR] Could not create firewood storage for the attached fire barrel.");
	}

	bool DZR_CR_CanPack()
	{
		if (m_DZR_CR_Packing || IsSetForDeletion() || GetHierarchyParent() || !GetInventory())
			return false;

		CargoBase cargo = GetInventory().GetCargo();
		return cargo && cargo.GetItemCount() == 0 && GetInventory().AttachmentCount() == 0;
	}

	void DZR_CR_Pack(PlayerBase player)
	{
		if (!GetGame().IsServer() || !player || !DZR_CR_CanPack())
			return;

		m_DZR_CR_Packing = true;
		Object created = GetGame().CreateObjectEx("DZR_CR_WorkbenchKit", GetPosition(), ECE_PLACE_ON_SURFACE);
		DZR_CR_WorkbenchKit kit = DZR_CR_WorkbenchKit.Cast(created);
		if (!kit)
		{
			if (created)
				GetGame().ObjectDelete(created);
			m_DZR_CR_Packing = false;
			Error("[DZR_CR] Could not create the workbench kit; the workbench was not removed.");
			player.MessageStatus("#STR_DZR_CR_PACK_FAILED");
			return;
		}

		kit.SetHealth01("", "", GetHealth01("", ""));
		kit.SetOrientation(GetOrientation());
		DeleteSafe();
	}
}

class DZR_CR_WorkbenchKit : ItemBase
{
	protected bool m_DZR_CR_Placed;

	override bool IsDeployable()
	{
		return true;
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionTogglePlaceObject);
		AddAction(DZR_CR_ActionPlaceWorkbench);
	}

	void DZR_CR_Place(Man player, vector position, vector orientation)
	{
		if (!GetGame().IsServer() || m_DZR_CR_Placed || IsHologram())
			return;

		Object created = GetGame().CreateObjectEx("DZR_CR_Workbench", position, ECE_CREATEPHYSICS);
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(created);
		if (!workbench)
		{
			if (created)
				GetGame().ObjectDelete(created);
			Error("[DZR_CR] Could not create the workbench; the kit was not consumed.");
			PlayerBase placingPlayer = PlayerBase.Cast(player);
			if (placingPlayer)
				placingPlayer.MessageStatus("#STR_DZR_CR_PLACE_FAILED");
			return;
		}

		m_DZR_CR_Placed = true;
		workbench.SetPosition(position);
		workbench.SetOrientation(orientation);
		workbench.SetHealth01("", "", GetHealth01("", ""));
	}

	void DZR_CR_ConsumeAfterPlacement()
	{
		if (GetGame().IsServer() && m_DZR_CR_Placed)
			DeleteSafe();
	}
}

class DZR_CR_WorkbenchKitPlacing : DZR_CR_WorkbenchKit
{
}
