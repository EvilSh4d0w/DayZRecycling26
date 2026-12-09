modded class ActionTargetsCursor
{
	protected Widget m_DZR_CR_FireBarrelHint;
	protected TextWidget m_DZR_CR_FireBarrelHintKey;
	protected TextWidget m_DZR_CR_FireBarrelHintText;
	protected Widget m_DZR_CR_WorkbenchMenuHint;
	protected TextWidget m_DZR_CR_WorkbenchMenuHintKey;
	protected TextWidget m_DZR_CR_WorkbenchMenuHintText;

	override protected void OnWidgetScriptInit(Widget w)
	{
		super.OnWidgetScriptInit(w);

		m_DZR_CR_FireBarrelHint = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/fire_barrel_hint.layout", m_Root);
		if (!m_DZR_CR_FireBarrelHint)
		{
			Error("[DZR_CR] Could not create the fire barrel action hint.");
			return;
		}

		m_DZR_CR_FireBarrelHintKey = TextWidget.Cast(m_DZR_CR_FireBarrelHint.FindAnyWidget("DZR_CR_FireBarrelHintKey"));
		m_DZR_CR_FireBarrelHintText = TextWidget.Cast(m_DZR_CR_FireBarrelHint.FindAnyWidget("DZR_CR_FireBarrelHintText"));
		if (!m_DZR_CR_FireBarrelHintKey || !m_DZR_CR_FireBarrelHintText)
			Error("[DZR_CR] Fire barrel action hint widgets are missing.");

		m_DZR_CR_WorkbenchMenuHint = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/workbench_menu_hint.layout", m_Root);
		if (!m_DZR_CR_WorkbenchMenuHint)
		{
			Error("[DZR_CR] Could not create the workbench menu hint.");
			return;
		}

		m_DZR_CR_WorkbenchMenuHintKey = TextWidget.Cast(m_DZR_CR_WorkbenchMenuHint.FindAnyWidget("DZR_CR_WorkbenchMenuHintKey"));
		m_DZR_CR_WorkbenchMenuHintText = TextWidget.Cast(m_DZR_CR_WorkbenchMenuHint.FindAnyWidget("DZR_CR_WorkbenchMenuHintText"));
		if (!m_DZR_CR_WorkbenchMenuHintKey || !m_DZR_CR_WorkbenchMenuHintText)
			Error("[DZR_CR] Workbench menu hint widgets are missing.");
	}

	override protected void PrepareCursorContent()
	{
		super.PrepareCursorContent();

		if (!m_DZR_CR_FireBarrelHint || !m_DZR_CR_FireBarrelHintKey || !m_DZR_CR_FireBarrelHintText || !m_DZR_CR_WorkbenchMenuHint || !m_DZR_CR_WorkbenchMenuHintKey || !m_DZR_CR_WorkbenchMenuHintText)
			return;

		ActionBase action;
		if (m_AM && m_Target && m_AM.GetActionState() < 1)
			action = m_AM.GetPossibleAction(DZR_CR_FireBarrelInput);

		bool showHint = action && action.CanBeStarted();
		m_DZR_CR_FireBarrelHint.Show(showHint);
		if (showHint)
		{
			m_DZR_CR_FireBarrelHintKey.SetText(InputUtils.GetButtonNameFromInput("UADZRCRFireBarrel", EInputDeviceType.MOUSE_AND_KEYBOARD));
			m_DZR_CR_FireBarrelHintText.SetText(Widget.TranslateString(action.GetText()) + " " + Widget.TranslateString("#action_target_cursor_hold"));
		}

		ActionBase menuAction;
		if (m_AM && m_Target && m_AM.GetActionState() < 1)
			menuAction = m_AM.GetPossibleAction(DZR_CR_WorkbenchMenuInput);
		bool showMenuHint = menuAction && menuAction.CanBeStarted();
		m_DZR_CR_WorkbenchMenuHint.Show(showMenuHint);
		if (showMenuHint)
		{
			m_DZR_CR_WorkbenchMenuHintKey.SetText(InputUtils.GetButtonNameFromInput("UADZRCRWorkbenchMenu", EInputDeviceType.MOUSE_AND_KEYBOARD));
			m_DZR_CR_WorkbenchMenuHintText.SetText(Widget.TranslateString(menuAction.GetText()));
		}
	}
}
