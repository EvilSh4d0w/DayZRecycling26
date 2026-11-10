class DZR26_ActionCompostBarrelCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		float duration = 150;
		Barrel_ColorBase barrel;
		if (m_ActionData && m_ActionData.m_Target)
			barrel = Barrel_ColorBase.Cast(m_ActionData.m_Target.GetObject());

		if (barrel && barrel.GetQuantity() >= DZR26_CompostConfig.GetSettings().WaterRequiredMl)
			duration = 75;

		m_ActionData.m_ActionComponent = new CAContinuousTime(duration);
	}
}

class DZR26_ActionCompostBarrel : ActionContinuousBase
{
	void DZR26_ActionCompostBarrel()
	{
		m_CallbackClass = DZR26_ActionCompostBarrelCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DIGGIN_WORMS;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_MEDIUM;
		m_Text = "Kompostieren";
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
		if (!super.ActionCondition(player, target, item) || !DZR26_CompostRecipe.IsValidTool(item))
			return false;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(target.GetObject());
		if (!barrel || !barrel.IsOpen())
			return false;

		if (GetGame().IsServer())
			return DZR26_CompostRecipe.CreatePlan(barrel) != null;

		return true;
	}

	override bool ActionConditionContinue(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target || !DZR26_CompostRecipe.IsValidTool(action_data.m_MainItem))
			return false;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(action_data.m_Target.GetObject());
		if (!barrel || !barrel.IsOpen())
			return false;

		if (GetGame().IsServer())
			return DZR26_CompostRecipe.CreatePlan(barrel) != null;

		return true;
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(action_data.m_Target.GetObject());
		if (!DZR26_CompostRecipe.Complete(action_data.m_Player, barrel, action_data.m_MainItem))
			action_data.m_Player.MessageStatus("Kompostieren abgebrochen. Pruefe Fass, Zutaten und Platz fuer das Produkt.");
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR26_ActionCompostBarrel);
	}
}

modded class Barrel_ColorBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionCompostBarrel);
	}
}
