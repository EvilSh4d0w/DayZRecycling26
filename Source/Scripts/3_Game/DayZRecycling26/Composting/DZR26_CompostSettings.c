class DZR26_CompostSettings
{
	int ConfigVersion = 1;
	bool Enabled = true;
	bool Vanilla_rezepte = true;
	bool CookZ_rezepte = false;
	bool WearEnabled = true;

	string LardClass = "Lard";
	string GutsClass = "Guts";
	string SmallGutsClass = "SmallGuts";
	string BoneClass = "Bone";
	string OutputClass = "GardenLime";

	int BoneStackMaximum = 10;
	int BonePenaltyPercentPerMissing = 1;
	// Food cargo percentage for full yield; composting starts at half this target.
	int MinimumFoodCargoPercent = 95;
	float MinimumLardRatio = 0.25;
	int WaterRequiredMl = 50000;
	int WaterConsumedMl = 50000;
	int WetBaseYieldGrams = 5000;
	int DryBaseYieldGrams = 3750;
	float ShovelWearDry = 15;
	float FieldShovelWearDry = 20;
	float BarrelWearDry = 25;
	float PitchforkWearDry = 1;
	float PitchforkBarrelWearDry = 1;
	float WetWearMultiplier = 0.5;

	bool Validate(out string errorMessage)
	{
		if (ConfigVersion != 1)
		{
			errorMessage = "Unsupported ConfigVersion; expected 1.";
			return false;
		}

		if (!IsConfiguredClass(LardClass) || !IsConfiguredClass(GutsClass) || !IsConfiguredClass(SmallGutsClass) || !IsConfiguredClass(BoneClass) || !IsConfiguredClass(OutputClass))
		{
			errorMessage = "A configured ingredient or output class does not exist in CfgVehicles.";
			return false;
		}

		if (BoneStackMaximum < 1 || BonePenaltyPercentPerMissing < 0 || BonePenaltyPercentPerMissing > 10)
		{
			errorMessage = "BoneStackMaximum or BonePenaltyPercentPerMissing is outside its supported range.";
			return false;
		}

		if (MinimumFoodCargoPercent < 1 || MinimumFoodCargoPercent > 100)
		{
			errorMessage = "MinimumFoodCargoPercent must be between 1 and 100.";
			return false;
		}

		if (MinimumLardRatio <= 0 || MinimumLardRatio > 1)
		{
			errorMessage = "MinimumLardRatio must be greater than 0 and no greater than 1.";
			return false;
		}

		if (WaterRequiredMl <= 0 || WaterConsumedMl <= 0 || WaterConsumedMl > WaterRequiredMl)
		{
			errorMessage = "WaterConsumedMl must be positive and no greater than WaterRequiredMl.";
			return false;
		}

		if (WetBaseYieldGrams <= 0 || WetBaseYieldGrams > 5000 || DryBaseYieldGrams <= 0 || DryBaseYieldGrams > WetBaseYieldGrams)
		{
			errorMessage = "Yield values must be positive and not exceed the GardenLime maximum of 5000 g.";
			return false;
		}

		if (!(ShovelWearDry >= 0) || !(FieldShovelWearDry >= 0) || !(BarrelWearDry >= 0) || !(PitchforkWearDry >= 0) || !(PitchforkBarrelWearDry >= 0) || ShovelWearDry > 100000 || FieldShovelWearDry > 100000 || BarrelWearDry > 100000 || PitchforkWearDry > 100000 || PitchforkBarrelWearDry > 100000 || !(WetWearMultiplier >= 0) || WetWearMultiplier > 1)
		{
			errorMessage = "Wear settings are outside their supported range.";
			return false;
		}

		errorMessage = "";
		return true;
	}

	bool ValidateFoodClasses(array<string> foodClasses, out string errorMessage)
	{
		if (!foodClasses || foodClasses.Count() == 0)
		{
			errorMessage = "An enabled compost recipe contains no food classes.";
			return false;
		}

		array<string> seenClasses = new array<string>();
		foreach (string foodClass : foodClasses)
		{
			if (!IsConfiguredClass(foodClass) || foodClass == LardClass || seenClasses.Find(foodClass) != -1)
			{
				errorMessage = "An enabled compost recipe contains a missing, duplicate, or reserved food class.";
				return false;
			}

			seenClasses.Insert(foodClass);
		}

		errorMessage = "";
		return true;
	}

	protected bool IsConfiguredClass(string className)
	{
		return className != "" && GetGame().ConfigIsExisting("CfgVehicles " + className);
	}
}

class DZR26_CompostConfig
{
	static const string CONFIG_PATH = "$profile:DayZRecycling26\\Composting.json";
	static const int SYNC_RPC = 193260101;
	protected static ref DZR26_CompostSettings s_Settings;
	protected static ref array<string> s_AllowedFoodClasses;
	protected static bool s_Loaded;

