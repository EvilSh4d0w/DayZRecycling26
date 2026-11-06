class DZR26_CompostSettings
{
	int ConfigVersion = 1;
	bool Enabled = true;

	string LardClass = "Lard";
	string GutsClass = "Guts";
	string SmallGutsClass = "SmallGuts";
	string BoneClass = "Bone";
	string OutputClass = "GardenLime";

	int BoneStackMaximum = 10;
	int BonePenaltyPercentPerMissing = 1;
	int MinimumFoodCargoPercent = 95;
	float MinimumLardRatio = 0.25;
	int WaterRequiredMl = 50000;
	int WaterConsumedMl = 50000;
	int WetBaseYieldGrams = 5000;
	int DryBaseYieldGrams = 3750;
	float ShovelWearDry = 15;
	float FieldShovelWearDry = 20;
	float BarrelWearDry = 25;
	float WetWearMultiplier = 0.5;

	ref array<string> AllowedFoodClasses = new array<string>();

	void DZR26_CompostSettings()
	{
		AllowedFoodClasses.Insert("Apple");
		AllowedFoodClasses.Insert("Plum");
		AllowedFoodClasses.Insert("Pear");
		AllowedFoodClasses.Insert("Banana");
		AllowedFoodClasses.Insert("Orange");
		AllowedFoodClasses.Insert("Tomato");
		AllowedFoodClasses.Insert("GreenBellPepper");
		AllowedFoodClasses.Insert("Zucchini");
		AllowedFoodClasses.Insert("Pumpkin");
		AllowedFoodClasses.Insert("SlicedPumpkin");
		AllowedFoodClasses.Insert("Potato");
		AllowedFoodClasses.Insert("Kiwi");
		AllowedFoodClasses.Insert("SambucusBerry");
		AllowedFoodClasses.Insert("CaninaBerry");
		AllowedFoodClasses.Insert("HumanSteakMeat");
		AllowedFoodClasses.Insert("GoatSteakMeat");
		AllowedFoodClasses.Insert("MouflonSteakMeat");
		AllowedFoodClasses.Insert("BoarSteakMeat");
		AllowedFoodClasses.Insert("PigSteakMeat");
		AllowedFoodClasses.Insert("DeerSteakMeat");
		AllowedFoodClasses.Insert("ReindeerSteakMeat");
		AllowedFoodClasses.Insert("WolfSteakMeat");
		AllowedFoodClasses.Insert("BearSteakMeat");
		AllowedFoodClasses.Insert("CowSteakMeat");
		AllowedFoodClasses.Insert("SheepSteakMeat");
		AllowedFoodClasses.Insert("FoxSteakMeat");
		AllowedFoodClasses.Insert("ChickenBreastMeat");
		AllowedFoodClasses.Insert("RabbitLegMeat");
		AllowedFoodClasses.Insert("CarpFilletMeat");
		AllowedFoodClasses.Insert("CatfishFilletMeat");
		AllowedFoodClasses.Insert("MackerelFilletMeat");
		AllowedFoodClasses.Insert("WalleyePollockFilletMeat");
		AllowedFoodClasses.Insert("SteelheadTroutFilletMeat");
		AllowedFoodClasses.Insert("RedCaviar");
		AllowedFoodClasses.Insert("Bitterlings");
		AllowedFoodClasses.Insert("Shrimp");
		AllowedFoodClasses.Insert("Carp");
		AllowedFoodClasses.Insert("Catfish");
		AllowedFoodClasses.Insert("Sardines");
		AllowedFoodClasses.Insert("Mackerel");
		AllowedFoodClasses.Insert("WalleyePollock");
		AllowedFoodClasses.Insert("SteelheadTrout");
		AllowedFoodClasses.Insert("AgaricusMushroom");
		AllowedFoodClasses.Insert("AmanitaMushroom");
		AllowedFoodClasses.Insert("MacrolepiotaMushroom");
		AllowedFoodClasses.Insert("LactariusMushroom");
		AllowedFoodClasses.Insert("PsilocybeMushroom");
		AllowedFoodClasses.Insert("AuriculariaMushroom");
		AllowedFoodClasses.Insert("BoletusMushroom");
		AllowedFoodClasses.Insert("PleurotusMushroom");
		AllowedFoodClasses.Insert("CraterellusMushroom");
	}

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

		if (ShovelWearDry < 0 || FieldShovelWearDry < 0 || BarrelWearDry < 0 || WetWearMultiplier < 0 || WetWearMultiplier > 1)
		{
			errorMessage = "Wear settings are outside their supported range.";
			return false;
		}

		if (!AllowedFoodClasses || AllowedFoodClasses.Count() == 0)
		{
			errorMessage = "AllowedFoodClasses must contain at least one class.";
			return false;
		}

		array<string> seenClasses = new array<string>();
		foreach (string foodClass : AllowedFoodClasses)
		{
			if (!IsConfiguredClass(foodClass) || foodClass == LardClass || seenClasses.Find(foodClass) != -1)
			{
				errorMessage = "AllowedFoodClasses contains a missing, duplicate, or reserved ingredient class.";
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
	protected static ref DZR26_CompostSettings s_Settings;
	protected static bool s_Loaded;

	static DZR26_CompostSettings GetSettings()
	{
		if (!s_Settings)
			s_Settings = new DZR26_CompostSettings();

		return s_Settings;
	}

	static bool IsOperational()
	{
		if (GetGame().IsServer() && !s_Loaded)
			return false;

		return GetSettings().Enabled;
	}

	static void Load()
	{
		s_Loaded = true;
		s_Settings = new DZR26_CompostSettings();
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
			return;
		}

		string loadError;
		if (!JsonFileLoader<DZR26_CompostSettings>.LoadFile(CONFIG_PATH, s_Settings, loadError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Composting disabled because the configuration could not be loaded: " + loadError);
			return;
		}

		string validationError;
		if (!s_Settings.Validate(validationError))
		{
			s_Settings.Enabled = false;
			Print("[DayZRecycling26] ERROR: Composting disabled because the configuration is invalid: " + validationError);
			return;
		}

		Print("[DayZRecycling26] Compost configuration loaded and validated.");
	}
}
