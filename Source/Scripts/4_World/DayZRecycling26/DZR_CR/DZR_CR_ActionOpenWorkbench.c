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
		return workbench && !workbench.IsOpen() && !workbench.IsBusy();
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
		return workbench && workbench.IsOpen() && !workbench.IsBusy();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		workbench.Close();
	}
}

class DZR_CR_WorkbenchMenuInput : ContinuousInteractActionInput
{
	void DZR_CR_WorkbenchMenuInput(PlayerBase player)
	{
		SetInput("UADZRCRWorkbenchMenu");
		m_InputType = ActionInputType.AIT_SINGLE;
		m_Priority = 20;
	}
}

class DZR_CR_ActionWorkbenchMenu : ActionInteractBase
{
	void DZR_CR_ActionWorkbenchMenu()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_DZR_CR_OPEN_WORKBENCH_MENU";
	}

	override typename GetInputType()
	{
		return DZR_CR_WorkbenchMenuInput;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		return workbench && (workbench.IsOpen() || workbench.IsBusy());
	}

	override void OnExecuteClient(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		DZR_CR_WorkbenchMenu.Open(workbench);
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		PlayerBase player = action_data.m_Player;
		if (player)
			DZR_CR_RecipeSync.SendRecipes(player, player.GetIdentity());
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR_CR_ActionOpenWorkbench);
		actions.Insert(DZR_CR_ActionCloseWorkbench);
		actions.Insert(DZR_CR_ActionWorkbenchMenu);
	}
}
