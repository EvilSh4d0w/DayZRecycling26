class DZR_CR_WorkbenchMenu : UIScriptedMenu
{
	protected static ref DZR_CR_WorkbenchMenu s_ActiveMenu;
	protected DZR_CR_Workbench m_Workbench;
	protected ButtonWidget m_CraftingTab;
	protected ButtonWidget m_RepairTab;
	protected ButtonWidget m_RecyclingTab;
	protected ButtonWidget m_StartButton;
	protected ButtonWidget m_CloseButton;
	protected ImageWidget m_FrameTexture;
	protected TextWidget m_Title;
	protected TextWidget m_SearchLabel;
	protected TextWidget m_CategoryLabel;
	protected TextWidget m_RecipeLabel;
	protected EditBoxWidget m_SearchBox;
	protected WrapSpacerWidget m_CategoryRows;
	protected WrapSpacerWidget m_RecipeRows;
	protected MultilineTextWidget m_Details;
	protected ImageWidget m_PreviewImage;
	protected TextWidget m_Status;
	protected ProgressBarWidget m_Progress;
	protected ref array<Widget> m_CategoryButtons;
	protected ref array<string> m_Categories;
	protected ref array<Widget> m_RecipeButtons;
	protected ref array<ref DZR_CR_Recipe> m_VisibleRecipes;
	protected string m_OperationType;
	protected string m_SelectedCategory;
	protected string m_SelectedRecipeId;
	protected int m_ProgressStartTime;
	protected int m_ProgressDurationMs;
	protected bool m_ProgressActive;

	void DZR_CR_WorkbenchMenu(DZR_CR_Workbench workbench)
	{
		m_Workbench = workbench;
		m_OperationType = "Crafting";
		m_CategoryButtons = new array<Widget>;
		m_Categories = new array<string>;
		m_RecipeButtons = new array<Widget>;
		m_VisibleRecipes = new array<ref DZR_CR_Recipe>;
	}

	static void Open(DZR_CR_Workbench workbench)
	{
		if (!workbench || !GetGame().GetUIManager() || GetGame().GetUIManager().GetMenu())
			return;

		DZR_CR_WorkbenchMenu menu = new DZR_CR_WorkbenchMenu(workbench);
		s_ActiveMenu = menu;
		GetGame().GetUIManager().ShowScriptedMenu(menu, null);
	}

	static void RefreshActive()
	{
		if (s_ActiveMenu)
			s_ActiveMenu.RefreshRecipes();
	}

	static void ReceiveStatus(int status, string message, int durationSeconds)
	{
		if (s_ActiveMenu)
			s_ActiveMenu.OnRecipeStatus(status, message, durationSeconds);
	}

	override Widget Init()
	{
		layoutRoot = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/workbench_menu.layout");
		m_CraftingTab = ButtonWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_CraftingTab"));
		m_RepairTab = ButtonWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_RepairTab"));
		m_RecyclingTab = ButtonWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_RecyclingTab"));
		m_StartButton = ButtonWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_StartButton"));
		m_CloseButton = ButtonWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_CloseButton"));
		m_FrameTexture = ImageWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_MenuFrameTexture"));
		m_Title = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_MenuTitle"));
		m_SearchLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_SearchLabel"));
		m_CategoryLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_CategoryLabel"));
		m_RecipeLabel = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_RecipeLabel"));
		m_SearchBox = EditBoxWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_SearchBox"));
		m_CategoryRows = WrapSpacerWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_CategoryRows"));
		m_RecipeRows = WrapSpacerWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_RecipeRows"));
		m_Details = MultilineTextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_Details"));
		m_PreviewImage = ImageWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_PreviewImage"));
		m_Status = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_Status"));
		m_Progress = ProgressBarWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_Progress"));

		if (!m_CraftingTab || !m_RepairTab || !m_RecyclingTab || !m_StartButton || !m_CloseButton || !m_FrameTexture || !m_Title || !m_SearchLabel || !m_CategoryLabel || !m_RecipeLabel || !m_SearchBox || !m_CategoryRows || !m_RecipeRows || !m_Details || !m_PreviewImage || !m_Status || !m_Progress)
		{
			Error("[DZR_CR] The workbench menu layout is missing a required widget.");
			return layoutRoot;
		}

		if (!m_FrameTexture.LoadImageFile(0, "DayZRecycling26/DZR_CR/data/gui/dzr_cr_dark_frame.paa"))
		{
			Print("[DZR_CR] ERROR: Could not load the workbench menu frame texture.");
			m_FrameTexture.Show(false);
		}
		m_Title.SetText(Widget.TranslateString("#STR_DZR_CR_WORKBENCH"));
		m_CraftingTab.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_CRAFT"));
		m_RepairTab.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_REPAIR_DISABLED"));
		m_RepairTab.Enable(false);
		m_RecyclingTab.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_RECYCLING"));
		m_StartButton.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_START"));
		m_CloseButton.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_CLOSE"));
		m_SearchLabel.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_SEARCH"));
		m_CategoryLabel.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_CATEGORIES"));
		m_RecipeLabel.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_RECIPES"));
		m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_LOADING"));
		m_PreviewImage.Show(false);
		m_Progress.Show(false);
		RefreshRecipes();
		return layoutRoot;
	}

	override void OnShow()
	{
		super.OnShow();
		GetGame().GetMission().PlayerControlDisable(INPUT_EXCLUDE_ALL);
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(UpdateProgress, 100, true);
	}

	override void OnHide()
	{
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).Remove(UpdateProgress);
		GetGame().GetMission().PlayerControlEnable(true);
		if (s_ActiveMenu == this)
			s_ActiveMenu = null;
		super.OnHide();
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		super.OnClick(w, x, y, button);
		if (w == m_CraftingTab)
		{
			m_OperationType = "Crafting";
			m_SelectedCategory = "";
			RefreshRecipes();
			return true;
		}
		if (w == m_RecyclingTab)
		{
			m_OperationType = "Recycling";
			m_SelectedCategory = "";
			RefreshRecipes();
			return true;
		}
		if (w == m_CloseButton)
		{
			GetGame().GetUIManager().Back();
			return true;
		}
		if (w == m_StartButton)
		{
			StartSelectedRecipe();
			return true;
		}

		int categoryIndex = m_CategoryButtons.Find(w);
		if (categoryIndex != -1)
		{
			m_SelectedCategory = m_Categories.Get(categoryIndex);
			m_SelectedRecipeId = "";
			RefreshRecipeRows();
			return true;
		}

		int recipeIndex = m_RecipeButtons.Find(w);
		if (recipeIndex != -1)
		{
			DZR_CR_Recipe selectedRecipe = m_VisibleRecipes.Get(recipeIndex);
			if (selectedRecipe)
			{
				m_SelectedRecipeId = selectedRecipe.Id;
				ShowSelectedRecipe();
			}
			return true;
		}
		return false;
	}

	override bool OnChange(Widget w, int x, int y, bool finished)
	{
		if (w == m_SearchBox)
			RefreshRecipeRows();
		return super.OnChange(w, x, y, finished);
	}

	override bool OnKeyDown(Widget w, int x, int y, int key)
	{
		if (key == KeyCode.KC_ESCAPE)
		{
			GetGame().GetUIManager().Back();
			return true;
		}
		return super.OnKeyDown(w, x, y, key);
	}

	void OnRecipeStatus(int status, string message, int durationSeconds)
	{
		if (!m_Status)
			return;
		int separator = message.IndexOf("|");
		if (separator != -1)
		{
			string messageKey = message.Substring(0, separator);
			string className = message.Substring(separator + 1, message.Length() - separator - 1);
			m_Status.SetText(Widget.TranslateString(messageKey) + ": " + ItemDisplayName(className));
		}
		else
			m_Status.SetText(Widget.TranslateString(message));
		if (status == DZR_CR_RecipeConfig.STATUS_STARTED)
		{
			m_ProgressStartTime = GetGame().GetTime();
			m_ProgressDurationMs = durationSeconds * 1000;
			m_ProgressActive = m_ProgressDurationMs > 0;
			m_Progress.SetCurrent(0);
			m_Progress.Show(m_ProgressActive);
		}
		else
		{
			m_ProgressActive = false;
			m_Progress.Show(false);
		}
		UpdateStartButton();
	}

	protected void RefreshRecipes()
	{
		if (!m_CategoryRows || !m_RecipeRows)
			return;

		ClearRows(m_CategoryRows, m_CategoryButtons);
		m_Categories.Clear();
		for (int recipeIndex = 0; recipeIndex < DZR_CR_RecipeConfig.Count(); recipeIndex++)
		{
			DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.GetRecipeAt(recipeIndex);
			if (!recipe || recipe.OperationType != m_OperationType || m_Categories.Find(recipe.CategoryName) != -1)
				continue;
			m_Categories.Insert(recipe.CategoryName);
		}

		foreach (string categoryName : m_Categories)
		{
			ButtonWidget categoryButton = CreateRow(m_CategoryRows, categoryName);
			if (categoryButton)
				m_CategoryButtons.Insert(categoryButton);
		}

		if (m_Categories.Count() == 0)
		{
			ClearRecipePreview();
			m_SelectedCategory = "";
			m_SelectedRecipeId = "";
			m_Details.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_NO_RECIPES"));
			m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_NO_RECIPES"));
			ClearRows(m_RecipeRows, m_RecipeButtons);
			m_VisibleRecipes.Clear();
			UpdateStartButton();
			return;
		}

		if (m_Categories.Find(m_SelectedCategory) == -1)
			m_SelectedCategory = m_Categories.Get(0);
		if (!m_ProgressActive)
			m_Status.SetText("");
		RefreshRecipeRows();
	}

	protected void RefreshRecipeRows()
	{
		ClearRows(m_RecipeRows, m_RecipeButtons);
		m_VisibleRecipes.Clear();
		string searchText = m_SearchBox.GetText();
		searchText.ToLower();

		for (int recipeIndex = 0; recipeIndex < DZR_CR_RecipeConfig.Count(); recipeIndex++)
		{
			DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.GetRecipeAt(recipeIndex);
			if (!recipe || recipe.OperationType != m_OperationType || recipe.CategoryName != m_SelectedCategory)
				continue;

			string searchTarget = recipe.RecipeName + " " + recipe.Id;
			searchTarget.ToLower();
			if (searchText != "" && searchTarget.IndexOf(searchText) == -1)
				continue;

			ButtonWidget recipeButton = CreateRow(m_RecipeRows, recipe.RecipeName);
			if (recipeButton)
			{
				m_RecipeButtons.Insert(recipeButton);
				m_VisibleRecipes.Insert(recipe);
			}
		}

		if (m_VisibleRecipes.Count() == 0)
		{
			ClearRecipePreview();
			m_SelectedRecipeId = "";
			m_Details.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_NO_MATCHES"));
		}
		else
		{
			int selectedIndex = -1;
			for (int visibleIndex = 0; visibleIndex < m_VisibleRecipes.Count(); visibleIndex++)
			{
				if (m_VisibleRecipes.Get(visibleIndex).Id == m_SelectedRecipeId)
				{
					selectedIndex = visibleIndex;
					break;
				}
			}
			if (selectedIndex == -1)
			{
				selectedIndex = 0;
				m_SelectedRecipeId = m_VisibleRecipes.Get(0).Id;
			}
			ShowSelectedRecipe();
		}
		UpdateStartButton();
	}

	protected void ShowSelectedRecipe()
	{
		DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.FindRecipe(m_SelectedRecipeId);
		if (!recipe || !m_Details || !m_PreviewImage)
			return;

		bool previewLoaded = false;
		if (recipe.PreviewImage != "")
		{
			previewLoaded = m_PreviewImage.LoadImageFile(0, recipe.PreviewImage);
			if (!previewLoaded)
				Print("[DZR_CR] ERROR: Could not load preview image for recipe " + recipe.Id + ": " + recipe.PreviewImage);
		}
		m_PreviewImage.Show(previewLoaded);
		if (previewLoaded)
		{
			m_Details.SetPos(0.55, 0.36);
			m_Details.SetSize(0.42, 0.39);
		}
		else
		{
			m_Details.SetPos(0.55, 0.2);
			m_Details.SetSize(0.42, 0.55);
		}

		string details = recipe.RecipeName + "\n\n";
		if (recipe.OperationType == "Recycling")
			details += Widget.TranslateString("#STR_DZR_CR_MENU_RECYCLING") + "\n";
		else
			details += Widget.TranslateString("#STR_DZR_CR_MENU_CRAFT") + "\n";
		details += Widget.TranslateString("#STR_DZR_CR_MENU_DURATION") + ": " + recipe.DurationSeconds.ToString() + " s\n\n";
		details += Widget.TranslateString("#STR_DZR_CR_MENU_MATERIALS") + ":\n";
		foreach (DZR_CR_RecipeComponent component : recipe.CraftComponents)
		{
			if (component.Destroy)
				details += "- " + component.Amount.ToString() + " x " + ItemDisplayName(component.Classname) + " (" + Widget.TranslateString("#STR_DZR_CR_MENU_CONSUMED") + ")\n";
			else
				details += "- " + component.Amount.ToString() + " x " + ItemDisplayName(component.Classname) + "\n";
		}

		if (recipe.ToolAttachmentsNeed && recipe.ToolAttachmentsNeed.Count() > 0)
		{
			details += "\n" + Widget.TranslateString("#STR_DZR_CR_MENU_TOOLS") + ":\n";
			foreach (DZR_CR_RecipeTool tool : recipe.ToolAttachmentsNeed)
				details += "- " + tool.Amount.ToString() + " x " + ItemDisplayName(tool.Classname) + ", " + Widget.TranslateString("#STR_DZR_CR_MENU_WEAR") + " " + tool.WearHP.ToString() + " HP\n";
		}

		if (recipe.AttachmentsNeed && recipe.AttachmentsNeed.Count() > 0)
		{
			details += "\n" + Widget.TranslateString("#STR_DZR_CR_MENU_ATTACHMENTS") + ":\n";
			foreach (string requiredAttachment : recipe.AttachmentsNeed)
				details += "- " + ItemDisplayName(requiredAttachment) + "\n";
		}

		details += "\n" + Widget.TranslateString("#STR_DZR_CR_MENU_RESULTS") + ":\n";
		if (recipe.Results && recipe.Results.Count() > 0)
		{
			foreach (DZR_CR_RecipeResult result : recipe.Results)
				details += "- " + result.Amount.ToString() + " x " + ItemDisplayName(result.Classname) + "\n";
		}
		else
			details += "- " + recipe.ResultCount.ToString() + " x " + ItemDisplayName(recipe.Result) + "\n";

		m_Details.SetText(details);
		UpdateStartButton();
	}

	protected void ClearRecipePreview()
	{
		if (m_PreviewImage)
			m_PreviewImage.Show(false);
		if (m_Details)
		{
			m_Details.SetPos(0.55, 0.2);
			m_Details.SetSize(0.42, 0.55);
		}
	}

	protected void StartSelectedRecipe()
	{
		if (!m_Workbench || m_SelectedRecipeId == "" || m_Workbench.IsBusy())
			return;
		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (!player)
			return;

		ScriptRPC rpc = new ScriptRPC;
		rpc.Write(m_Workbench);
		rpc.Write(m_SelectedRecipeId);
		rpc.Send(player, DZR_CR_RecipeConfig.START_RPC, true, null);
		m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_CHECKING"));
		m_StartButton.Enable(false);
	}

	protected void UpdateStartButton()
	{
		if (!m_StartButton)
			return;
		DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.FindRecipe(m_SelectedRecipeId);
		bool canStart = recipe && (recipe.OperationType == "Crafting" || recipe.OperationType == "Recycling") && m_Workbench && !m_Workbench.IsBusy() && !m_ProgressActive;
		m_StartButton.Enable(canStart);
	}

	protected void UpdateProgress()
	{
		if (!m_ProgressActive || !m_Progress)
			return;

		int elapsedMs = GetGame().GetTime() - m_ProgressStartTime;
		float progress = (elapsedMs * 100.0) / m_ProgressDurationMs;
		if (progress >= 100)
			progress = 99;
		m_Progress.SetCurrent(progress);
	}

	protected ButtonWidget CreateRow(Widget parent, string label)
	{
		Widget row = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/workbench_menu_row.layout", parent);
		ButtonWidget button = ButtonWidget.Cast(row);
		if (button)
			button.SetText(label);
		return button;
	}

	protected void ClearRows(Widget parent, array<Widget> rows)
	{
		foreach (Widget row : rows)
		{
			if (row && parent)
				parent.RemoveChild(row);
		}
		rows.Clear();
	}

	protected string ItemDisplayName(string className)
	{
		string displayName;
		if (!GetGame().ConfigGetText("CfgVehicles " + className + " displayName", displayName) && !GetGame().ConfigGetText("CfgWeapons " + className + " displayName", displayName) && !GetGame().ConfigGetText("CfgMagazines " + className + " displayName", displayName))
			return className;
		return Widget.TranslateString(displayName);
	}
}
