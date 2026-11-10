class DZR26_CookZPackagingRecipe
{
	static bool Load(array<string> inputClasses, array<string> outputClasses, out string errorMessage)
	{
		if (!inputClasses || !outputClasses)
		{
			errorMessage = "The CookZ packaging recipe lists could not be initialized.";
			return false;
		}

		int firstCookZIndex = inputClasses.Count();

		Add(inputClasses, outputClasses, "CookZ_FriedPotatoesBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_StirFryBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_FishAndChipsBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_RicePuddingBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_MushroomRisottoBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_PilafBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_GaghBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_HaggisBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_StuffedPeppersBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_PommdoenerBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_BangersAndMashBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_CurrywurstBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_StuffedMushroomsBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_RabbitRoastBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_NuggiesAndFriesBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_SchnitzelBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_BiffALaNelsonBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_PorkAndAppleBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_ChickenCordonBleuBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_RatatouilleBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_BakedPotatoVegBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_BakedPotatoMeatBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_BakedPotatoFishBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_BakedPotatoBeansBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_RiceALaMaltaBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_PaprikasKrumpliBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_FishSticksBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_PaellaBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_LeberkaeseBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_HoneyGlazedVegetablesBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_FlapjacksBox_Opened", "CookZ_EmptyBox");
		Add(inputClasses, outputClasses, "CookZ_PumpkinBhartaBox_Opened", "CookZ_EmptyBox");

		Add(inputClasses, outputClasses, "CookZ_GoulashCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_PumpkinSoupCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_FishSoupCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_UkhaCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_LecsoCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_MysteryMeatCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_ZucchiniCaviarCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_CreamyTomatoSoupCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_MushroomStroganoffCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_BeefStewCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_BoneBrothCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_ChiliConCarneCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_SpaghettiWithMeatballsCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_PeachGoetterspeiseCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_AppleMarmaladeCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_PlumMarmaladeCan_Opened", "CookZ_EmptyCan");
		Add(inputClasses, outputClasses, "CookZ_PearMarmaladeCan_Opened", "CookZ_EmptyCan");

		for (int i = firstCookZIndex; i < inputClasses.Count(); i++)
		{
			if (inputClasses.Find(inputClasses[i]) != i)
			{
				errorMessage = "A CookZ opened-packaging mapping duplicates another input class: " + inputClasses[i];
				return false;
			}
			if (!GetGame().ConfigIsExisting("CfgVehicles " + inputClasses[i]) || !GetGame().ConfigIsExisting("CfgVehicles " + outputClasses[i]))
			{
				errorMessage = "A CookZ opened package or corresponding empty package class is unavailable: " + inputClasses[i] + " -> " + outputClasses[i];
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
