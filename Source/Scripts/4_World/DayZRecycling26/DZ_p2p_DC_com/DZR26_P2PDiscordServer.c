class DZR26_P2PDiscordServer
{
	// DE: Serverpruefung und Webhook-POST; Absendername und Identitaet stammen vom Server.
	// EN: Server-side validation and webhook POST; sender name and identity come from the server.
	static void HandleMessage(PlayerBase player, PlayerIdentity sender, string fullMessage)
	{
		DZR26_P2PDiscordSettings settings = DZR26_P2PDiscordConfig.GetSettings();
		if (!settings.Enabled || !player || !sender || !player.GetIdentity())
			return;

		if (player.GetIdentity().GetId() != sender.GetId())
		{
			Print("[DZ_p2p_DC_com] WARNING: Rejected a chat relay with a mismatched player identity.");
			return;
		}

		if (fullMessage.Length() > 1000 || fullMessage.Length() <= settings.Prefix.Length() || fullMessage.Substring(0, settings.Prefix.Length()) != settings.Prefix)
			return;

		string content = fullMessage.Substring(settings.Prefix.Length(), fullMessage.Length() - settings.Prefix.Length());
		while (content.Length() > 0 && (content.Substring(0, 1) == " " || content.Substring(0, 1) == "\t"))
			content = content.Substring(1, content.Length() - 1);

		if (content == "" || !player.DZR26_P2PDiscordAllowForward())
			return;

		DZR26_P2PDiscordPayload payload = new DZR26_P2PDiscordPayload();
		payload.content = sender.GetName() + ": " + content;
		if (payload.content.Length() > 1900)
		{
			Print("[DZ_p2p_DC_com] WARNING: Rejected a chat relay that exceeds the supported Discord message length.");
			return;
		}

		string json;
		string serializationError;
		if (!JsonFileLoader<DZR26_P2PDiscordPayload>.MakeData(payload, json, serializationError, false))
		{
			Print("[DZ_p2p_DC_com] ERROR: Could not serialize a Discord chat message: " + serializationError);
			return;
		}

		RestApi restApi = GetRestApi();
		if (!restApi)
		{
			Print("[DZ_p2p_DC_com] ERROR: DayZ REST API is unavailable; the chat message was not forwarded.");
			return;
		}

		string webhookPath = settings.WebhookUrl.Substring(DZR26_P2PDiscordConfig.PREFIX_HOST.Length(), settings.WebhookUrl.Length() - DZR26_P2PDiscordConfig.PREFIX_HOST.Length());
		RestContext restContext = restApi.GetRestContext(DZR26_P2PDiscordConfig.PREFIX_HOST);
		if (!restContext)
		{
			Print("[DZ_p2p_DC_com] ERROR: Could not create a Discord REST context; the chat message was not forwarded.");
			return;
		}

		restContext.SetHeader("application/json");
		restContext.POST(new DZR26_P2PDiscordCallback(), webhookPath + "?wait=true", json);
	}
}

modded class PlayerBase
{
	protected int m_DZR26_P2PDiscordNextAllowedAt;

	// DE: Begrenzt die Weiterleitung pro Spieler auf eine Nachricht pro Sekunde.
	// EN: Limits forwarding to one message per player per second.
	bool DZR26_P2PDiscordAllowForward()
	{
		int currentTime = GetGame().GetTime();
		if (currentTime < m_DZR26_P2PDiscordNextAllowedAt)
			return false;

		m_DZR26_P2PDiscordNextAllowedAt = currentTime + 1000;
		return true;
	}

	void DZR26_SendP2PDiscordSettings(PlayerIdentity identity)
	{
		if (!GetGame().IsServer() || !identity)
			return;

		DZR26_P2PDiscordSettings settings = DZR26_P2PDiscordConfig.GetSettings();
		ScriptRPC rpc = new ScriptRPC();
		// DE: Die Webhook-URL bleibt auf dem Server und wird nie per RPC uebertragen.
		// EN: The webhook URL stays server-side and is never transmitted over RPC.
		rpc.Write(settings.Enabled);
		rpc.Write(settings.Prefix);
		rpc.Send(this, DZR26_P2PDiscordConfig.SETTINGS_RPC, true, identity);
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (rpc_type == DZR26_P2PDiscordConfig.SETTINGS_RPC && GetGame().IsClient())
		{
			// DE: Clients erhalten nur den Schalter und das Praefix, niemals das Geheimnis.
			// EN: Clients receive only the toggle and prefix, never the secret.
			bool enabled;
			string prefix;
			if (!ctx.Read(enabled) || !ctx.Read(prefix) || !DZR26_P2PDiscordConfig.ApplyClientSettings(enabled, prefix))
			{
				DZR26_P2PDiscordConfig.ResetClient();
				Print("[DZ_p2p_DC_com] ERROR: Could not apply the server Discord chat settings.");
			}
			return;
		}

		if (rpc_type != DZR26_P2PDiscordConfig.MESSAGE_RPC || !GetGame().IsServer())
			return;

		string fullMessage;
		if (!ctx.Read(fullMessage))
		{
			Print("[DZ_p2p_DC_com] ERROR: Could not read a Discord chat relay request.");
			return;
		}

		DZR26_P2PDiscordServer.HandleMessage(this, sender, fullMessage);
	}
}
