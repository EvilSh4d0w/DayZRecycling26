class DZR_CR_Workbench : ItemBase
{
	protected bool m_DZR_CR_Packing;
	protected bool m_DZR_CR_CreatingFirewoodStorage;
	protected bool m_DZR_CR_Open;
	protected bool m_DZR_CR_Busy;
	protected ref DZR_CR_Recipe m_DZR_CR_ActiveRecipe;
	protected PlayerBase m_DZR_CR_ActivePlayer;
	protected PlayerIdentity m_DZR_CR_ActiveIdentity;
	protected int m_DZR_CR_DiagnosticInitTime;
	protected bool m_DZR_CR_DiagnosticLoaded;

	void DZR_CR_Workbench()
	{
		SetAllowDamage(false);
		RegisterNetSyncVariableBool("m_DZR_CR_Open");
		RegisterNetSyncVariableBool("m_DZR_CR_Busy");
	}

	void ~DZR_CR_Workbench()
	{
		if (GetGame())
		{
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_CompleteRecipe);
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_StartDiagnostics);
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_DiagnosticSnapshot);
		}
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR_CR_ActionOpenWorkbench);
		AddAction(DZR_CR_ActionCloseWorkbench);
		AddAction(DZR_CR_ActionWorkbenchMenu);
		AddAction(DZR_CR_ActionOpenFireBarrel);
		AddAction(DZR_CR_ActionCloseFireBarrel);
	}

	override void Open()
	{
		if (!GetGame().IsServer() || m_DZR_CR_Open || m_DZR_CR_Busy)
			return;
		m_DZR_CR_Open = true;
		DZR_CR_SyncStorageBarrels();
		SetSynchDirty();
	}

	override void Close()
	{
		if (!GetGame().IsServer() || !m_DZR_CR_Open || m_DZR_CR_Busy)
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

	override bool IsContainer()
	{
		return true;
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		DZR_CR_WorkbenchMenu.RefreshActive();
	}

	bool IsBusy()
	{
		return m_DZR_CR_Busy;
	}

	bool DZR_CR_CanAccessInventory()
	{
		return !m_DZR_CR_Busy && (m_DZR_CR_Open || m_DZR_CR_CreatingFirewoodStorage);
	}

	override bool IsInventoryVisible()
	{
		return !m_DZR_CR_Busy && IsOpen() && super.IsInventoryVisible();
	}

	override bool CanDisplayCargo()
	{
		return !m_DZR_CR_Busy && IsOpen() && super.CanDisplayCargo();
	}

	override bool CanDisplayAttachmentSlot(int slot_id)
	{
		return !m_DZR_CR_Busy && IsOpen() && super.CanDisplayAttachmentSlot(slot_id);
	}

	override bool CanDisplayAttachmentCargo(EntityAI attachment)
	{
		if (attachment && attachment == FindAttachmentBySlotName("DZR_CR_FireBarrel"))
		{
			CargoBase cargo = attachment.GetInventory().GetCargo();
			if (!cargo || cargo.GetItemCount() == 0)
				return false;
		}
		return !m_DZR_CR_Busy && IsOpen() && super.CanDisplayAttachmentCargo(attachment);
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

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		return super.CanReceiveItemIntoCargo(item) && GetInventory().AreChildrenAccessible() && DZR_CR_StorageRules.IsWorkbenchCargoAllowed(item);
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

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		return !m_DZR_CR_Busy && super.CanReleaseAttachment(attachment);
	}

	override void EEInit()
	{
		super.EEInit();
		if (GetGame().IsServer())
		{
			m_DZR_CR_DiagnosticInitTime = GetGame().GetTime();
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_EnsureFirewoodStorage, 1000, false);
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_SyncStorageBarrels, 1000, false);
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_StartDiagnostics, 15000, false);
		}
	}

	protected void DZR_CR_StartDiagnostics()
	{
		DZR_CR_DiagnosticSnapshot();
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_DiagnosticSnapshot, 900000, true);
	}

	protected void DZR_CR_DiagnosticSnapshot()
	{
		DZR_CR_LogDiagnostic("snapshot");
	}

	void DZR_CR_LogActor(string eventName, Man actor)
	{
		if (!GetGame() || !GetGame().IsServer())
			return;

		DZR_CR_LogDiagnostic(eventName);
		PlayerIdentity identity;
		if (actor)
			identity = actor.GetIdentity();
		if (!identity)
		{
			Print("[DZR_CR_DIAG] event=" + eventName + " actor=unavailable pos=" + GetPosition().ToString());
			return;
		}

		string actorName = identity.GetName();
		actorName.Replace("\r", " ");
		actorName.Replace("\n", " ");
		Print(string.Format("[DZR_CR_DIAG] event=%1 actorName=[%2] actorId=%3 pos=%4", eventName, actorName, identity.GetId(), GetPosition()));
	}

	protected void DZR_CR_LogDiagnostic(string eventName)
	{
		if (!GetGame() || !GetGame().IsServer())
			return;

		int id1, id2, id3, id4;
		GetPersistentID(id1, id2, id3, id4);
		CEItemProfile profile = GetEconomyProfile();
		string profileLifetime = "unavailable";
		if (profile)
		{
			int configuredLifetime = (int)profile.GetLifetime();
			profileLifetime = configuredLifetime.ToString();
		}

		int cargoCount = -1;
		int attachmentCount = -1;
		string attachmentTypes = "";
		if (GetInventory())
		{
			CargoBase cargo = GetInventory().GetCargo();
			if (cargo)
				cargoCount = cargo.GetItemCount();
			attachmentCount = GetInventory().AttachmentCount();
			for (int i = 0; i < attachmentCount; i++)
			{
				EntityAI attachment = GetInventory().GetAttachmentFromIndex(i);
				if (attachment)
					attachmentTypes += " " + attachment.GetType();
			}
		}

		string identity = string.Format(" event=%1 id=%2:%3:%4:%5 pos=%6", eventName, id1, id2, id3, id4, GetPosition());
		string state = string.Format(" lifetime=%1 lifetimeMax=%2 profileLifetime=%3 health01=%4 open=%5 busy=%6 packing=%7 deleting=%8", (int)GetLifetime(), (int)GetLifetimeMax(), profileLifetime, GetHealth01("", ""), m_DZR_CR_Open, m_DZR_CR_Busy, m_DZR_CR_Packing, IsSetForDeletion());
		Print("[DZR_CR_DIAG]" + identity + state + string.Format(" cargo=%1 attachments=%2 types=[%3 ]", cargoCount, attachmentCount, attachmentTypes));

		int inActiveFlagRange = -1;
		float nearestActiveFlagDistance = -1;
		vector nearestActiveFlagPosition;
		array<vector> locations;
		if (GetGame().GetMission())
			locations = GetGame().GetMission().GetActiveRefresherLocations();
		if (locations)
		{
			inActiveFlagRange = 0;
			foreach (vector location : locations)
			{
				float distance = vector.Distance(GetPosition(), location);
				if (nearestActiveFlagDistance < 0 || distance < nearestActiveFlagDistance)
				{
					nearestActiveFlagDistance = distance;
					nearestActiveFlagPosition = location;
				}
				if (distance < GameConstants.REFRESHER_RADIUS)
					inActiveFlagRange = 1;
			}
		}

		string ceSettings = "ceGlobals=unavailable";
		if (GetCEApi())
			ceSettings = string.Format("flagRefreshFrequencyRaw=%1 flagRefreshMaxDurationRaw=%2 cleanupLifetimeRuinedRaw=%3", GetCEApi().GetCEGlobalInt("FlagRefreshFrequency"), GetCEApi().GetCEGlobalInt("FlagRefreshMaxDuration"), GetCEApi().GetCEGlobalInt("CleanupLifetimeRuined"));
		string parentType = "none";
		if (GetHierarchyParent())
			parentType = GetHierarchyParent().GetType();
		int observedSecondsThisRun = (GetGame().GetTime() - m_DZR_CR_DiagnosticInitTime) / 1000;
		Print("[DZR_CR_DIAG]" + identity + string.Format(" owner=not_tracked loadedThisRun=%1 observedSecondsThisRun=%2 allowDamage=%3 parent=%4", m_DZR_CR_DiagnosticLoaded, observedSecondsThisRun, GetAllowDamage(), parentType));
		Print("[DZR_CR_DIAG]" + identity + string.Format(" healthHP=%1 maxHealthHP=%2 ruined=%3", GetHealth("", "Health"), GetMaxHealth("", "Health"), IsRuined()));
		string forceFarBubbleConfig = "not_defined";
		if (ConfigIsExisting("forceFarBubble"))
			forceFarBubbleConfig = ConfigGetInt("forceFarBubble").ToString();
		Print("[DZR_CR_DIAG]" + identity + string.Format(" forceFarBubbleConfig=%1 networkRangeNearRaw=%2 networkRangeFarRaw=%3 runtimeFarBubble=unavailable", forceFarBubbleConfig, GetGame().ServerConfigGetInt("networkRangeNear"), GetGame().ServerConfigGetInt("networkRangeFar")));
		Print("[DZR_CR_DIAG]" + identity + string.Format(" inActiveFlagRange=%1 refresherViable=%2 flagRadius=%3 nearestActiveFlagDistance=%4 nearestActiveFlagPos=%5 ", inActiveFlagRange, IsRefresherSignalingViable(), GameConstants.REFRESHER_RADIUS, nearestActiveFlagDistance, nearestActiveFlagPosition) + ceSettings);
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		DZR_CR_LogDiagnostic("store_save_callback");
	}

	override bool OnStoreLoad(ParamsReadContext ctx, int version)
	{
		bool loaded = super.OnStoreLoad(ctx, version);
		if (GetGame() && GetGame().IsServer())
			Print(string.Format("[DZR_CR_DIAG] event=store_load_callback success=%1 version=%2 pos=%3", loaded, version, GetPosition()));
		return loaded;
	}

	override void EEOnAfterLoad()
	{
		super.EEOnAfterLoad();
		if (!GetGame().IsServer())
			return;

		m_DZR_CR_DiagnosticLoaded = true;
		DZR_CR_LogDiagnostic("after_load_before_lifetime_reset");
		CEItemProfile profile = GetEconomyProfile();
		if (!profile || profile.GetLifetime() <= 0)
		{
			Error("[DZR_CR] Cannot refresh workbench lifetime: missing economy profile or invalid lifetime. Check types.xml.");
			return;
		}

		SetLifetime(profile.GetLifetime());
		DZR_CR_LogDiagnostic("after_load_after_lifetime_reset");
	}

	override void EEKilled(Object killer)
	{
		DZR_CR_LogDiagnostic("killed");
		super.EEKilled(killer);
	}

	override void EEDelete(EntityAI parent)
	{
		if (GetGame() && GetGame().IsServer())
		{
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_StartDiagnostics);
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_DiagnosticSnapshot);
			DZR_CR_LogDiagnostic("entity_delete");
		}
		super.EEDelete(parent);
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
		if (m_DZR_CR_Packing || m_DZR_CR_Busy || IsSetForDeletion() || GetHierarchyParent() || !GetInventory())
			return false;

		CargoBase cargo = GetInventory().GetCargo();
		return cargo && cargo.GetItemCount() == 0 && GetInventory().AttachmentCount() == 0;
	}

	bool DZR_CR_StartRecipe(PlayerBase player, PlayerIdentity identity, string recipeId)
	{
		if (!GetGame().IsServer() || IsSetForDeletion())
			return false;
		string senderError;
		if (!DZR_CR_RecipeSync.ValidateSender(player, identity, senderError))
		{
			Print("[DZR_CR] ERROR: Workbench recipe start rejected: " + senderError + ".");
			return false;
		}
		if (!m_DZR_CR_Open || m_DZR_CR_Busy || (player.GetPosition() - GetPosition()).Length() > 4.5)
		{
			DZR_CR_RecipeSync.SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_WORKBENCH_UNAVAILABLE", 0);
			return false;
		}

		DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.FindRecipe(recipeId);
		if (!recipe || (recipe.OperationType != "Crafting" && recipe.OperationType != "Recycling"))
		{
			DZR_CR_RecipeSync.SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_RECIPE_UNAVAILABLE", 0);
			return false;
		}

		DZR_CR_RecipePlan plan;
		string errorMessage;
		if (!DZR_CR_RecipeExecutor.BuildPlan(this, recipe, plan, errorMessage))
		{
			DZR_CR_RecipeSync.SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_REJECTED, errorMessage, 0);
			return false;
		}

		m_DZR_CR_Busy = true;
		m_DZR_CR_ActiveRecipe = recipe;
		m_DZR_CR_ActivePlayer = player;
		m_DZR_CR_ActiveIdentity = identity;
		SetSynchDirty();
		DZR_CR_RecipeSync.SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_STARTED, "#STR_DZR_CR_STATUS_STARTED", recipe.DurationSeconds);
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_CompleteRecipe, recipe.DurationSeconds * 1000, false);
		return true;
	}

	protected void DZR_CR_CompleteRecipe()
	{
		if (!GetGame().IsServer() || !m_DZR_CR_Busy)
			return;

		string errorMessage = "#STR_DZR_CR_STATUS_RECIPE_UNAVAILABLE";
		DZR_CR_RecipePlan plan;
		array<EntityAI> outputs;
		bool success = m_DZR_CR_ActiveRecipe && DZR_CR_RecipeExecutor.BuildPlan(this, m_DZR_CR_ActiveRecipe, plan, errorMessage);
		if (success)
			success = DZR_CR_RecipeExecutor.CreateOutputs(this, m_DZR_CR_ActiveRecipe, outputs, errorMessage);
		if (success && !DZR_CR_RecipeExecutor.ApplyPlan(this, plan, errorMessage))
		{
			DZR_CR_RecipeExecutor.DeleteOutputs(outputs);
			success = false;
		}

		if (m_DZR_CR_ActivePlayer && m_DZR_CR_ActiveIdentity)
		{
			if (success)
				DZR_CR_RecipeSync.SendStatus(m_DZR_CR_ActivePlayer, m_DZR_CR_ActiveIdentity, DZR_CR_RecipeConfig.STATUS_COMPLETED, "#STR_DZR_CR_STATUS_COMPLETED", 0);
			else
				DZR_CR_RecipeSync.SendStatus(m_DZR_CR_ActivePlayer, m_DZR_CR_ActiveIdentity, DZR_CR_RecipeConfig.STATUS_FAILED, errorMessage, 0);
		}

		m_DZR_CR_Busy = false;
		m_DZR_CR_ActiveRecipe = null;
		m_DZR_CR_ActivePlayer = null;
		m_DZR_CR_ActiveIdentity = null;
		SetSynchDirty();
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
		DZR_CR_LogActor("pack_delete_requested", player);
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
		workbench.DZR_CR_LogActor("placed_from_kit", player);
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
