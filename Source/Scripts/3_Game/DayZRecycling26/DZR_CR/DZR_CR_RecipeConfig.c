class DZR_CR_RecipeComponent
{
	string Classname;
	int Amount;
	bool Destroy;
}

class DZR_CR_RecipeTool
{
	string Classname;
	int Amount;
	float WearHP;
	bool Destroy;
}

class DZR_CR_RecipeResult
{
	string Classname;
	int Amount;
}

class DZR_CR_Recipe
{
	string Id;
	string RecipeName;
	string PreviewImage;
	string OperationType;
	string Result;
	int ResultCount;
	ref array<ref DZR_CR_RecipeResult> Results;
	int DurationSeconds;
	ref array<ref DZR_CR_RecipeComponent> CraftComponents;
	ref array<ref DZR_CR_RecipeTool> ToolAttachmentsNeed;
	ref array<string> AttachmentsNeed;
	string CategoryName;

	bool Validate(out string errorMessage)
	{
		if (Id == "" || RecipeName == "")
		{
			errorMessage = "Id and RecipeName are required.";
			return false;
		}
		if (OperationType != "Crafting" && OperationType != "Repair" && OperationType != "Recycling")
		{
			errorMessage = "OperationType must be Crafting, Repair or Recycling.";
			return false;
		}
		if (DurationSeconds < 1)
		{
			errorMessage = "DurationSeconds must be positive.";
			return false;
		}
		if (!ValidateResults(errorMessage))
			return false;
		if (!CraftComponents || CraftComponents.Count() == 0)
		{
			errorMessage = "At least one CraftComponents entry is required.";
			return false;
		}
		foreach (DZR_CR_RecipeComponent component : CraftComponents)
		{
			if (!component || component.Amount < 1)
			{
				errorMessage = "Every component needs a positive Amount.";
				return false;
			}
			if (!ValidateClass(component.Classname, errorMessage))
				return false;
		}
		if (ToolAttachmentsNeed)
		{
			foreach (DZR_CR_RecipeTool tool : ToolAttachmentsNeed)
			{
				if (!tool || tool.Amount < 1 || !(tool.WearHP >= 0))
				{
					errorMessage = "Every tool needs a positive Amount and non-negative WearHP.";
					return false;
				}
				if (tool.Destroy)
				{
					errorMessage = "Tool attachments cannot be consumed or deleted.";
					return false;
				}
				if (!ValidateClass(tool.Classname, errorMessage))
					return false;
			}
		}
		if (AttachmentsNeed)
		{
			foreach (string attachment : AttachmentsNeed)
			{
				if (!ValidateClass(attachment, errorMessage))
					return false;
			}
		}
		errorMessage = "";
		return true;
	}

	protected bool ValidateResults(out string errorMessage)
	{
		if (!Results || Results.Count() == 0)
		{
			if (ResultCount < 1)
			{
				errorMessage = "ResultCount must be positive when Results is empty.";
				return false;
			}
			return ValidateClass(Result, errorMessage);
		}

		if (Result != "" || ResultCount != 0)
		{
			errorMessage = "Use either Result and ResultCount or Results, not both.";
			return false;
		}
		foreach (DZR_CR_RecipeResult result : Results)
		{
			if (!result || result.Amount < 1)
			{
				errorMessage = "Every result needs a positive Amount.";
				return false;
			}
			if (!ValidateClass(result.Classname, errorMessage))
				return false;
		}
		return true;
	}

	protected bool ValidateClass(string className, out string errorMessage)
	{
		if (className == "")
		{
			errorMessage = "A required item class is empty.";
			return false;
		}
		if (!GetGame().ConfigIsExisting("CfgVehicles " + className) && !GetGame().ConfigIsExisting("CfgWeapons " + className) && !GetGame().ConfigIsExisting("CfgMagazines " + className))
		{
			errorMessage = "Unknown item class: " + className;
			return false;
		}
		errorMessage = "";
		return true;
	}
}

class DZR_CR_RecipeCategory
{
	string CategoryName;
	ref array<ref DZR_CR_Recipe> CraftItems;
}

class DZR_CR_RecipeFile
{
	int ConfigVersion;
	ref array<ref DZR_CR_RecipeCategory> Categories;
}

class DZR_CR_RecipeSyncData
{
	int ConfigVersion;
	int Revision;
	ref array<ref DZR_CR_Recipe> Recipes;
}

class DZR_CR_RecipeAvailability
{
	string Id;
	bool CanCraft;
	ref array<int> Materials = new array<int>;
	ref array<int> Tools = new array<int>;
	ref array<int> Attachments = new array<int>;
}

