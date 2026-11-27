class DZR_CR_ActionOpenWorkbench : ActionInteractBase
{
	void DZR_CR_ActionOpenWorkbench()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#open";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		return workbench && !workbench.IsOpen();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		workbench.Open();
	}
}

class DZR_CR_ActionCloseWorkbench : ActionInteractBase
{
	void DZR_CR_ActionCloseWorkbench()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#close";
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		return workbench && workbench.IsOpen();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		workbench.Close();
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR_CR_ActionOpenWorkbench);
		actions.Insert(DZR_CR_ActionCloseWorkbench);
	}
}
