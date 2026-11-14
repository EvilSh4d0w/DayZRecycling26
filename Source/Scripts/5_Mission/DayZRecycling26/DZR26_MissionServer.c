modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DZR26_CompostConfig.Load();
		DZR26_PackagingConfig.Load();
		// DE: Laedt die getrennte P2P/Discord-Konfiguration serverseitig.
		// EN: Loads the separate P2P/Discord configuration on the server.
		DZR26_P2PDiscordConfig.Load();
	}

	override void OnClientReadyEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReadyEvent(identity, player);
		if (player)
		{
			player.DZR26_SendRecyclingSettings(identity);
			// DE: Synchronisiert nur harmlose Client-Einstellungen, nicht die Webhook-URL.
			// EN: Syncs only non-secret client settings, never the webhook URL.
			player.DZR26_SendP2PDiscordSettings(identity);
		}
	}

	override void OnClientReconnectEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReconnectEvent(identity, player);
		if (player)
		{
			player.DZR26_SendRecyclingSettings(identity);
			player.DZR26_SendP2PDiscordSettings(identity);
		}
	}
}

modded class MissionGameplay
{
	override void OnInit()
	{
		if (!GetGame().IsServer())
		{
			DZR26_CompostConfig.ResetClient();
			DZR26_PackagingConfig.ResetClient();
			DZR26_P2PDiscordConfig.ResetClient();
		}
		else
		{
			DZR26_P2PDiscordConfig.ApplyLocalServerSettings();
		}
		super.OnInit();
	}
}
