class DZR_CR_Workbench : Container_Base
{
	protected bool m_DZR_CR_Packing;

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
		if (!super.CanReceiveAttachment(attachment, slotId))
			return false;

		BarrelHoles_Red fireBarrel = BarrelHoles_Red.Cast(attachment);
		if (fireBarrel && fireBarrel.IsBurning())
			return false;

		if (attachment && (attachment.IsKindOf("AmmoBox") || attachment.IsKindOf("WoodenCrate")))
			return DZR_CR_StorageRules.CanAttachBox(attachment);

		return true;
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
