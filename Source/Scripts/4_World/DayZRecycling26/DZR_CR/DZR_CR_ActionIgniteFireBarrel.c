class DZR_CR_ActionIgniteFireBarrel : ActionLightItemOnFire
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target || !item)
			return false;

		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		if (!workbench)
			return false;

		BarrelHoles_Red barrel = BarrelHoles_Red.Cast(workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"));
		return barrel && !barrel.IsRuined() && !barrel.IsIgnited() && item.CanIgniteItem(barrel) && barrel.CanBeIgnitedBy(item);
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		ClearActionJuncture(action_data);
		if (!ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;

		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		BarrelHoles_Red barrel = BarrelHoles_Red.Cast(workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"));
		ItemBase igniter = action_data.m_MainItem;
		if (barrel.IsThisIgnitionSuccessful(igniter))
		{
			igniter.OnIgnitedTarget(barrel);
			barrel.OnIgnitedThis(igniter);
		}
		else
		{
			igniter.OnIgnitedTargetFailed(barrel);
			barrel.OnIgnitedThisFailed(igniter);
		}
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR_CR_ActionIgniteFireBarrel);
	}
}

modded class PetrolLighter
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR_CR_ActionIgniteFireBarrel);
	}
}

modded class Matchbox
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR_CR_ActionIgniteFireBarrel);
	}
}

modded class HandDrillKit
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR_CR_ActionIgniteFireBarrel);
	}
}
