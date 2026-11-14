class DZR26_P2PDiscordSettings
{
	// DE: Schema-Version der JSON-Konfiguration; aktuell wird Version 1 unterstuetzt.
	// EN: JSON configuration schema version; version 1 is currently supported.
	int ConfigVersion = 1;

	// DE: Standardmaessig aus. Zum Aktivieren muss auch eine gueltige WebhookUrl gesetzt sein.
	// EN: Disabled by default. A valid WebhookUrl is also required to enable forwarding.
	bool Enabled = false;

	// DE: Nachrichten muessen mit diesem Praefix beginnen; es wird vor dem Senden entfernt.
	// EN: Messages must start with this prefix; it is stripped before forwarding.
	string Prefix = "#p2p";

	// DE: Geheimer Discord-Incoming-Webhook; nur in der Server-Profilkonfiguration speichern.
	// EN: Secret Discord incoming webhook; store it only in the server profile configuration.
	string WebhookUrl = "";

	bool Validate(out string errorMessage)
	{
		if (ConfigVersion != 1)
		{
			errorMessage = "Unsupported ConfigVersion; expected 1.";
			return false;
		}

		if (Prefix == "" || Prefix.Length() > 32 || Prefix.IndexOf("\n") != -1 || Prefix.IndexOf("\r") != -1)
		{
			errorMessage = "Prefix must contain 1 to 32 characters and no line breaks.";
			return false;
		}

		if (Enabled)
		{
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
		}

		errorMessage = "";
		return true;
	}
}

class DZR26_P2PDiscordConfig
{
	// DE: Diese Datei liegt im Serverprofil. An Clients werden nur Enabled und Prefix gesendet.
	// EN: This file lives in the server profile. Only Enabled and Prefix are sent to clients.
	static const string CONFIG_PATH = "$profile:DZ_p2p_DC_com\\DiscordChat.json";
	static const int SETTINGS_RPC = 193260104;
	static const int MESSAGE_RPC = 193260105;
	static const string PREFIX_HOST = "https://discord.com";
	protected static ref DZR26_P2PDiscordSettings s_Settings;
	protected static bool s_ClientEnabled;
	protected static string s_ClientPrefix = "#p2p";

	static DZR26_P2PDiscordSettings GetSettings()
	{
		if (!s_Settings)
			s_Settings = new DZR26_P2PDiscordSettings();

		return s_Settings;
	}

	static bool IsClientEnabled()
	{
		return s_ClientEnabled;
	}

	static string GetClientPrefix()
	{
		return s_ClientPrefix;
	}

	static void ApplyLocalServerSettings()
	{
		DZR26_P2PDiscordSettings settings = GetSettings();
		s_ClientEnabled = settings.Enabled;
		s_ClientPrefix = settings.Prefix;
	}

	static bool ApplyClientSettings(bool enabled, string prefix)
	{
		if (prefix == "" || prefix.Length() > 32 || prefix.IndexOf("\n") != -1 || prefix.IndexOf("\r") != -1)
			return false;

		s_ClientEnabled = enabled;
		s_ClientPrefix = prefix;
		return true;
	}

	static void ResetClient()
	{
		s_ClientEnabled = false;
		s_ClientPrefix = "#p2p";
	}

	static void Load()
	{
		s_Settings = new DZR26_P2PDiscordSettings();
		MakeDirectory("$profile:DZ_p2p_DC_com");

		if (!FileExist(CONFIG_PATH))
		{
			string saveError;
			if (!JsonFileLoader<DZR26_P2PDiscordSettings>.SaveFile(CONFIG_PATH, s_Settings, saveError))
			{
				s_Settings.Enabled = false;
				Print("[DZ_p2p_DC_com] ERROR: Could not create the Discord chat configuration: " + saveError);
				return;
			}

			Print("[DZ_p2p_DC_com] Created default Discord chat configuration at " + CONFIG_PATH);
		}
		else
		{
			string loadError;
			if (!JsonFileLoader<DZR26_P2PDiscordSettings>.LoadFile(CONFIG_PATH, s_Settings, loadError))
			{
				s_Settings.Enabled = false;
				Print("[DZ_p2p_DC_com] ERROR: Discord chat forwarding disabled because the configuration could not be loaded: " + loadError);
				return;
			}
		}

		string validationError;
		if (!s_Settings.Validate(validationError))
		{
			s_Settings.Enabled = false;
			Print("[DZ_p2p_DC_com] ERROR: Discord chat forwarding disabled because the configuration is invalid: " + validationError);
			return;
		}

		if (s_Settings.Enabled)
			Print("[DZ_p2p_DC_com] Discord chat forwarding is enabled.");
		else
			Print("[DZ_p2p_DC_com] Discord chat forwarding is disabled by configuration.");
	}
}

class DZR26_P2PDiscordAllowedMentions
{
	// DE: Leere parse-Liste verhindert, dass Chattext Discord-Erwaehnungen ausloest.
	// EN: An empty parse list prevents chat text from triggering Discord mentions.
	ref array<string> parse;

	void DZR26_P2PDiscordAllowedMentions()
	{
		parse = new array<string>();
	}
}

class DZR26_P2PDiscordPayload
{
	string content;
	ref DZR26_P2PDiscordAllowedMentions allowed_mentions;

	void DZR26_P2PDiscordPayload()
	{
		allowed_mentions = new DZR26_P2PDiscordAllowedMentions();
	}
}

class DZR26_P2PDiscordCallback : RestCallback
{
	override void OnError(int errorCode)
	{
		Print("[DZ_p2p_DC_com] ERROR: Discord webhook request failed with REST error " + errorCode.ToString() + ".");
	}

	override void OnTimeout()
	{
		Print("[DZ_p2p_DC_com] ERROR: Discord webhook request timed out.");
	}
}
