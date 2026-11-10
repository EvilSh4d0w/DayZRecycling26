class DZR26_VanillaPackagingRecipe
{
	static bool Load(array<string> inputClasses, array<string> outputClasses, out string errorMessage)
	{
		if (!inputClasses || !outputClasses)
		{
			errorMessage = "The packaging recipe lists could not be initialized.";
			return false;
		}

		inputClasses.Clear();
		outputClasses.Clear();

		Add(inputClasses, outputClasses, "BakedBeansCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "PeachesCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "TacticalBaconCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "SpaghettiCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "SardinesCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "TunaCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "DogFoodCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CatFoodCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "PorkCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "Lunchmeat_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CrabCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "UnknownFoodCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "Pajka_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "Pate_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "BrisketSpread_Opened", "CookZ_EmptyCan");

		for (int i = 0; i < inputClasses.Count(); i++)
		{
			if (!GetGame().ConfigIsExisting("CfgVehicles " + inputClasses[i]) || !GetGame().ConfigIsExisting("CfgVehicles " + outputClasses[i]))
			{
				errorMessage = "A Vanilla opened-can input or its CookZ empty-can output does not exist in CfgVehicles: " + inputClasses[i] + " -> " + outputClasses[i];
				return false;
			}
		}

		errorMessage = "";
		return true;
	}

	protected static void Add(array<string> inputClasses, array<string> outputClasses, string inputClass, string outputClass)
	{
		inputClasses.Insert(inputClass);
		outputClasses.Insert(outputClass);
	}
}
