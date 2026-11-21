class DZR26_DiscordChannelSettings
{
	bool Enabled = false;
	string Prefix = "";
	string WebhookUrl = "";

	bool Validate(out string errorMessage, bool requiresPrefix)
	{
		if (!Enabled)
		{
			errorMessage = "";
			return true;
		}

		if (requiresPrefix)
		{
			if (Prefix == "" || Prefix.Length() > 32 || Prefix.IndexOf("\n") != -1 || Prefix.IndexOf("\r") != -1)
			{
				errorMessage = "Prefix must contain 1 to 32 characters and no line breaks.";
				return false;
			}
		}

		string webhookPrefix = "https://discord.com/api/webhooks/";
		if (WebhookUrl.IndexOf(webhookPrefix) != 0)
		{
			errorMessage = "Enabled Discord forwarding requires a complete discord.com incoming webhook URL.";
			return false;
		}

		string webhookPath = WebhookUrl.Substring(webhookPrefix.Length(), WebhookUrl.Length() - webhookPrefix.Length());
		int tokenSeparator = webhookPath.IndexOf("/");
		string token;
		if (tokenSeparator >= 0 && tokenSeparator < webhookPath.Length() - 1)
			token = webhookPath.Substring(tokenSeparator + 1, webhookPath.Length() - tokenSeparator - 1);

		if (tokenSeparator < 1 || token == "" || token.IndexOf("/") != -1 || WebhookUrl.Substring(WebhookUrl.Length() - 1, 1) == "/" || webhookPath.IndexOf("?") != -1 || webhookPath.IndexOf("#") != -1 || webhookPath.IndexOf(" ") != -1 || webhookPath.IndexOf("\n") != -1 || webhookPath.IndexOf("\r") != -1)
		{
			errorMessage = "Enabled Discord forwarding requires a complete discord.com incoming webhook URL without query parameters.";
			return false;
		}

		errorMessage = "";
		return true;
	}
}

class DZR26_IgCDiscordSettings
{
	int ConfigVersion = 1;

	ref DZR26_DiscordChannelSettings PlayerToPlayer = new DZR26_DiscordChannelSettings();
	ref DZR26_DiscordChannelSettings AdminCall = new DZR26_DiscordChannelSettings();
	ref DZR26_DiscordChannelSettings Catchall = new DZR26_DiscordChannelSettings();

	void DZR26_IgCDiscordSettings()
	{
		PlayerToPlayer.Prefix = "*p2p";
		AdminCall.Prefix = "*AC";
		Catchall.Prefix = "";
	}

	bool Validate(out string errorMessage)
	{
		if (ConfigVersion != 1)
		{
			errorMessage = "Unsupported ConfigVersion; expected 1.";
			return false;
		}

		bool anyEnabled = PlayerToPlayer.Enabled || AdminCall.Enabled || Catchall.Enabled;
		if (!anyEnabled)
		{
			errorMessage = "";
			return true;
		}

		if (!PlayerToPlayer.Validate(errorMessage, true) || !AdminCall.Validate(errorMessage, true) || !Catchall.Validate(errorMessage, false))
			return false;

		if (PlayerToPlayer.Enabled && AdminCall.Enabled && PlayerToPlayer.Prefix == AdminCall.Prefix)
		{
			errorMessage = "PlayerToPlayer and AdminCall prefixes must be unique.";
			return false;
		}

		errorMessage = "";
		return true;
	}
}

class DZR26_IgCDiscordConfig
{
	static const string CONFIG_PATH = "$profile:DZ_IgC_DC_spy\\DiscordChat.json";
	static const int SETTINGS_RPC = 193260106;
	static const int MESSAGE_RPC = 193260107;
	static const string PREFIX_HOST = "https://discord.com";
	protected static ref DZR26_IgCDiscordSettings s_Settings;
	protected static bool s_ClientP2PEnabled;
	protected static bool s_ClientACEnabled;
	protected static bool s_ClientCatchallEnabled;
	protected static string s_ClientP2PPrefix = "*p2p";
	protected static string s_ClientACPrefix = "*AC";

	static DZR26_IgCDiscordSettings GetSettings()
	{
		if (!s_Settings)
			s_Settings = new DZR26_IgCDiscordSettings();

		return s_Settings;
	}

	static bool IsClientP2PEnabled()
	{
		return s_ClientP2PEnabled;
	}

	static bool IsClientACEnabled()
	{
		return s_ClientACEnabled;
	}

	static bool IsClientCatchallEnabled()
	{
		return s_ClientCatchallEnabled;
	}

	static string GetClientP2PPrefix()
	{
		return s_ClientP2PPrefix;
	}

	static string GetClientACPrefix()
	{
		return s_ClientACPrefix;
	}

