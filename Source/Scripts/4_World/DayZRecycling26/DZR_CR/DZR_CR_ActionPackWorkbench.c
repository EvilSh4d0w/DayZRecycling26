class DZR_CR_ActionPlaceWorkbench : ActionPlaceObject
{
	override void OnFinishProgressServer(ActionData action_data)
	{
		super.OnFinishProgressServer(action_data);

		PlaceObjectActionData placeData = PlaceObjectActionData.Cast(action_data);
		if (!placeData || !placeData.m_AlreadyPlaced)
			return;

		DZR_CR_WorkbenchKit kit = DZR_CR_WorkbenchKit.Cast(placeData.m_MainItem);
		if (kit)
			kit.DZR_CR_Place(placeData.m_Player, placeData.m_Position, placeData.m_Orientation);
	}

	override void OnEndServer(ActionData action_data)
	{
		super.OnEndServer(action_data);

		if (!action_data)
			return;

		DZR_CR_WorkbenchKit kit = DZR_CR_WorkbenchKit.Cast(action_data.m_MainItem);
		if (kit)
			kit.DZR_CR_ConsumeAfterPlacement();
	}
}

class DZR_CR_ActionPackWorkbenchCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(5);
	}
}

class DZR_CR_ActionPackWorkbench : ActionContinuousBase
{
	void DZR_CR_ActionPackWorkbench()
	{
		m_CallbackClass = DZR_CR_ActionPackWorkbenchCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DISASSEMBLE;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
		m_Text = "#STR_DZR_CR_PACK_WORKBENCH";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTObject(UAMaxDistances.DEFAULT);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || !target || !item || !item.IsInherited(Screwdriver) || item.IsRuined())
			return false;

		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		return workbench && workbench.DZR_CR_CanPack();
	}

	override bool ActionConditionContinue(ActionData action_data)
	{
		if (!action_data)
			return false;

		return ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem);
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;

		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		workbench.DZR_CR_Pack(action_data.m_Player);
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR_CR_ActionPlaceWorkbench);
		actions.Insert(DZR_CR_ActionPackWorkbench);
	}
}

modded class Screwdriver
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(DZR_CR_ActionPackWorkbench);
	}
}