class DZR_CR_AvailabilityData
{
	int RequestId;
	int Revision;
	string Category;
	string Operation;
	string SelectedId;
	ref array<ref DZR_CR_RecipeAvailability> Recipes = new array<ref DZR_CR_RecipeAvailability>;
}

class DZR_CR_RecipeConfig
{
	static const string ROOT = "$profile:DayZRecycling26\\DZR_CR";
	static const int SYNC_RPC = 193260111;
	static const int START_RPC = 193260109;
	static const int STATUS_RPC = 193260110;
	static const int AVAILABILITY_REQUEST_RPC = 193260112;
	static const int AVAILABILITY_RESPONSE_RPC = 193260113;
	static const int STATUS_REJECTED = 0;
	static const int STATUS_STARTED = 1;
	static const int STATUS_COMPLETED = 2;
	static const int STATUS_FAILED = 3;
	protected static ref array<ref DZR_CR_Recipe> s_Recipes;
	protected static bool s_Loaded;
	protected static int s_Revision;
	protected static string s_RecipeFingerprint;

	static int GetRevision()
	{
		return s_Revision;
	}

	static bool IsLoaded()
	{
		return s_Loaded;
	}

	static int Count()
	{
		if (!s_Recipes)
			return 0;
		return s_Recipes.Count();
	}

	static DZR_CR_Recipe GetRecipeAt(int index)
	{
		if (!s_Recipes || index < 0 || index >= s_Recipes.Count())
			return null;
		return s_Recipes.Get(index);
	}

	static DZR_CR_Recipe FindRecipe(string id)
	{
		if (!s_Loaded || !s_Recipes)
			return null;
		id.ToLower();
		foreach (DZR_CR_Recipe recipe : s_Recipes)
		{
			string recipeId = recipe.Id;
			recipeId.ToLower();
			if (recipeId == id)
				return recipe;
		}
		return null;
	}

	static void ResetClient()
	{
		s_Recipes = null;
		s_Loaded = false;
		s_Revision = 0;
	}

	static bool SerializeForClient(out string data, out string errorMessage)
	{
		if (!s_Loaded || !s_Recipes)
		{
			errorMessage = "The server recipe list has not been loaded.";
			return false;
		}

		DZR_CR_RecipeSyncData syncData = new DZR_CR_RecipeSyncData();
		syncData.ConfigVersion = 1;
		syncData.Revision = s_Revision;
		syncData.Recipes = s_Recipes;
		return JsonFileLoader<DZR_CR_RecipeSyncData>.MakeData(syncData, data, errorMessage, false);
	}

	static bool ApplyServerData(string data, out string errorMessage)
	{
		ResetClient();
		DZR_CR_RecipeSyncData syncData = new DZR_CR_RecipeSyncData();
		if (!JsonFileLoader<DZR_CR_RecipeSyncData>.LoadData(data, syncData, errorMessage))
			return false;
		if (!syncData || syncData.ConfigVersion != 1 || syncData.Revision < 1 || !syncData.Recipes)
		{
			errorMessage = "The synchronized recipe list has an invalid format.";
			return false;
		}

		s_Recipes = syncData.Recipes;
		s_Revision = syncData.Revision;
		s_Loaded = true;
		return true;
	}

	static void Initialize()
	{
		s_Loaded = false;
		s_Recipes = null;
		Load();
	}

