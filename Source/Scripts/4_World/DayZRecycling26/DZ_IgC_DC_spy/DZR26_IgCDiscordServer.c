enum DZR26_IgCDiscordChannel
{
	P2P,
	AC,
	CATCHALL
};

class DZR26_IgCDiscordServer
{
	static void HandleMessage(PlayerBase player, PlayerIdentity sender, string fullMessage)
	{
		DZR26_IgCDiscordSettings settings = DZR26_IgCDiscordConfig.GetSettings();
		if (!player || !sender || !player.GetIdentity())
			return;

		if (player.GetIdentity().GetId() != sender.GetId())
		{
			Print("[DZ_IgC_DC_spy] WARNING: Rejected a chat relay with a mismatched player identity.");
			return;
		}

		if (fullMessage.Length() > 1000 || fullMessage.Length() == 0 || !player.DZR26_IgCDiscordAllowForward())
			return;

		int channelId = DetermineChannel(fullMessage, settings);
		if (channelId < 0)
			return;

		string webhookUrl = "";
		string content = fullMessage;

		if (channelId == DZR26_IgCDiscordChannel.P2P && settings.PlayerToPlayer.Enabled)
		{
			webhookUrl = settings.PlayerToPlayer.WebhookUrl;
			content = fullMessage.Substring(settings.PlayerToPlayer.Prefix.Length(), fullMessage.Length() - settings.PlayerToPlayer.Prefix.Length());
		}
		else if (channelId == DZR26_IgCDiscordChannel.AC && settings.AdminCall.Enabled)
		{
			webhookUrl = settings.AdminCall.WebhookUrl;
			content = fullMessage.Substring(settings.AdminCall.Prefix.Length(), fullMessage.Length() - settings.AdminCall.Prefix.Length());
		}
		else if (channelId == DZR26_IgCDiscordChannel.CATCHALL && settings.Catchall.Enabled)
		{
			webhookUrl = settings.Catchall.WebhookUrl;
		}
		else
		{
			return;
		}

		while (content.Length() > 0 && (content.Substring(0, 1) == " " || content.Substring(0, 1) == "\t"))
			content = content.Substring(1, content.Length() - 1);

		if (content == "")
			return;

		DZR26_IgCDiscordPayload payload = new DZR26_IgCDiscordPayload();
		payload.content = sender.GetName() + ": " + content;
		if (payload.content.Length() > 1900)
		{
			Print("[DZ_IgC_DC_spy] WARNING: Rejected a chat relay that exceeds the supported Discord message length.");
			return;
		}

		string json;
		string serializationError;
		if (!JsonFileLoader<DZR26_IgCDiscordPayload>.MakeData(payload, json, serializationError, false))
		{
			Print("[DZ_IgC_DC_spy] ERROR: Could not serialize a Discord chat message: " + serializationError);
			return;
		}

		RestApi restApi = GetRestApi();
		if (!restApi)
		{
			Print("[DZ_IgC_DC_spy] ERROR: DayZ REST API is unavailable; the chat message was not forwarded.");
			return;
		}

		string webhookPath = webhookUrl.Substring(DZR26_IgCDiscordConfig.PREFIX_HOST.Length(), webhookUrl.Length() - DZR26_IgCDiscordConfig.PREFIX_HOST.Length());
		RestContext restContext = restApi.GetRestContext(DZR26_IgCDiscordConfig.PREFIX_HOST);
		if (!restContext)
		{
			Print("[DZ_IgC_DC_spy] ERROR: Could not create a Discord REST context; the chat message was not forwarded.");
			return;
		}

		restContext.SetHeader("application/json");
		restContext.POST(new DZR26_IgCDiscordCallback(), webhookPath + "?wait=true", json);
	}

	protected static int DetermineChannel(string fullMessage, DZR26_IgCDiscordSettings settings)
	{
		if (settings.PlayerToPlayer.Enabled && fullMessage.Length() > settings.PlayerToPlayer.Prefix.Length() && fullMessage.Substring(0, settings.PlayerToPlayer.Prefix.Length()) == settings.PlayerToPlayer.Prefix)
			return DZR26_IgCDiscordChannel.P2P;

		if (settings.AdminCall.Enabled && fullMessage.Length() > settings.AdminCall.Prefix.Length() && fullMessage.Substring(0, settings.AdminCall.Prefix.Length()) == settings.AdminCall.Prefix)
			return DZR26_IgCDiscordChannel.AC;

		if (settings.Catchall.Enabled)
		{
			bool startsWithReservedPrefix = false;

			if (settings.PlayerToPlayer.Prefix != "" && fullMessage.Length() > settings.PlayerToPlayer.Prefix.Length() && fullMessage.Substring(0, settings.PlayerToPlayer.Prefix.Length()) == settings.PlayerToPlayer.Prefix)
				startsWithReservedPrefix = true;

			if (settings.AdminCall.Prefix != "" && fullMessage.Length() > settings.AdminCall.Prefix.Length() && fullMessage.Substring(0, settings.AdminCall.Prefix.Length()) == settings.AdminCall.Prefix)
				startsWithReservedPrefix = true;

			if (!startsWithReservedPrefix)
				return DZR26_IgCDiscordChannel.CATCHALL;
		}

		return -1;
	}
}

modded class PlayerBase
{
	protected int m_DZR26_IgCDiscordNextAllowedAt;

	bool DZR26_IgCDiscordAllowForward()
	{
		int currentTime = GetGame().GetTime();
		if (currentTime < m_DZR26_IgCDiscordNextAllowedAt)
			return false;

		m_DZR26_IgCDiscordNextAllowedAt = currentTime + 1000;
		return true;
	}

	void DZR26_SendIgCDiscordSettings(PlayerIdentity identity)
	{
		if (!GetGame().IsServer() || !identity)
			return;

		DZR26_IgCDiscordSettings settings = DZR26_IgCDiscordConfig.GetSettings();
		ScriptRPC rpc = new ScriptRPC();
		rpc.Write(settings.PlayerToPlayer.Enabled);
		rpc.Write(settings.AdminCall.Enabled);
		rpc.Write(settings.Catchall.Enabled);
		rpc.Write(settings.PlayerToPlayer.Prefix);
		rpc.Write(settings.AdminCall.Prefix);
		rpc.Send(this, DZR26_IgCDiscordConfig.SETTINGS_RPC, true, identity);
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (rpc_type == DZR26_IgCDiscordConfig.SETTINGS_RPC && GetGame().IsClient())
		{
			bool p2pEnabled, acEnabled, catchallEnabled;
			string p2pPrefix, acPrefix;
			if (!ctx.Read(p2pEnabled) || !ctx.Read(acEnabled) || !ctx.Read(catchallEnabled) || !ctx.Read(p2pPrefix) || !ctx.Read(acPrefix) || !DZR26_IgCDiscordConfig.ApplyClientSettings(p2pEnabled, acEnabled, catchallEnabled, p2pPrefix, acPrefix))
			{
				DZR26_IgCDiscordConfig.ResetClient();
				Print("[DZ_IgC_DC_spy] ERROR: Could not apply the server Discord chat settings.");
			}
			return;
		}

		if (rpc_type != DZR26_IgCDiscordConfig.MESSAGE_RPC || !GetGame().IsServer())
			return;

		string fullMessage;
		if (!ctx.Read(fullMessage))
		{
			Print("[DZ_IgC_DC_spy] ERROR: Could not read a Discord chat relay request.");
			return;
		}

		DZR26_IgCDiscordServer.HandleMessage(this, sender, fullMessage);
	}
}