	static void ApplyLocalServerSettings()
	{
		DZR26_IgCDiscordSettings settings = GetSettings();
		s_ClientP2PEnabled = settings.PlayerToPlayer.Enabled;
		s_ClientACEnabled = settings.AdminCall.Enabled;
		s_ClientCatchallEnabled = settings.Catchall.Enabled;
		s_ClientP2PPrefix = settings.PlayerToPlayer.Prefix;
		s_ClientACPrefix = settings.AdminCall.Prefix;
	}

	static bool ApplyClientSettings(bool p2pEnabled, bool acEnabled, bool catchallEnabled, string p2pPrefix, string acPrefix)
	{
		bool invalidP2PPrefix = p2pEnabled && (p2pPrefix == "" || p2pPrefix.Length() > 32 || p2pPrefix.IndexOf("\n") != -1 || p2pPrefix.IndexOf("\r") != -1);
		bool invalidACPrefix = acEnabled && (acPrefix == "" || acPrefix.Length() > 32 || acPrefix.IndexOf("\n") != -1 || acPrefix.IndexOf("\r") != -1);
		if (invalidP2PPrefix || invalidACPrefix)
			return false;

		s_ClientP2PEnabled = p2pEnabled;
		s_ClientACEnabled = acEnabled;
		s_ClientCatchallEnabled = catchallEnabled;
		s_ClientP2PPrefix = p2pPrefix;
		s_ClientACPrefix = acPrefix;
		return true;
	}

	static void ResetClient()
	{
		s_ClientP2PEnabled = false;
		s_ClientACEnabled = false;
		s_ClientCatchallEnabled = false;
		s_ClientP2PPrefix = "*p2p";
		s_ClientACPrefix = "*AC";
	}

	static void Load()
	{
		s_Settings = new DZR26_IgCDiscordSettings();
		MakeDirectory("$profile:DZ_IgC_DC_spy");

		if (!FileExist(CONFIG_PATH))
		{
			string saveError;
			if (!JsonFileLoader<DZR26_IgCDiscordSettings>.SaveFile(CONFIG_PATH, s_Settings, saveError))
			{
				s_Settings.PlayerToPlayer.Enabled = false;
				s_Settings.AdminCall.Enabled = false;
				s_Settings.Catchall.Enabled = false;
				Print("[DZ_IgC_DC_spy] ERROR: Could not create the Discord chat configuration: " + saveError);
				return;
			}

			Print("[DZ_IgC_DC_spy] Created default Discord chat configuration at " + CONFIG_PATH);
		}
		else
		{
			string loadError;
			if (!JsonFileLoader<DZR26_IgCDiscordSettings>.LoadFile(CONFIG_PATH, s_Settings, loadError))
			{
				s_Settings.PlayerToPlayer.Enabled = false;
				s_Settings.AdminCall.Enabled = false;
				s_Settings.Catchall.Enabled = false;
				Print("[DZ_IgC_DC_spy] ERROR: Discord chat forwarding disabled because the configuration could not be loaded: " + loadError);
				return;
			}
		}

		string validationError;
		if (!s_Settings.Validate(validationError))
		{
			s_Settings.PlayerToPlayer.Enabled = false;
			s_Settings.AdminCall.Enabled = false;
			s_Settings.Catchall.Enabled = false;
			Print("[DZ_IgC_DC_spy] ERROR: Discord chat forwarding disabled because the configuration is invalid: " + validationError);
			return;
		}

		bool anyEnabled = s_Settings.PlayerToPlayer.Enabled || s_Settings.AdminCall.Enabled || s_Settings.Catchall.Enabled;
		if (anyEnabled)
			Print("[DZ_IgC_DC_spy] Discord chat forwarding is enabled.");
		else
			Print("[DZ_IgC_DC_spy] Discord chat forwarding is disabled by configuration.");
	}
}

class DZR26_IgCDiscordAllowedMentions
{
	ref array<string> parse;

	void DZR26_IgCDiscordAllowedMentions()
	{
		parse = new array<string>();
	}
}

class DZR26_IgCDiscordPayload
{
	string content;
	ref DZR26_IgCDiscordAllowedMentions allowed_mentions;

	void DZR26_IgCDiscordPayload()
	{
		allowed_mentions = new DZR26_IgCDiscordAllowedMentions();
	}
}

class DZR26_IgCDiscordCallback : RestCallback
{
	override void OnError(int errorCode)
	{
		Print("[DZ_IgC_DC_spy] ERROR: Discord webhook request failed with REST error " + errorCode.ToString() + ".");
	}

	override void OnTimeout()
	{
		Print("[DZ_IgC_DC_spy] ERROR: Discord webhook request timed out.");
	}
}
