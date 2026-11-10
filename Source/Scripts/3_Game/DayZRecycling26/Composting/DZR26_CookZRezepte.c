class DZR26_CookZRezepte
{
	static bool Load(array<string> foodClasses, out string errorMessage)
	{
		if (!foodClasses)
		{
			errorMessage = "The CookZ food class list could not be initialized.";
			return false;
		}

		foodClasses.Clear();
		errorMessage = "CookZ food-stage support is unavailable: no verified Rotten/Burned predicate is installed. Add a reliable adapter here before enabling CookZ compost recipes.";
		return false;
	}
}