	protected static bool InstallDefaults(array<string> existingIds, out string errorMessage)
	{
		string pendingPath = ROOT + "\\.defaults_pending";
		string completePath = ROOT + "\\.defaults_v1_complete";
		if (FileExist(completePath))
		{
			if (FileExist(pendingPath) && !DeleteFile(pendingPath))
			{
				errorMessage = "Could not remove default recipe installation marker " + pendingPath;
				return false;
			}
			return true;
		}

		array<string> files = {
			"Aexte_und_Beile", "Besen", "Birkenbesen", "Brecheisen", "Dietrich", "Dosenoeffner",
			"Feldschaufel", "Gartenhacke", "Haemmer", "Heuhaken", "Loetlampe", "Maurerkelle",
			"Mistgabel", "Radkreuz", "Rohrzange", "Saegen", "Schaufel", "Schraubendreher",
			"Schraubenschluessel", "Sichel", "Spitzhacke", "Zange"
		};
		array<string> operations = {"C", "R"};
		int installed = 0;
		foreach (string operation : operations)
		{
			string operationPath = ROOT + "\\" + operation;
			string destinationDirectory = operationPath + "\\vanilla";
			string operationType = "Crafting";
			if (operation == "R")
				operationType = "Recycling";
			if (!EnsureDirectory(operationPath, errorMessage) || !EnsureDirectory(destinationDirectory, errorMessage))
				return false;

			foreach (string name : files)
			{
				if (operation == "R" && (name == "Besen" || name == "Birkenbesen"))
					continue;
				if (name == "Maurerkelle" && !GetGame().ConfigIsExisting("CfgVehicles BrickTrowel"))
				{
					Print("[DZR_CR] Skipping default " + operation + "\\vanilla\\" + name + ".json: BrickTrowel is unavailable.");
					continue;
				}

				string source = "DayZRecycling26\\DZR_CR\\Defaults\\" + operation + "\\vanilla\\" + name + ".json";
				ref array<ref DZR_CR_Recipe> validatedRecipes = new array<ref DZR_CR_Recipe>();
				ref array<string> validatedIds = new array<string>();
				if (!LoadFile(source, operationType, validatedRecipes, validatedIds, errorMessage))
					return false;

				DZR_CR_RecipeFile defaults = new DZR_CR_RecipeFile();
				string detail;
				if (!JsonFileLoader<DZR_CR_RecipeFile>.LoadFile(source, defaults, detail))
				{
					errorMessage = "Could not read default recipe " + source + ": " + detail;
					return false;
				}

				DZR_CR_RecipeFile missing = new DZR_CR_RecipeFile();
				missing.ConfigVersion = defaults.ConfigVersion;
				missing.Categories = new array<ref DZR_CR_RecipeCategory>();
				ref array<string> missingIds = new array<string>();
				foreach (DZR_CR_RecipeCategory category : defaults.Categories)
				{
					DZR_CR_RecipeCategory missingCategory = new DZR_CR_RecipeCategory();
					missingCategory.CategoryName = category.CategoryName;
					missingCategory.CraftItems = new array<ref DZR_CR_Recipe>();
					foreach (DZR_CR_Recipe recipe : category.CraftItems)
					{
						string id = recipe.Id;
						id.ToLower();
						if (existingIds.Find(id) != -1)
							continue;
						missingCategory.CraftItems.Insert(recipe);
						missingIds.Insert(id);
					}
					if (missingCategory.CraftItems.Count() > 0)
						missing.Categories.Insert(missingCategory);
				}
				if (missingIds.Count() == 0)
					continue;

				string destination = destinationDirectory + "\\" + name + ".json";
				int suffix = 1;
				while (FileExist(destination))
				{
					destination = destinationDirectory + "\\" + name + ".dzr-defaults-" + suffix.ToString() + ".json";
					suffix++;
				}
				if (!JsonFileLoader<DZR_CR_RecipeFile>.SaveFile(destination, missing, detail))
				{
					errorMessage = "Could not create default recipe " + destination + ": " + detail;
					if (FileExist(destination) && !DeleteFile(destination))
						errorMessage += "; could not remove the incomplete file";
					return false;
				}
				foreach (string missingId : missingIds)
					existingIds.Insert(missingId);
				installed += missingIds.Count();
			}
		}

		FileHandle marker = OpenFile(completePath, FileMode.WRITE);
		if (!marker)
		{
			errorMessage = "Could not create default recipe completion marker " + completePath;
			return false;
		}
		FPrint(marker, "Default vanilla tool recipes have been installed.");
		CloseFile(marker);
		if (FileExist(pendingPath) && !DeleteFile(pendingPath))
		{
			errorMessage = "Could not remove default recipe installation marker " + pendingPath;
			return false;
		}
		Print("[DZR_CR] Installed " + installed.ToString() + " missing default vanilla tool recipes.");
		return true;
	}

	static void Load()
	{
		string errorMessage;
		if (!EnsureDirectory("$profile:DayZRecycling26", errorMessage) || !EnsureDirectory(ROOT, errorMessage) || !EnsureDirectory(ROOT + "\\C", errorMessage) || !EnsureDirectory(ROOT + "\\R", errorMessage))
		{
			ReportLoadError(errorMessage);
			return;
		}
		ref array<ref DZR_CR_Recipe> recipes = new array<ref DZR_CR_Recipe>();
		ref array<string> ids = new array<string>();
		if (!LoadDirectory(ROOT + "\\C", "Crafting", recipes, ids, errorMessage) || !LoadDirectory(ROOT + "\\R", "Recycling", recipes, ids, errorMessage))
		{
			ReportLoadError(errorMessage);
			return;
		}
		if (!InstallDefaults(ids, errorMessage))
		{
			ReportLoadError(errorMessage);
			return;
		}
		recipes = new array<ref DZR_CR_Recipe>();
		ids = new array<string>();
		if (!LoadDirectory(ROOT + "\\C", "Crafting", recipes, ids, errorMessage) || !LoadDirectory(ROOT + "\\R", "Recycling", recipes, ids, errorMessage))
		{
			ReportLoadError(errorMessage);
			return;
		}
		DZR_CR_RecipeSyncData fingerprintData = new DZR_CR_RecipeSyncData;
		fingerprintData.ConfigVersion = 1;
		fingerprintData.Recipes = recipes;
		string fingerprint;
		if (!JsonFileLoader<DZR_CR_RecipeSyncData>.MakeData(fingerprintData, fingerprint, errorMessage, false))
		{
			ReportLoadError(errorMessage);
			return;
		}
		if (!s_Loaded || fingerprint != s_RecipeFingerprint)
		{
			s_Revision++;
			if (s_Revision < 1)
				s_Revision = 1;
			s_RecipeFingerprint = fingerprint;
		}
		s_Recipes = recipes;
		s_Loaded = true;
		Print("[DZR_CR] Loaded " + recipes.Count().ToString() + " recipes.");
	}

