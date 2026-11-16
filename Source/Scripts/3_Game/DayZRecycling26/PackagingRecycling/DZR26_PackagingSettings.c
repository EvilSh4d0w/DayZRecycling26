class DZR26_PackagingSettings
{
	int ConfigVersion = 1;
	bool Enabled = false;
	bool Vanilla_rezepte = true;
	bool CookZ_rezepte = true;
	bool WearEnabled = true;

	string LardClass = "Lard";
	string GutsClass = "Guts";
	string SmallGutsClass = "SmallGuts";
	string LimeClass = "GardenLime";

	// Werkzeug-Verschleiß in HP-Punkten
	float CrowbarWear = 15;
	float CrowbarBarrelWear = 25;
	float BroomWear = 1;
	float BroomBarrelWear = 1;
	float BroomBirchWear = 1;
	float BroomBirchBarrelWear = 1;
	int BroomActionDurationSeconds = 180;

	bool Validate(out string errorMessage)
	{
		if (ConfigVersion != 1)
		{
			errorMessage = "Unsupported ConfigVersion; expected 1.";
			return false;
		}

		if (!IsConfiguredClass(LardClass) || !IsConfiguredClass(GutsClass) || !IsConfiguredClass(SmallGutsClass) || !IsConfiguredClass(LimeClass))
		{
			errorMessage = "A configured ingredient or output class does not exist in CfgVehicles.";
			return false;
		}

		if (!IsConfiguredClass("CookZ_EmptyCan") || !IsConfiguredClass("CookZ_EmptyBox"))
		{
			errorMessage = "CookZ is required for packaging recycling and its empty can and box classes must be available.";
			return false;
		}

		if (!(CrowbarWear >= 0) || !(CrowbarBarrelWear >= 0) || !(BroomWear >= 0) || !(BroomBarrelWear >= 0) || !(BroomBirchWear >= 0) || !(BroomBirchBarrelWear >= 0) || 
			CrowbarWear > 100000 || CrowbarBarrelWear > 100000 || BroomWear > 100000 || BroomBarrelWear > 100000 || BroomBirchWear > 100000 || BroomBirchBarrelWear > 100000 || 
			BroomActionDurationSeconds < 1 || BroomActionDurationSeconds > 3600)
		{
			errorMessage = "Packaging recycling wear or action duration settings are outside their supported range.";
			return false;
		}

		errorMessage = "";
		return true;
	}

	protected bool IsConfiguredClass(string className)
	{
		return className != "" && GetGame().ConfigIsExisting("CfgVehicles " + className);
	}
}

class DZR26_PackagingConfig
{
	static const string CONFIG_PATH = "$profile:DayZRecycling26\\PackagingRecycling.json";
	static const int SYNC_RPC = 193260102;
	protected static ref DZR26_PackagingSettings s_Settings;
	protected static ref array<string> s_InputClasses;
	protected static ref array<string> s_OutputClasses;
	protected static bool s_Loaded;

	static DZR26_PackagingSettings GetSettings()
	{
		if (!s_Settings)
			s_Settings = new DZR26_PackagingSettings();

		return s_Settings;
	}

	static bool IsOperational()
	{
		return s_Loaded && GetSettings().Enabled && s_InputClasses && s_InputClasses.Count() > 0;
	}

	static int GetInputIndex(string itemClass)
	{
		if (!s_InputClasses)
			return -1;

		return s_InputClasses.Find(itemClass);
	}

	static string GetOutputClass(int inputIndex)
	{
		if (!s_OutputClasses || inputIndex < 0 || inputIndex >= s_OutputClasses.Count())
			return "";

		return s_OutputClasses[inputIndex];
	}

	static void ResetClient()
	{
		s_Loaded = false;
		s_Settings = null;
		s_InputClasses = null;
		s_OutputClasses = null;
	}

	static bool SerializeForClient(out string data, out string errorMessage)
	{
		if (!s_Loaded || !s_Settings)
		{
			errorMessage = "The server packaging recycling configuration has not been loaded.";
			return false;
		}

		return JsonFileLoader<DZR26_PackagingSettings>.MakeData(s_Settings, data, errorMessage, false);
	}

	static bool ApplyServerSettings(string data, out string errorMessage)
	{
		ResetClient();
		DZR26_PackagingSettings settings = new DZR26_PackagingSettings();
		if (!JsonFileLoader<DZR26_PackagingSettings>.LoadData(data, settings, errorMessage))
			return false;

		if (settings.Enabled && !settings.Validate(errorMessage))
			return false;

		ref array<string> inputClasses = new array<string>();
		ref array<string> outputClasses = new array<string>();
		if (settings.Enabled && settings.Vanilla_rezepte)
		{
			if (!DZR26_VanillaPackagingRecipe.Load(inputClasses, outputClasses, errorMessage))
				return false;
		}
		if (settings.Enabled && settings.CookZ_rezepte)
		{
			if (!DZR26_CookZPackagingRecipe.Load(inputClasses, outputClasses, errorMessage))
				return false;
		}

		s_Settings = settings;
		s_InputClasses = inputClasses;
		s_OutputClasses = outputClasses;
		s_Loaded = true;
		errorMessage = "";
		return true;
	}

	static void Load()
	{
		s_Loaded = true;
		s_Settings = new DZR26_PackagingSettings();
		s_InputClasses = new array<string>();
		s_OutputClasses = new array<string>();
		MakeDirectory("$profile:DayZRecycling26");

		if (!FileExist(CONFIG_PATH))
		{
			string saveError;
			if (!JsonFileLoader<DZR26_PackagingSettings>.SaveFile(CONFIG_PATH, s_Settings, saveError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Could not create the default packaging recycling configuration: " + saveError);
				return;
			}

			Print("[DayZRecycling26] Created default packaging recycling configuration at " + CONFIG_PATH);
		}
		else
		{
			string loadError;
			if (!JsonFileLoader<DZR26_PackagingSettings>.LoadFile(CONFIG_PATH, s_Settings, loadError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Packaging recycling disabled because the configuration could not be loaded: " + loadError);
				return;
			}
		}

		string validationError;
		if (s_Settings.Enabled && !s_Settings.Validate(validationError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Packaging recycling disabled because the configuration is invalid: " + validationError);
			return;
		}

		if (!s_Settings.Enabled)
		{
			Print("[DayZRecycling26] Packaging recycling is disabled by configuration.");
			return;
		}

		if (s_Settings.Vanilla_rezepte && !DZR26_VanillaPackagingRecipe.Load(s_InputClasses, s_OutputClasses, validationError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Packaging recycling disabled because the Vanilla recipe is invalid: " + validationError);
			return;
		}
		if (s_Settings.CookZ_rezepte && !DZR26_CookZPackagingRecipe.Load(s_InputClasses, s_OutputClasses, validationError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Packaging recycling disabled because the CookZ recipe is invalid: " + validationError);
			return;
		}
		if (s_InputClasses.Count() == 0)
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Packaging recycling disabled because no recipe list is enabled.");
			return;
		}

		Print("[DayZRecycling26] Packaging recycling loaded with " + s_InputClasses.Count() + " opened packaging classes.");
	}
}
