class DZR_CR_FireBarrelInput : ContinuousInteractActionInput
{
	void DZR_CR_FireBarrelInput(PlayerBase player)
	{
		SetInput("UADZRCRFireBarrel");
		m_InputType = ActionInputType.AIT_HOLDSINGLE;
		m_Priority = 10;
	}
}

class DZR_CR_ActionOpenFireBarrel : ActionInteractBase
{
	void DZR_CR_ActionOpenFireBarrel()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_DZR_CR_OPEN_FIRE_BARREL";
	}

	override typename GetInputType()
	{
		return DZR_CR_FireBarrelInput;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		if (!workbench || !workbench.IsOpen() || workbench.IsBusy())
			return false;
		BarrelHoles_Red barrel = BarrelHoles_Red.Cast(workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"));
		return barrel && !barrel.IsOpen() && !barrel.DirectCookingSlotsInUse();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		BarrelHoles_Red barrel = BarrelHoles_Red.Cast(workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"));
		barrel.Open();
		barrel.SetSynchDirty();
		if (barrel.GetBarrelOpenSoundset() != string.Empty)
			barrel.StartItemSoundServer(SoundConstants.ITEM_BARREL_OPEN);
	}
}

class DZR_CR_ActionCloseFireBarrel : ActionInteractBase
{
	void DZR_CR_ActionCloseFireBarrel()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_DZR_CR_CLOSE_FIRE_BARREL";
	}

	override typename GetInputType()
	{
		return DZR_CR_FireBarrelInput;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!target)
			return false;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target.GetObject());
		if (!workbench || !workbench.IsOpen())
			return false;
		BarrelHoles_Red barrel = BarrelHoles_Red.Cast(workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"));
		return barrel && barrel.IsOpen() && !workbench.IsBusy();
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!action_data || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(action_data.m_Target.GetObject());
		BarrelHoles_Red barrel = BarrelHoles_Red.Cast(workbench.FindAttachmentBySlotName("DZR_CR_FireBarrel"));
		barrel.Close();
		barrel.SetSynchDirty();
		if (barrel.GetBarrelCloseSoundset() != string.Empty)
			barrel.StartItemSoundServer(SoundConstants.ITEM_BARREL_CLOSE);
	}
}

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DZR_CR_ActionOpenFireBarrel);
		actions.Insert(DZR_CR_ActionCloseFireBarrel);
	}
}