	protected static void ReportLoadError(string errorMessage)
	{
		if (s_Loaded)
			Print("[DZR_CR] ERROR: Recipe loading failed; retaining the last valid recipe list: " + errorMessage);
		else
			Print("[DZR_CR] ERROR: Recipe loading failed; no recipe list is available: " + errorMessage);
	}

	protected static bool EnsureDirectory(string path, out string errorMessage)
	{
		if (FileExist(path) || MakeDirectory(path))
			return true;
		errorMessage = "Could not create or access directory " + path;
		return false;
	}

	protected static bool LoadDirectory(string directory, string defaultOperationType, array<ref DZR_CR_Recipe> recipes, array<string> ids, out string errorMessage)
	{
		string name;
		FileAttr attributes;
		FindFileHandle handle = FindFile(directory + "\\*", name, attributes, FindFileFlags.ALL);
		if (!handle)
			return true;
		ref array<string> directories = new array<string>();
		bool success = true;
		bool next = true;
		while (next)
		{
			if (name != "." && name != "..")
			{
				string path = directory + "\\" + name;
				if (attributes & FileAttr.DIRECTORY)
					directories.Insert(path);
				else
				{
					string lowerName = name;
					lowerName.ToLower();
					if (lowerName.Length() >= 5 && lowerName.Substring(lowerName.Length() - 5, 5) == ".json")
					{
						if (!LoadFile(path, defaultOperationType, recipes, ids, errorMessage))
						{
							success = false;
							break;
						}
					}
				}
			}
			next = FindNextFile(handle, name, attributes);
		}
		CloseFindFile(handle);
		if (!success)
			return false;
		foreach (string child : directories)
		{
			if (!LoadDirectory(child, defaultOperationType, recipes, ids, errorMessage))
				return false;
		}
		return true;
	}

	protected static bool LoadFile(string path, string defaultOperationType, array<ref DZR_CR_Recipe> recipes, array<string> ids, out string errorMessage)
	{
		DZR_CR_RecipeFile file = new DZR_CR_RecipeFile();
		string detail;
		if (!JsonFileLoader<DZR_CR_RecipeFile>.LoadFile(path, file, detail))
		{
			errorMessage = path + ": " + detail;
			return false;
		}
		if (!file || file.ConfigVersion != 2 || !file.Categories || file.Categories.Count() == 0)
		{
			errorMessage = path + ": ConfigVersion must be 2 and Categories must contain at least one category.";
			return false;
		}
		foreach (DZR_CR_RecipeCategory category : file.Categories)
		{
			if (!category || category.CategoryName == "" || !category.CraftItems || category.CraftItems.Count() == 0)
			{
				errorMessage = path + ": every category needs a CategoryName and at least one CraftItems entry.";
				return false;
			}
			foreach (DZR_CR_Recipe recipe : category.CraftItems)
			{
				if (!recipe)
				{
					errorMessage = path + ": category " + category.CategoryName + " contains an empty recipe.";
					return false;
				}
				if (recipe.OperationType == "")
					recipe.OperationType = defaultOperationType;
				if (!recipe.Validate(detail))
				{
					errorMessage = path + ": category " + category.CategoryName + ", recipe " + recipe.Id + ": " + detail;
					return false;
				}
				string id = recipe.Id;
				id.ToLower();
				if (ids.Find(id) != -1)
				{
					errorMessage = path + ": duplicate recipe Id: " + recipe.Id;
					return false;
				}
				recipe.CategoryName = category.CategoryName;
				ids.Insert(id);
				recipes.Insert(recipe);
			}
		}
		return true;
	}
}
