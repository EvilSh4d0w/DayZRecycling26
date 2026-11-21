class DZR26_CompostSettingsV1
{
	int ConfigVersion = 1;
	float BarrelWearDry = 25;
	float WetWearMultiplier = 0.5;

	bool ValidateWear(out string errorMessage)
	{
		if (ConfigVersion != 1 || !(BarrelWearDry >= 0) || BarrelWearDry > 100000 || !(WetWearMultiplier >= 0) || WetWearMultiplier > 1)
		{
			errorMessage = "Legacy wear settings are outside their supported range.";
			return false;
		}

		errorMessage = "";
		return true;
	}
}

class DZR26_CompostSettings
{
	static const string LARD_CLASS = "Lard";
	static const string GUTS_CLASS = "Guts";
	static const string SMALL_GUTS_CLASS = "SmallGuts";
	static const string BONE_CLASS = "Bone";
	static const string OUTPUT_CLASS = "GardenLime";
	static const int BONE_STACK_MAXIMUM = 10;
	static const int BONE_PENALTY_PERCENT_PER_MISSING = 1;
	static const int MINIMUM_FOOD_CARGO_PERCENT = 95;
	static const float MINIMUM_LARD_RATIO = 0.25;
	static const int WET_BASE_YIELD_GRAMS = 5000;
	static const int DRY_BASE_YIELD_GRAMS = 3750;

	int ConfigVersion = 4;
	bool Enabled = true;
	bool Vanilla_rezepte = true;
	bool CookZ_rezepte = false;
	bool WearEnabled = true;

	int WaterRequiredMl = 50000;
	int WaterConsumedMl = 50000;
	// Wear values are absolute HP points.
	float ShovelWearDry = 20;
	float ShovelWearWet = 10;
	float FieldShovelWearDry = 30;
	float FieldShovelWearWet = 15;
	float PitchforkWearDry = 5;
	float PitchforkWearWet = 2;
	float ShovelBarrelWearDry = 25;
	float ShovelBarrelWearWet = 12;
	float FieldShovelBarrelWearDry = 25;
	float FieldShovelBarrelWearWet = 12;
	float PitchforkBarrelWearDry = 5;
	float PitchforkBarrelWearWet = 2;

