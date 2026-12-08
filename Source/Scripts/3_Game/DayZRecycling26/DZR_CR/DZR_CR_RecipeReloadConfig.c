class DZR_CR_RecipeReloadSettings
{
	int ConfigVersion;
	bool AutoReloadEnabled = true;
	int ReloadIntervalSeconds;
}

class DZR_CR_RecipeReloadConfig
{
	static const string CONFIG_PATH = "$profile:DayZRecycling26\\Crafting_Recycling.json";
	protected static ref DZR_CR_RecipeReloadSettings s_Settings;

	static int GetIntervalSeconds()
	{
		if (!s_Settings)
			return 0;
		return s_Settings.ReloadIntervalSeconds;
	}

	static bool IsEnabled()
	{
		return s_Settings && s_Settings.AutoReloadEnabled;
	}

	static bool Initialize()
	{
		s_Settings = null;
		if (!FileExist(CONFIG_PATH))
		{
			FileHandle handle = OpenFile(CONFIG_PATH, FileMode.WRITE);
			if (!handle)
			{
				Print("[DZR_CR] ERROR: Could not open " + CONFIG_PATH + " for writing; automatic recipe reload is disabled.");
				return false;
			}
			// JsonFileLoader serializes booleans as 0/1; keep the default JSON explicit.
			FPrint(handle, "{\n  \"ConfigVersion\": 1,\n  \"AutoReloadEnabled\": true,\n  \"ReloadIntervalSeconds\": 600\n}\n");
			CloseFile(handle);
			Print("[DZR_CR] Created recipe reload settings at " + CONFIG_PATH);
		}
		return Refresh();
	}

	static bool Refresh()
	{
		DZR_CR_RecipeReloadSettings settings = new DZR_CR_RecipeReloadSettings();
		string errorMessage;
		if (!JsonFileLoader<DZR_CR_RecipeReloadSettings>.LoadFile(CONFIG_PATH, settings, errorMessage))
		{
			ReportError(errorMessage);
			return false;
		}
		if (!settings || settings.ConfigVersion != 1 || settings.ReloadIntervalSeconds < 1 || settings.ReloadIntervalSeconds > 86400)
		{
			ReportError("ConfigVersion must be 1 and ReloadIntervalSeconds must be between 1 and 86400.");
			return false;
		}
		if (!s_Settings || s_Settings.AutoReloadEnabled != settings.AutoReloadEnabled)
		{
			if (settings.AutoReloadEnabled)
				Print("[DZR_CR] Automatic recipe reload is enabled.");
			else
				Print("[DZR_CR] Automatic recipe reload is disabled; restart the server to enable it again.");
		}
		if (settings.AutoReloadEnabled && (!s_Settings || s_Settings.ReloadIntervalSeconds != settings.ReloadIntervalSeconds))
			Print("[DZR_CR] Automatic recipe reload interval: " + settings.ReloadIntervalSeconds.ToString() + " seconds.");
		s_Settings = settings;
		return true;
	}

	protected static void ReportError(string errorMessage)
	{
		if (s_Settings)
			Print("[DZR_CR] ERROR: Invalid reload settings at " + CONFIG_PATH + "; retaining the previous interval: " + errorMessage);
		else
			Print("[DZR_CR] ERROR: Invalid reload settings at " + CONFIG_PATH + "; automatic recipe reload is disabled until the settings are corrected and the server is restarted: " + errorMessage);
	}
}
