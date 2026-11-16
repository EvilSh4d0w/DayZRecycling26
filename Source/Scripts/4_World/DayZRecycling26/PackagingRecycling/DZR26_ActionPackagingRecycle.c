class DZR26_ActionPackagingRecycleCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		ItemBase tool;
		if (m_ActionData)
			tool = m_ActionData.m_MainItem;

		m_ActionData.m_ActionComponent = new CAContinuousTime(DZR26_PackagingRecipe.GetActionDuration(tool));
	}
}

class DZR26_ActionPackagingRecycle : ActionContinuousBase
{
	void DZR26_ActionPackagingRecycle()
	{
		m_CallbackClass = DZR26_ActionPackagingRecycleCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DIGGIN_WORMS;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
		m_Text = "#STR_DZR26_ACTION_PACKAGING";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTObject(UAMaxDistances.DEFAULT);
	}

	override bool HasTarget()
	{
		return true;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!super.ActionCondition(player, target, item) || !DZR26_PackagingRecipe.IsValidTool(item))
			return false;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(target.GetObject());
		return barrel && barrel.IsOpen() && DZR26_PackagingRecipe.CreatePlan(barrel) != null;
	}

	override bool ActionConditionContinue(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target || !DZR26_PackagingRecipe.IsValidTool(action_data.m_MainItem))
			return false;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(action_data.m_Target.GetObject());
		return barrel && barrel.IsOpen() && DZR26_PackagingRecipe.CreatePlan(barrel) != null;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(action_data.m_Target.GetObject());
		if (!DZR26_PackagingRecipe.Complete(action_data.m_Player, barrel, action_data.m_MainItem))
			action_data.m_Player.MessageStatus("#STR_DZR26_PACKAGING_FAILED");
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR26_ActionPackagingRecycle);
	}
}

modded class Crowbar
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionPackagingRecycle);
	}
}

modded class Broom
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionPackagingRecycle);
	}
}

modded class Broom_Birch
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionPackagingRecycle);
	}
}