	bool Validate(out string errorMessage)
	{
		if (ConfigVersion != 4)
		{
			errorMessage = "Unsupported ConfigVersion; expected 4.";
			return false;
		}

		if (!IsConfiguredClass(LARD_CLASS) || !IsConfiguredClass(GUTS_CLASS) || !IsConfiguredClass(SMALL_GUTS_CLASS) || !IsConfiguredClass(BONE_CLASS) || !IsConfiguredClass(OUTPUT_CLASS))
		{
			errorMessage = "A hardcoded compost ingredient or output class does not exist in CfgVehicles.";
			return false;
		}

		if (BONE_STACK_MAXIMUM < 1 || BONE_PENALTY_PERCENT_PER_MISSING < 0 || BONE_PENALTY_PERCENT_PER_MISSING > 10)
		{
			errorMessage = "Hardcoded bone stack or penalty values are outside their supported range.";
			return false;
		}

		if (MINIMUM_FOOD_CARGO_PERCENT < 1 || MINIMUM_FOOD_CARGO_PERCENT > 100)
		{
			errorMessage = "Hardcoded minimum food cargo percent is outside its supported range.";
			return false;
		}

		if (MINIMUM_LARD_RATIO <= 0 || MINIMUM_LARD_RATIO > 1)
		{
			errorMessage = "Hardcoded minimum lard ratio is outside its supported range.";
			return false;
		}

		if (WET_BASE_YIELD_GRAMS <= 0 || WET_BASE_YIELD_GRAMS > 5000 || DRY_BASE_YIELD_GRAMS <= 0 || DRY_BASE_YIELD_GRAMS > WET_BASE_YIELD_GRAMS)
		{
			errorMessage = "Hardcoded yield values must be positive and not exceed the GardenLime maximum of 5000 g.";
			return false;
		}

		if (WaterRequiredMl <= 0 || WaterConsumedMl <= 0 || WaterConsumedMl > WaterRequiredMl)
		{
			errorMessage = "WaterConsumedMl must be positive and no greater than WaterRequiredMl.";
			return false;
		}

		bool invalidToolWearLower = !(ShovelWearDry >= 0) || !(ShovelWearWet >= 0) || !(FieldShovelWearDry >= 0) || !(FieldShovelWearWet >= 0) || !(PitchforkWearDry >= 0) || !(PitchforkWearWet >= 0);
		bool invalidBarrelWearLower = !(ShovelBarrelWearDry >= 0) || !(ShovelBarrelWearWet >= 0) || !(FieldShovelBarrelWearDry >= 0) || !(FieldShovelBarrelWearWet >= 0) || !(PitchforkBarrelWearDry >= 0) || !(PitchforkBarrelWearWet >= 0);
		bool invalidToolWearUpper = ShovelWearDry > 100000 || ShovelWearWet > 100000 || FieldShovelWearDry > 100000 || FieldShovelWearWet > 100000 || PitchforkWearDry > 100000 || PitchforkWearWet > 100000;
		bool invalidBarrelWearUpper = ShovelBarrelWearDry > 100000 || ShovelBarrelWearWet > 100000 || FieldShovelBarrelWearDry > 100000 || FieldShovelBarrelWearWet > 100000 || PitchforkBarrelWearDry > 100000 || PitchforkBarrelWearWet > 100000;
		if (invalidToolWearLower || invalidBarrelWearLower || invalidToolWearUpper || invalidBarrelWearUpper)
		{
			errorMessage = "Wear settings must be between 0 and 100000 HP.";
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
			if (!IsConfiguredClass(foodClass) || foodClass == LARD_CLASS || seenClasses.Find(foodClass) != -1)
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

		if (settings.ConfigVersion == 1)
		{
			DZR26_CompostSettingsV1 legacySettings = new DZR26_CompostSettingsV1();
			if (!JsonFileLoader<DZR26_CompostSettingsV1>.LoadData(data, legacySettings, errorMessage) || !MigrateLegacyWear(settings, legacySettings, errorMessage))
				return false;
		}
		else if (settings.ConfigVersion == 2 || settings.ConfigVersion == 3)
		{
			settings.ConfigVersion = 4;
		}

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
		bool migratedConfig = false;
		string saveError;
		MakeDirectory("$profile:DayZRecycling26");

		if (!FileExist(CONFIG_PATH))
		{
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

			if (s_Settings.ConfigVersion == 1)
			{
				DZR26_CompostSettingsV1 legacySettings = new DZR26_CompostSettingsV1();
				if (!JsonFileLoader<DZR26_CompostSettingsV1>.LoadFile(CONFIG_PATH, legacySettings, loadError) || !MigrateLegacyWear(s_Settings, legacySettings, loadError))
				{
					s_Settings.Enabled = false;
					Print("[DayZRecycling26] ERROR: Composting disabled because the old compost configuration could not be migrated: " + loadError);
					return;
				}

				migratedConfig = true;
			}
			else if (s_Settings.ConfigVersion == 2)
			{
				s_Settings.ConfigVersion = 3;
				migratedConfig = true;
			}
			else if (s_Settings.ConfigVersion == 3)
			{
				s_Settings.ConfigVersion = 4;
				migratedConfig = true;
			}
		}

		string validationError;
		if (!s_Settings.Validate(validationError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Composting disabled because the configuration is invalid: " + validationError);
			return;
		}

		if (migratedConfig)
		{
			if (!JsonFileLoader<DZR26_CompostSettings>.SaveFile(CONFIG_PATH, s_Settings, saveError))
				Print("[DayZRecycling26] ERROR: Compost settings were migrated in memory but the updated configuration could not be saved: " + saveError);
			else
				Print("[DayZRecycling26] Migrated compost configuration to version 1; recipe parameters are now hardcoded.");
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

	protected static bool MigrateLegacyWear(DZR26_CompostSettings settings, DZR26_CompostSettingsV1 legacySettings, out string errorMessage)
	{
		if (!settings || !legacySettings || !legacySettings.ValidateWear(errorMessage))
			return false;

		float multiplier = legacySettings.WetWearMultiplier;
		settings.ShovelWearWet = settings.ShovelWearDry * multiplier;
		settings.FieldShovelWearWet = settings.FieldShovelWearDry * multiplier;
		settings.PitchforkWearWet = settings.PitchforkWearDry * multiplier;

		settings.ShovelBarrelWearDry = legacySettings.BarrelWearDry;
		settings.ShovelBarrelWearWet = legacySettings.BarrelWearDry * multiplier;
		settings.FieldShovelBarrelWearDry = legacySettings.BarrelWearDry;
		settings.FieldShovelBarrelWearWet = legacySettings.BarrelWearDry * multiplier;
		settings.PitchforkBarrelWearWet = settings.PitchforkBarrelWearDry * multiplier;
		settings.ConfigVersion = 4;
		errorMessage = "";
		return true;
	}
}
