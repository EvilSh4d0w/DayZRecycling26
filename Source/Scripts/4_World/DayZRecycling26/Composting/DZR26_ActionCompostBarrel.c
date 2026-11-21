// Composting action is deliberately independent from the packaging module.
class DZR26_CompostActionData : ActionData
{
	bool UsesWaterAtStart;
}

class DZR26_ActionCompostBarrelCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		float duration = 150;
		ItemBase tool;
		Barrel_ColorBase barrel;
		if (m_ActionData)
		{
			tool = m_ActionData.m_MainItem;
			if (m_ActionData.m_Target)
				barrel = Barrel_ColorBase.Cast(m_ActionData.m_Target.GetObject());
		}

		bool usesWater = DZR26_CompostRecipe.UsesWater(barrel);
		if (tool)
		{
			string toolType = tool.GetType();
			if (toolType == "Shovel")
			{
				duration = 150;
				if (usesWater)
					duration = 120;
			}
			else if (toolType == "FieldShovel")
			{
				duration = 210;
				if (usesWater)
					duration = 180;
			}
			else if (toolType == "Pitchfork")
			{
				duration = 90;
				if (usesWater)
					duration = 60;
			}
		}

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
		m_Text = "#STR_DZR26_ACTION_COMPOST";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTObject(UAMaxDistances.DEFAULT);
	}

	override ActionData CreateActionData()
	{
		return new DZR26_CompostActionData();
	}

	override bool HasTarget()
	{
		return true;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!super.ActionCondition(player, target, item))
			return false;

		if (!DZR26_CompostRecipe.IsValidTool(item))
			return false;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(target.GetObject());
		if (!barrel || !barrel.IsOpen())
			return false;

		return DZR26_CompostRecipe.CreatePlan(barrel, item) != null;
	}

	override bool ActionConditionContinue(ActionData action_data)
	{
		if (!action_data || !action_data.m_Target || !DZR26_CompostRecipe.IsValidTool(action_data.m_MainItem))
			return false;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(action_data.m_Target.GetObject());
		if (!barrel || !barrel.IsOpen())
			return false;

		DZR26_CompostPlan plan = DZR26_CompostRecipe.CreatePlan(barrel, action_data.m_MainItem);
		if (!plan)
			return false;

		if (GetGame().IsServer())
		{
			DZR26_CompostActionData compostData = DZR26_CompostActionData.Cast(action_data);
			return compostData && plan.UsesWater == compostData.UsesWaterAtStart;
		}

		return true;
	}

	override void OnStartServer(ActionData action_data)
	{
		super.OnStartServer(action_data);
		DZR26_CompostActionData compostData = DZR26_CompostActionData.Cast(action_data);
		if (compostData && action_data.m_Target)
			compostData.UsesWaterAtStart = DZR26_CompostRecipe.UsesWater(Barrel_ColorBase.Cast(action_data.m_Target.GetObject()));
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !action_data.m_Player || !action_data.m_Target)
			return;

		Barrel_ColorBase barrel = Barrel_ColorBase.Cast(action_data.m_Target.GetObject());
		DZR26_CompostActionData compostData = DZR26_CompostActionData.Cast(action_data);
		if (!compostData || DZR26_CompostRecipe.UsesWater(barrel) != compostData.UsesWaterAtStart)
		{
			action_data.m_Player.MessageStatus("#STR_DZR26_COMPOST_FAILED");
			return;
		}
		if (!DZR26_CompostRecipe.Complete(action_data.m_Player, barrel, action_data.m_MainItem))
			action_data.m_Player.MessageStatus("#STR_DZR26_COMPOST_FAILED");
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

modded class Shovel
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionCompostBarrel);
	}
}

modded class FieldShovel
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionCompostBarrel);
	}
}

modded class Pitchfork
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR26_ActionCompostBarrel);
	}
}
