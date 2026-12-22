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
	protected ScrollWidget m_DetailsScroll;
	protected WrapSpacerWidget m_DetailsRows;
	protected ref array<Widget> m_DetailWidgets;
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
	protected static int s_AvailabilityRequestId;
	protected ref DZR_CR_AvailabilityData m_Availability;
	protected int m_AvailabilityPending;
	protected int m_AvailabilitySentAt;
	protected int m_AvailabilityLastRequestAt;
	protected int m_AvailabilityLength;
	protected string m_AvailabilityBuffer;
	protected string m_AvailabilityLastData;
	protected bool m_AvailabilityRecipesChanged;
	protected bool m_AvailabilityFailureShown;

	void DZR_CR_WorkbenchMenu(DZR_CR_Workbench workbench)
	{
		m_Workbench = workbench;
		m_OperationType = "Crafting";
		m_CategoryButtons = new array<Widget>;
		m_Categories = new array<string>;
		m_RecipeButtons = new array<Widget>;
		m_VisibleRecipes = new array<ref DZR_CR_Recipe>;
		m_DetailWidgets = new array<Widget>;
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
		{
			s_ActiveMenu.ClearAvailability(false);
			s_ActiveMenu.RefreshRecipes();
		}
	}

	static void ReceiveStatus(int status, string message, int durationSeconds)
	{
		if (s_ActiveMenu)
			s_ActiveMenu.OnRecipeStatus(status, message, durationSeconds);
	}

	static void AvailabilityError()
	{
		if (s_ActiveMenu)
			s_ActiveMenu.ClearAvailability(true);
	}

	static void ReceiveAvailability(int requestId, int totalLength, int offset, string chunk)
	{
		if (s_ActiveMenu)
			s_ActiveMenu.OnAvailabilityChunk(requestId, totalLength, offset, chunk);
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
		m_DetailsScroll = ScrollWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_DetailsScroll"));
		m_DetailsRows = WrapSpacerWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_DetailsRows"));
		m_PreviewImage = ImageWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_PreviewImage"));
		m_Status = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_Status"));
		m_Progress = ProgressBarWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_Progress"));

		array<Widget> required = {m_CraftingTab, m_RepairTab, m_RecyclingTab, m_StartButton, m_CloseButton, m_FrameTexture, m_Title, m_SearchLabel, m_CategoryLabel, m_RecipeLabel, m_SearchBox, m_CategoryRows, m_RecipeRows, m_DetailsScroll, m_DetailsRows, m_PreviewImage, m_Status, m_Progress};
		bool widgetsMissing = false;
		foreach (Widget requiredWidget : required)
		{
			if (!requiredWidget)
				widgetsMissing = true;
		}

		if (widgetsMissing)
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
		SetLabel("DZR_CR_CraftingTabLabel", Widget.TranslateString("#STR_DZR_CR_MENU_CRAFT"));
		SetLabel("DZR_CR_RepairTabLabel", Widget.TranslateString("#STR_DZR_CR_MENU_REPAIR_DISABLED"));
		m_RepairTab.Enable(false);
		SetLabel("DZR_CR_RecyclingTabLabel", Widget.TranslateString("#STR_DZR_CR_MENU_RECYCLING"));
		SetLabel("DZR_CR_StartButtonLabel", Widget.TranslateString("#STR_DZR_CR_MENU_START"));
		SetLabel("DZR_CR_CloseButtonLabel", Widget.TranslateString("#STR_DZR_CR_MENU_CLOSE"));
		SetButtonState("DZR_CR_CloseButton", true);
		m_Title.SetColor(ARGB(255, 225, 228, 240));
		m_SearchLabel.SetColor(ARGB(255, 200, 200, 200));
		m_CategoryLabel.SetColor(ARGB(255, 225, 228, 240));
		m_RecipeLabel.SetColor(ARGB(255, 225, 228, 240));
		m_Status.SetColor(ARGB(255, 170, 170, 170));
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
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(UpdateAvailability, 500, true);
	}

	override void OnHide()
	{
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).Remove(UpdateProgress);
		GetGame().GetCallQueue(CALL_CATEGORY_GUI).Remove(UpdateAvailability);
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
			ClearAvailability(false);
			m_OperationType = "Crafting";
			m_SelectedCategory = "";
			RefreshRecipes();
			return true;
		}
		if (w == m_RecyclingTab)
		{
			ClearAvailability(false);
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

		Widget owner = w.GetParent();
		int categoryIndex = m_CategoryButtons.Find(owner);
		if (categoryIndex != -1)
		{
			ClearAvailability(false);
			m_SelectedCategory = m_Categories.Get(categoryIndex);
			m_SelectedRecipeId = "";
			RefreshRecipeRows();
			return true;
		}

		int recipeIndex = m_RecipeButtons.Find(owner);
		if (recipeIndex != -1)
		{
			DZR_CR_Recipe selectedRecipe = m_VisibleRecipes.Get(recipeIndex);
			if (selectedRecipe)
			{
				ClearAvailability(false);
				m_SelectedRecipeId = selectedRecipe.Id;
				ShowSelectedRecipe();
				UpdateSelection();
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
		m_AvailabilityFailureShown = false;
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
			Widget categoryButton = CreateRow(m_CategoryRows, categoryName);
			if (categoryButton)
				m_CategoryButtons.Insert(categoryButton);
		}

		if (m_Categories.Count() == 0)
		{
			ClearRecipePreview();
			m_SelectedCategory = "";
			m_SelectedRecipeId = "";
			SetDetailsMessage(Widget.TranslateString("#STR_DZR_CR_MENU_NO_RECIPES"));
			m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_NO_RECIPES"));
			ClearRows(m_RecipeRows, m_RecipeButtons);
			m_VisibleRecipes.Clear();
			UpdateStartButton();
			UpdateSelection();
			return;
		}

		if (m_Categories.Find(m_SelectedCategory) == -1)
			m_SelectedCategory = m_Categories.Get(0);
		if (m_AvailabilityRecipesChanged)
			m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_AVAILABILITY_REOPEN"));
		else if (!m_ProgressActive)
		{
			m_Status.SetText("");
			m_AvailabilityFailureShown = false;
		}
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

			Widget recipeButton = CreateRow(m_RecipeRows, recipe.RecipeName);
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
			SetDetailsMessage(Widget.TranslateString("#STR_DZR_CR_MENU_NO_MATCHES"));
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
				ClearAvailability(false);
				selectedIndex = 0;
				m_SelectedRecipeId = m_VisibleRecipes.Get(0).Id;
			}
			ShowSelectedRecipe();
		}
		UpdateStartButton();
		UpdateSelection();
	}

	protected void ShowSelectedRecipe()
	{
		DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.FindRecipe(m_SelectedRecipeId);
		if (!recipe || !m_DetailsRows || !m_PreviewImage)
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
			m_DetailsScroll.SetPos(0.58, 0.41);
			m_DetailsScroll.SetSize(0.385, 0.43);
		}
		else
		{
			m_DetailsScroll.SetPos(0.58, 0.23);
			m_DetailsScroll.SetSize(0.385, 0.61);
		}

		ClearDetails();
		AddDetail(recipe.RecipeName, ARGB(255, 235, 238, 250), 28);
		if (recipe.OperationType == "Recycling")
			AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_RECYCLING"), ARGB(255, 225, 228, 240), 22);
		else
			AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_CRAFT"), ARGB(255, 225, 228, 240), 22);
		AddDetail("", 0, 14);
		AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_DURATION") + ":", ARGB(255, 150, 150, 150), 18);
		AddDetail(recipe.DurationSeconds.ToString() + " s", ARGB(255, 225, 225, 225), 20);
		AddDetail("", 0, 14);
		AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_MATERIALS") + ":", ARGB(255, 150, 150, 150), 18);
		DZR_CR_RecipeAvailability selectedState = FindAvailability(recipe.Id);
		int componentIndex;
		foreach (DZR_CR_RecipeComponent component : recipe.CraftComponents)
		{
			AddRequirement(ItemDisplayName(component.Classname), component.Amount, selectedState, 0, componentIndex);
			componentIndex++;
		}

		if (recipe.ToolAttachmentsNeed && recipe.ToolAttachmentsNeed.Count() > 0)
		{
			AddDetail("", 0, 14);
			AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_TOOLS") + ":", ARGB(255, 150, 150, 150), 18);
			int toolIndex;
			foreach (DZR_CR_RecipeTool tool : recipe.ToolAttachmentsNeed)
			{
				AddRequirement(ItemDisplayName(tool.Classname), tool.Amount, selectedState, 1, toolIndex);
				toolIndex++;
			}
		}

		if (recipe.AttachmentsNeed && recipe.AttachmentsNeed.Count() > 0)
		{
			AddDetail("", 0, 14);
			AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_ATTACHMENTS") + ":", ARGB(255, 150, 150, 150), 18);
			int attachmentIndex;
			foreach (string requiredAttachment : recipe.AttachmentsNeed)
			{
				AddRequirement(ItemDisplayName(requiredAttachment), 1, selectedState, 2, attachmentIndex);
				attachmentIndex++;
			}
		}

		AddDetail("", 0, 14);
		AddDetail(Widget.TranslateString("#STR_DZR_CR_MENU_RESULTS") + ":", ARGB(255, 150, 150, 150), 18);
		if (recipe.Results && recipe.Results.Count() > 0)
		{
			foreach (DZR_CR_RecipeResult result : recipe.Results)
				AddDetail(result.Amount.ToString() + " x " + ItemDisplayName(result.Classname), ARGB(255, 225, 225, 225), 20);
		}
		else
			AddDetail(recipe.ResultCount.ToString() + " x " + ItemDisplayName(recipe.Result), ARGB(255, 225, 225, 225), 20);

		UpdateStartButton();
	}

	protected void AddRequirement(string name, int required, DZR_CR_RecipeAvailability state, int kind, int index)
	{
		array<int> counts;
		if (state && m_Availability && m_Availability.SelectedId == m_SelectedRecipeId)
		{
			if (kind == 0)
				counts = state.Materials;
			else if (kind == 1)
				counts = state.Tools;
			else
				counts = state.Attachments;
		}
		string amountText = "?";
		int countColor = ARGB(255, 170, 170, 170);
		int nameColor = countColor;
		if (counts && index >= 0 && index < counts.Count() && counts.Get(index) >= 0)
		{
			int amount = counts.Get(index);
			amountText = amount.ToString();
			countColor = ARGB(255, 230, 120, 120);
			nameColor = countColor;
			if (amount >= required)
			{
				countColor = ARGB(255, 130, 220, 140);
				nameColor = ARGB(255, 225, 225, 225);
			}
		}
		Widget row = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/workbench_menu_requirement.layout", m_DetailsRows);
		if (!row)
		{
			Error("[DZR_CR] Could not create a workbench requirement row.");
			return;
		}
		TextWidget countLabel = TextWidget.Cast(row.FindAnyWidget("DZR_CR_RequirementCount"));
		TextWidget nameLabel = TextWidget.Cast(row.FindAnyWidget("DZR_CR_RequirementName"));
		if (!countLabel || !nameLabel)
		{
			row.Unlink();
			Error("[DZR_CR] The workbench requirement layout is missing a label.");
			return;
		}
		countLabel.SetText(amountText + "/" + required.ToString());
		countLabel.SetColor(countColor);
		nameLabel.SetText(name);
		nameLabel.SetColor(nameColor);
		m_DetailWidgets.Insert(row);
	}

	protected void ClearRecipePreview()
	{
		if (m_PreviewImage)
			m_PreviewImage.Show(false);
		if (m_DetailsScroll)
		{
			m_DetailsScroll.SetPos(0.58, 0.23);
			m_DetailsScroll.SetSize(0.385, 0.61);
		}
	}

	protected void ClearDetails()
	{
		foreach (Widget detail : m_DetailWidgets)
		{
			if (detail)
				detail.Unlink();
		}
		m_DetailWidgets.Clear();
	}

	protected void AddDetail(string text, int color, int textSize)
	{
		Widget row = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/workbench_menu_detail.layout", m_DetailsRows);
		TextWidget label = TextWidget.Cast(row);
		if (!label)
			return;
		label.SetText(text);
		label.SetColor(color);
		label.SetTextExactSize(textSize);
		m_DetailWidgets.Insert(row);
	}

	protected void SetDetailsMessage(string text)
	{
		ClearDetails();
		AddDetail(text, ARGB(255, 225, 225, 225), 20);
	}

	protected void SetLabel(string widgetName, string text)
	{
		TextWidget label = TextWidget.Cast(layoutRoot.FindAnyWidget(widgetName));
		if (label)
			label.SetText(text);
	}

	protected void SetButtonState(string buttonName, bool enabled)
	{
		Widget border = layoutRoot.FindAnyWidget(buttonName + "Border");
		TextWidget label = TextWidget.Cast(layoutRoot.FindAnyWidget(buttonName + "Label"));
		if (border)
		{
			if (enabled)
				border.SetColor(ARGB(255, 110, 110, 110));
			else
				border.SetColor(ARGB(255, 60, 60, 60));
		}
		if (label)
		{
			if (enabled)
				label.SetColor(ARGB(255, 235, 235, 235));
			else
				label.SetColor(ARGB(255, 110, 110, 110));
		}
	}

	protected void SetTabState(string tabName, bool active, bool enabled)
	{
		Widget border = layoutRoot.FindAnyWidget("DZR_CR_" + tabName + "TabBorder");
		TextWidget label = TextWidget.Cast(layoutRoot.FindAnyWidget("DZR_CR_" + tabName + "TabLabel"));
		if (!border || !label)
			return;
		if (active)
		{
			border.SetColor(ARGB(255, 235, 150, 40));
			label.SetColor(ARGB(255, 245, 170, 50));
		}
		else if (enabled)
		{
			border.SetColor(ARGB(255, 75, 75, 75));
			label.SetColor(ARGB(255, 215, 215, 215));
		}
		else
		{
			border.SetColor(ARGB(255, 50, 50, 50));
			label.SetColor(ARGB(255, 100, 100, 100));
		}
	}

	protected void SetRowSelected(Widget row, bool selected)
	{
		Widget background = row.FindAnyWidget("DZR_CR_RowBg");
		Widget bar = row.FindAnyWidget("DZR_CR_RowBar");
		TextWidget label = TextWidget.Cast(row.FindAnyWidget("DZR_CR_RowLabel"));
		if (background)
			background.Show(selected);
		if (bar)
			bar.Show(selected);
		if (label)
		{
			if (selected)
				label.SetColor(ARGB(255, 245, 170, 50));
			else
				label.SetColor(ARGB(255, 225, 225, 225));
		}
	}

	protected void UpdateSelection()
	{
		for (int categoryIndex = 0; categoryIndex < m_CategoryButtons.Count(); categoryIndex++)
			SetRowSelected(m_CategoryButtons.Get(categoryIndex), m_Categories.Get(categoryIndex) == m_SelectedCategory);
		for (int recipeIndex = 0; recipeIndex < m_RecipeButtons.Count(); recipeIndex++)
		{
			Widget recipeRow = m_RecipeButtons.Get(recipeIndex);
			DZR_CR_Recipe recipe = m_VisibleRecipes.Get(recipeIndex);
			SetRowSelected(recipeRow, recipe.Id == m_SelectedRecipeId);
			TextWidget recipeLabel = TextWidget.Cast(recipeRow.FindAnyWidget("DZR_CR_RowLabel"));
			DZR_CR_RecipeAvailability state = FindAvailability(recipe.Id);
			if (recipeLabel)
			{
				if (!state)
					recipeLabel.SetColor(ARGB(255, 160, 160, 160));
				else if (state.CanCraft)
					recipeLabel.SetColor(ARGB(255, 245, 245, 245));
				else
					recipeLabel.SetColor(ARGB(255, 195, 130, 230));
			}
		}
		SetTabState("Crafting", m_OperationType == "Crafting", true);
		SetTabState("Recycling", m_OperationType == "Recycling", true);
		SetTabState("Repair", false, false);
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
		SetButtonState("DZR_CR_StartButton", false);
	}

	protected void UpdateStartButton()
	{
		if (!m_StartButton)
			return;
		DZR_CR_Recipe recipe = DZR_CR_RecipeConfig.FindRecipe(m_SelectedRecipeId);
		bool canStart = recipe && (recipe.OperationType == "Crafting" || recipe.OperationType == "Recycling") && m_Workbench && !m_Workbench.IsBusy() && !m_ProgressActive;
		m_StartButton.Enable(canStart);
		SetButtonState("DZR_CR_StartButton", canStart);
	}

	protected DZR_CR_RecipeAvailability FindAvailability(string id)
	{
		if (!m_Availability || !m_Availability.Recipes)
			return null;
		foreach (DZR_CR_RecipeAvailability state : m_Availability.Recipes)
		{
			if (state && state.Id == id)
				return state;
		}
		return null;
	}

	protected void ClearAvailability(bool failed)
	{
		m_Availability = null;
		m_AvailabilityPending = 0;
		m_AvailabilityBuffer = "";
		m_AvailabilityLength = 0;
		m_AvailabilityLastData = "";
		if (failed)
		{
			Print("[DZR_CR] ERROR: Workbench availability could not be updated.");
			if (m_Status && !m_ProgressActive)
			{
				m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_AVAILABILITY_ERROR"));
				m_AvailabilityFailureShown = true;
			}
			if (m_DetailsRows && m_PreviewImage)
				ShowSelectedRecipe();
			if (m_RecipeButtons)
				UpdateSelection();
		}
	}

	protected void UpdateAvailability()
	{
		if (!m_Workbench || m_AvailabilityRecipesChanged || !DZR_CR_RecipeConfig.IsLoaded() || m_SelectedCategory == "" || m_SelectedRecipeId == "")
			return;
		int now = GetGame().GetTime();
		if (m_AvailabilityPending != 0)
		{
			if (now - m_AvailabilitySentAt > 8000)
				ClearAvailability(true);
			else
				return;
		}
		if (m_AvailabilityLastRequestAt != 0 && now - m_AvailabilityLastRequestAt < 3000)
			return;
		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (!player)
			return;
		s_AvailabilityRequestId++;
		if (s_AvailabilityRequestId < 1)
			s_AvailabilityRequestId = 1;
		ScriptRPC rpc = new ScriptRPC;
		if (!rpc.Write(m_Workbench) || !rpc.Write(s_AvailabilityRequestId) || !rpc.Write(m_SelectedCategory) || !rpc.Write(m_OperationType) || !rpc.Write(m_SelectedRecipeId))
		{
			ClearAvailability(true);
			m_AvailabilityLastRequestAt = now;
			return;
		}
		m_AvailabilityPending = s_AvailabilityRequestId;
		m_AvailabilitySentAt = now;
		m_AvailabilityLastRequestAt = now;
		m_AvailabilityBuffer = "";
		m_AvailabilityLength = 0;
		rpc.Send(player, DZR_CR_RecipeConfig.AVAILABILITY_REQUEST_RPC, true, null);
	}

	protected void OnAvailabilityChunk(int requestId, int totalLength, int offset, string chunk)
	{
		if (requestId != m_AvailabilityPending || requestId < 1)
			return;
		if (totalLength < 1 || totalLength > DZR_CR_RecipeSync.MAX_DATA_SIZE || offset < 0 || offset >= totalLength || chunk.Length() < 1 || chunk.Length() > DZR_CR_RecipeSync.CHUNK_SIZE || chunk.Length() > totalLength - offset || offset != m_AvailabilityBuffer.Length())
		{
			ClearAvailability(true);
			return;
		}
		if (offset == 0)
			m_AvailabilityLength = totalLength;
		if (totalLength != m_AvailabilityLength)
		{
			ClearAvailability(true);
			return;
		}
		m_AvailabilityBuffer += chunk;
		if (m_AvailabilityBuffer.Length() != totalLength)
			return;

		DZR_CR_AvailabilityData snapshot = new DZR_CR_AvailabilityData;
		string errorMessage;
		if (!JsonFileLoader<DZR_CR_AvailabilityData>.LoadData(m_AvailabilityBuffer, snapshot, errorMessage) || !snapshot || !snapshot.Recipes || snapshot.RequestId != requestId || snapshot.Category != m_SelectedCategory || snapshot.Operation != m_OperationType || snapshot.SelectedId != m_SelectedRecipeId)
		{
			Print("[DZR_CR] ERROR: Invalid workbench availability data: " + errorMessage);
			ClearAvailability(true);
			return;
		}
		if (snapshot.Revision != DZR_CR_RecipeConfig.GetRevision())
		{
			ClearAvailability(false);
			m_AvailabilityRecipesChanged = true;
			m_Status.SetText(Widget.TranslateString("#STR_DZR_CR_MENU_AVAILABILITY_REOPEN"));
			ShowSelectedRecipe();
			UpdateSelection();
			return;
		}
		m_AvailabilityPending = 0;
		m_AvailabilityBuffer = "";
		m_AvailabilityLength = 0;
		string fingerprint = snapshot.Category + "|" + snapshot.Operation + "|" + snapshot.SelectedId;
		foreach (DZR_CR_RecipeAvailability state : snapshot.Recipes)
		{
			if (!state || !state.Materials || !state.Tools || !state.Attachments)
			{
				ClearAvailability(true);
				return;
			}
			fingerprint += "|" + state.Id;
			if (state.CanCraft)
				fingerprint += ":1";
			else
				fingerprint += ":0";
			foreach (int material : state.Materials)
				fingerprint += ":" + material.ToString();
			foreach (int tool : state.Tools)
				fingerprint += ":" + tool.ToString();
			foreach (int attachment : state.Attachments)
				fingerprint += ":" + attachment.ToString();
		}
		m_Availability = snapshot;
		if (m_Status && m_AvailabilityFailureShown)
		{
			m_Status.SetText("");
			m_AvailabilityFailureShown = false;
		}
		if (fingerprint != m_AvailabilityLastData)
		{
			m_AvailabilityLastData = fingerprint;
			ShowSelectedRecipe();
			UpdateSelection();
		}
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

	protected Widget CreateRow(Widget parent, string label)
	{
		Widget row = GetGame().GetWorkspace().CreateWidgets("DayZRecycling26/DZR_CR/data/gui/workbench_menu_row.layout", parent);
		if (!row)
			return null;
		TextWidget rowLabel = TextWidget.Cast(row.FindAnyWidget("DZR_CR_RowLabel"));
		if (rowLabel)
			rowLabel.SetText(label);
		return row;
	}

	protected void ClearRows(Widget parent, array<Widget> rows)
	{
		foreach (Widget row : rows)
		{
			if (row)
				row.Unlink();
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
