// Vanilla compost food allowlist. Food-stage eligibility is enforced by the world recipe.
class DZR26_VanillaRezept
{
	static bool Load(array<string> foodClasses, out string errorMessage)
	{
		if (!foodClasses)
		{
			errorMessage = "The food class list could not be initialized.";
			return false;
		}

		foodClasses.Clear();
		foodClasses.Insert("Apple");
		foodClasses.Insert("Plum");
		foodClasses.Insert("Pear");
		foodClasses.Insert("Banana");
		foodClasses.Insert("Orange");
		foodClasses.Insert("Tomato");
		foodClasses.Insert("GreenBellPepper");
		foodClasses.Insert("Zucchini");
		foodClasses.Insert("Pumpkin");
		foodClasses.Insert("SlicedPumpkin");
		foodClasses.Insert("Potato");
		foodClasses.Insert("Kiwi");
		foodClasses.Insert("SambucusBerry");
		foodClasses.Insert("CaninaBerry");
		foodClasses.Insert("HumanSteakMeat");
		foodClasses.Insert("GoatSteakMeat");
		foodClasses.Insert("MouflonSteakMeat");
		foodClasses.Insert("DogSteakMeat");
		foodClasses.Insert("LizardMeat");
		foodClasses.Insert("BoarSteakMeat");
		foodClasses.Insert("PigSteakMeat");
		foodClasses.Insert("DeerSteakMeat");
		foodClasses.Insert("ReindeerSteakMeat");
		foodClasses.Insert("WolfSteakMeat");
		foodClasses.Insert("BearSteakMeat");
		foodClasses.Insert("CowSteakMeat");
		foodClasses.Insert("SheepSteakMeat");
		foodClasses.Insert("FoxSteakMeat");
		foodClasses.Insert("ChickenBreastMeat");
		foodClasses.Insert("RabbitLegMeat");
		foodClasses.Insert("CarpFilletMeat");
		foodClasses.Insert("CatfishFilletMeat");
		foodClasses.Insert("MackerelFilletMeat");
		foodClasses.Insert("WalleyePollockFilletMeat");
		foodClasses.Insert("SteelheadTroutFilletMeat");
		foodClasses.Insert("RedCaviar");
		foodClasses.Insert("Bitterlings");
		foodClasses.Insert("Shrimp");
		foodClasses.Insert("Carp");
		foodClasses.Insert("Catfish");
		foodClasses.Insert("Sardines");
		foodClasses.Insert("Mackerel");
		foodClasses.Insert("WalleyePollock");
		foodClasses.Insert("SteelheadTrout");
		foodClasses.Insert("AgaricusMushroom");
		foodClasses.Insert("AmanitaMushroom");
		foodClasses.Insert("MacrolepiotaMushroom");
		foodClasses.Insert("LactariusMushroom");
		foodClasses.Insert("PsilocybeMushroom");
		foodClasses.Insert("AuriculariaMushroom");
		foodClasses.Insert("BoletusMushroom");
		foodClasses.Insert("PleurotusMushroom");
		foodClasses.Insert("CraterellusMushroom");

		errorMessage = "";
		return true;
	}
}