	static DZR26_CompostSettings GetSettings()
	{
		if (!s_Settings)
			s_Settings = new DZR26_CompostSettings();

		return s_Settings;
	}

	static bool IsOperational()
	{
		if (!s_Loaded)
			return false;

		return GetSettings().Enabled;
	}

	static bool IsAllowedFoodClass(string itemClass)
	{
		return s_AllowedFoodClasses && s_AllowedFoodClasses.Find(itemClass) != -1;
	}

	static void ResetClient()
	{
		s_Loaded = false;
		s_Settings = null;
		s_AllowedFoodClasses = null;
	}

	static bool SerializeForClient(out string data, out string errorMessage)
	{
		if (!s_Loaded || !s_Settings)
		{
			errorMessage = "The server compost configuration has not been loaded.";
			return false;
		}

		return JsonFileLoader<DZR26_CompostSettings>.MakeData(s_Settings, data, errorMessage, false);
	}

	static bool ApplyServerSettings(string data, out string errorMessage)
	{
		ResetClient();
		DZR26_CompostSettings settings = new DZR26_CompostSettings();
		if (!JsonFileLoader<DZR26_CompostSettings>.LoadData(data, settings, errorMessage))
			return false;

		if (settings.Enabled && !settings.Validate(errorMessage))
			return false;

		ref array<string> allowedFoodClasses = new array<string>();
		if (settings.Enabled && settings.Vanilla_rezepte)
		{
			if (!DZR26_VanillaRezept.Load(allowedFoodClasses, errorMessage) || !settings.ValidateFoodClasses(allowedFoodClasses, errorMessage))
				return false;
		}
		if (settings.Enabled && settings.CookZ_rezepte)
		{
			ref array<string> cookZFoodClasses = new array<string>();
			if (!DZR26_CookZRezepte.Load(cookZFoodClasses, errorMessage) || !settings.ValidateFoodClasses(cookZFoodClasses, errorMessage))
				return false;
			foreach (string cookZFoodClass : cookZFoodClasses)
				allowedFoodClasses.Insert(cookZFoodClass);
		}

		s_Settings = settings;
		s_AllowedFoodClasses = allowedFoodClasses;
		s_Loaded = true;
		errorMessage = "";
		return true;
	}

	static void Load()
	{
		s_Loaded = true;
		s_Settings = new DZR26_CompostSettings();
		s_AllowedFoodClasses = new array<string>();
		MakeDirectory("$profile:DayZRecycling26");

		if (!FileExist(CONFIG_PATH))
		{
			string saveError;
			if (!JsonFileLoader<DZR26_CompostSettings>.SaveFile(CONFIG_PATH, s_Settings, saveError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Could not create the default compost configuration: " + saveError);
				return;
			}

			Print("[DayZRecycling26] Created default compost configuration at " + CONFIG_PATH);
		}
		else
		{
			string loadError;
			if (!JsonFileLoader<DZR26_CompostSettings>.LoadFile(CONFIG_PATH, s_Settings, loadError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Composting disabled because the configuration could not be loaded: " + loadError);
				return;
			}
		}

		string validationError;
		if (!s_Settings.Validate(validationError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Composting disabled because the configuration is invalid: " + validationError);
			return;
		}

		if (!s_Settings.Enabled)
		{
			Print("[DayZRecycling26] Composting is disabled by configuration.");
			return;
		}

		if (s_Settings.Vanilla_rezepte)
		{
			if (!DZR26_VanillaRezept.Load(s_AllowedFoodClasses, validationError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Composting disabled because the Vanilla recipe is invalid: " + validationError);
				return;
			}

			if (!s_Settings.ValidateFoodClasses(s_AllowedFoodClasses, validationError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Composting disabled because the Vanilla recipe is invalid: " + validationError);
				return;
			}

			Print("[DayZRecycling26] Vanilla compost recipe loaded with " + s_AllowedFoodClasses.Count() + " food classes.");
		}
		if (s_Settings.CookZ_rezepte)
		{
			ref array<string> cookZFoodClasses = new array<string>();
			if (!DZR26_CookZRezepte.Load(cookZFoodClasses, validationError) || !s_Settings.ValidateFoodClasses(cookZFoodClasses, validationError))
			{
				s_Settings.Enabled = false;
				Print("[DayZRecycling26] ERROR: Composting disabled because the CookZ recipe is invalid: " + validationError);
				return;
			}
			foreach (string cookZFoodClass : cookZFoodClasses)
				s_AllowedFoodClasses.Insert(cookZFoodClass);
		}
		if (!s_Settings.Vanilla_rezepte && !s_Settings.CookZ_rezepte)
		{
			Print("[DayZRecycling26] No compost recipe modules are enabled; composting actions will not be available.");
		}

		Print("[DayZRecycling26] Compost configuration loaded and validated.");
	}
}
